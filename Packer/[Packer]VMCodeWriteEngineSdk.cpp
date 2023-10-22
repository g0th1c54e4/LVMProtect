#include <Windows.h>
#include "[Packer]basic_define.h"
#include "[Packer]VMCodeWrite.h"
#include "[Packer]VM.h"
#include "../StubInfo_Public.h"
#include "../VMInstructionSet.h"
#include "[Packer]BeaEngine_Asm.h"
#include <iostream>
using namespace std;

VOID WINAPI LVMProtect_PreAnalysis_SDK(DWORD64 qwSectionStartAddress, DWORD dwLocalPointerToRawData, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize, DWORD& dwVMBlockNum, DWORD* dwVCSehFuncSize, std::vector<PreAnalysis_FuncInfo>* funcInfo) {
	BYTE* address = (BYTE*)(qwSectionStartAddress);
	DWORD dwVMBlockSize = 0;
	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	while ((DWORD64)address < (qwEndAddress)) {
		if (memcmp(address, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
			PreAnalysis_FuncInfo localFuncInfo = { 0 }; //函数信息记录结构体

			DWORD64 qwFuncHeadAddr = FindSDKFunctionHead((DWORD64)address, qwSectionStartAddress, dwSectionSize, bFileType);
			if (qwFuncHeadAddr == 0) { return; }
			DWORD dwFuncHeadAddrVA = FOAToRVA32(pNt, qwFuncHeadAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
			DWORD dwRetnCodeLen = 0;
			DWORD64 qwFuncTailAddr = FindSDKFunctionTail((DWORD64)address, qwSectionStartAddress, dwSectionSize, bFileType, dwRetnCodeLen);
			if (qwFuncTailAddr == 0) { return; }
			DWORD dwFuncTailAddrVA = FOAToRVA32(pNt, qwFuncTailAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;

			//SDK方式暂时不判断虚拟化长度 if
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
			address += LVMPROTECT_BEGIN_SIGNATURE_SIZE;
		}
		else {
			address++;
		}
	}
}