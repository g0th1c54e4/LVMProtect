#include <Windows.h>
#include "[Packer]basic_define.h"
#include "[Packer]VMCodeWrite.h"
#include "[Packer]VM.h"
#include "../StubInfo_Public.h"
#include "../VMInstructionSet.h"
#include "[Packer]BeaEngine_Asm.h"
#include <iostream>
using namespace std;

#define STD_FUNCTION_HEADCODE "\x55\x8B\xEC" //push ebp|mov ebp,esp
#define STD_FUNCTION_HEADCODE2 "\x56\x8B\xF1" //push esi|mov esi,ecx
#define STD_FUNCTION_HEADCODE3 "\x55\x89\xE5" //push ebp|mov ebp,esp


VOID WINAPI LVMProtect_PreAnalysis_ALL(DWORD64 qwSectionStartAddress, DWORD dwLocalPointerToRawData, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize, DWORD& dwVMBlockNum, DWORD* dwVCSehFuncSize, std::vector<PreAnalysis_FuncInfo>* funcInfo) {
	BYTE* address = (BYTE*)(qwSectionStartAddress);
	DWORD dwVMBlockSize = 0;

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	std::vector<PreAnalysis_All_ExtensionSearch_FuncInfo> extSearchFuncInfo;

	while ((DWORD64)address < (qwEndAddress)) {
	
		PreAnalysis_FuncInfo localFuncInfo = { 0 }; //函数信息记录结构体

		DWORD64 qwFuncHeadAddr = FindFunctionHead((DWORD64)address, qwEndAddress, bFileType);
		if (qwFuncHeadAddr == 0) { break; }
		DWORD dwFuncHeadAddrVA = FOAToRVA32(pNt, qwFuncHeadAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
		DWORD dwRetnCodeLen = 0;
		DWORD64 qwFuncTailAddr = FindFunctionTail(qwFuncHeadAddr, qwEndAddress, bFileType, dwRetnCodeLen);
		if (qwFuncTailAddr == 0) { break; }
		DWORD dwFuncTailAddrVA = FOAToRVA32(pNt, qwFuncTailAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
		if (((qwFuncTailAddr + dwRetnCodeLen) - qwFuncHeadAddr) < MIN_ORIGINCODE_SIZE_CONDITION) {
			//虚拟化长度不够
			address = (BYTE*)(qwFuncTailAddr + dwRetnCodeLen);
			continue;
		}

		localFuncInfo.dwFuncHead_VirtualAddr = dwFuncHeadAddrVA;
		localFuncInfo.qwFuncHead_BufferAddr_Offset = qwFuncHeadAddr - (DWORD64)qwSectionStartAddress;
		localFuncInfo.dwFuncTail_VirtualAddr = dwFuncTailAddrVA;
		localFuncInfo.qwFuncTail_BufferAddr_Offset = qwFuncTailAddr - (DWORD64)qwSectionStartAddress;
		localFuncInfo.dwLastCodeLenght = dwRetnCodeLen;
		localFuncInfo.isVCSEHFunc = FALSE;
		localFuncInfo.dwLocalPointerToRawData = dwLocalPointerToRawData;

		// 处理VC-SEH异常
		DWORD dwVirtualScopeTableAddr = 0;
		if (IsVcSehFunction(qwFuncHeadAddr, qwFuncTailAddr, dwFuncHeadAddrVA, dwFuncTailAddrVA, bFileType, &dwVirtualScopeTableAddr) == TRUE) {

			//解析ScopeTable数组
			DWORD* pqwScopeTableAddr = (DWORD*)((DWORD64)RVAToFOA32(pNt, dwVirtualScopeTableAddr - pNt->OptionalHeader.ImageBase) + lpBuffer);

			localFuncInfo.isVCSEHFunc = TRUE;
			localFuncInfo.dwVcSehScopeTable_VirtualAddr = dwVirtualScopeTableAddr;
			localFuncInfo.qwVcSehScopeTable_BufferAddr_Offset = (DWORD64)pqwScopeTableAddr - (DWORD64)qwSectionStartAddress;

			for (UINT i = 0, uCount = 0; i < 100; i++) { //默认检测前100条DWORD
				if ((pqwScopeTableAddr[i] >= dwFuncHeadAddrVA) && (pqwScopeTableAddr[i] <= dwFuncTailAddrVA)) {
					*dwVCSehFuncSize += MIN_ORIGINCODE_SIZE_CONDITION;

				}
			}

		}


		BOOL isInclude = FALSE;
		for (UINT i = 0; i < extSearchFuncInfo.size(); i++) {
			if (extSearchFuncInfo[i].dwFuncAddrVA == dwFuncHeadAddrVA) {
				//此函数先前已被包括，取消此次函数拓展搜索过程
				isInclude = TRUE;
				break;
			}
		}
		if (isInclude == FALSE) {
			//此函数未被包括，说明此函数为新发现的函数

			PreAnalysis_All_ExtensionSearch_FuncInfo localExtSearchFuncInfo = { 0 };
			localExtSearchFuncInfo.dwFuncAddrVA = dwFuncHeadAddrVA;
			extSearchFuncInfo.push_back(localExtSearchFuncInfo);
		}

		dwVMBlockSize = 0;
		dwVMBlockNum += 1;

		conDisasm.EIP = qwFuncHeadAddr;
		conDisasm.VirtualAddr = (DWORD64)dwFuncHeadAddrVA;
		INT len = 0, Error = 0;
		while ((conDisasm.EIP <= qwEndAddress) && (!Error)) {
			len = Disasm((LPDISASM)&conDisasm);
			if (len != UNKNOWN_OPCODE) {
				if (conDisasm.EIP == (qwFuncTailAddr + dwRetnCodeLen)) {
					dwVMBlockSize = Align(dwVMBlockSize, 0x10);
					dwAllVMBlockSize += dwVMBlockSize;

					funcInfo->push_back(localFuncInfo); //将函数信息追加记录到数组里

					break;
				}
				if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP += LVMPROTECT_BEGIN_SIGNATURE_SIZE;
					conDisasm.VirtualAddr += LVMPROTECT_BEGIN_SIGNATURE_SIZE;
					continue;
				}
				if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP += LVMPROTECT_END_SIGNATURE_SIZE;
					conDisasm.VirtualAddr += LVMPROTECT_END_SIGNATURE_SIZE;
					continue;
				}

				if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP += VMPROTECT_BEGIN_SIGNATURE_SIZE;
					conDisasm.VirtualAddr += VMPROTECT_BEGIN_SIGNATURE_SIZE;
					continue;
				}
				if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP += VMPROTECT_END_SIGNATURE_SIZE;
					conDisasm.VirtualAddr += VMPROTECT_END_SIGNATURE_SIZE;
					continue;
				}
				if ((strcmp(conDisasm.Instruction.Mnemonic, "call") == 0) && (conDisasm.Operand1.OpType == Type_Immediat_Relative)) { //函数拓展搜索算法(仅应用于All模式)
					//Call Imm 
					//问题：存在递归的特殊情况，即存在函数调用其本身的特殊情况(已尝试解决，待观察)
					DWORD dwCallFuncAddrVA = (DWORD)conDisasm.Instruction.AddrValue;
					BOOL isInclude = FALSE;
					for (UINT i = 0; i < extSearchFuncInfo.size(); i++){
						if (extSearchFuncInfo[i].dwFuncAddrVA == dwCallFuncAddrVA) {
							//此函数先前已被包括，取消此次函数拓展搜索过程
							isInclude = TRUE;
							break;
						}
					}
					if (isInclude == FALSE) {
						//此函数未被包括，说明此函数为新发现的函数
						DWORD64 qwCallFuncAddr = RVAToFOA32(pNt, dwCallFuncAddrVA);
						BOOL IsFuncVaild = FALSE;
						if (qwCallFuncAddr != 0) {
							if (memcmp((LPVOID)qwCallFuncAddr, STD_FUNCTION_HEADCODE, 3) == 0) { //push ebp
								IsFuncVaild = TRUE;
							}
							if (memcmp((LPVOID)qwCallFuncAddr, STD_FUNCTION_HEADCODE2, 3) == 0) {
								IsFuncVaild = TRUE;
							}
							if (memcmp((LPVOID)qwCallFuncAddr, STD_FUNCTION_HEADCODE3, 3) == 0) {
								IsFuncVaild = TRUE;
							}
							if (IsFuncVaild == TRUE) {
								PreAnalysis_All_ExtensionSearch_FuncInfo localExtSearchFuncInfo = { 0 };
								localExtSearchFuncInfo.dwFuncAddrVA = dwCallFuncAddrVA;
								extSearchFuncInfo.push_back(localExtSearchFuncInfo);
							}
						}
					}
				}

				DWORD dwVMOpcodeLen = VMOpcodeProcessor(&conDisasm, NULL, TRUE);//指令虚拟化后的长度
				DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, NULL, NULL, len, NULL, NULL, dwFuncHeadAddrVA, dwFuncTailAddrVA, TRUE);//特殊指令所构建的代码占用的字节数
				DWORD dwVMUnknownOpcodeLen = 0;
				if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
					dwVMUnknownOpcodeLen = VMUnknownOpcodeProcessor(&conDisasm, NULL, NULL, NULL, len, TRUE);
				}

				dwVMBlockSize += dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen;

				conDisasm.EIP = conDisasm.EIP + len;
				conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
			}
			else {
				cout << "[-][PreLVMProtect]反汇编解析发生错误,VM虚拟化操作提前终止!" << endl;
				Error = 1;
			}
		}
		address = (BYTE*)(qwFuncTailAddr + dwRetnCodeLen);
	}

	cout << dec << extSearchFuncInfo.size() << hex << endl;
	for (UINT i = 0; i < extSearchFuncInfo.size(); i++){
		cout << "Ext Function: 0x" << extSearchFuncInfo[i].dwFuncAddrVA << endl;




	}
}