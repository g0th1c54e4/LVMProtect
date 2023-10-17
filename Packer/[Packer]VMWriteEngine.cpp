#include <Windows.h>
#include "[Packer]basic_define.h"
#include "[Packer]VMCodeWrite.h"
#include "[Packer]VM.h"
#include "../StubInfo_Public.h"
#include "../VMInstructionSet.h"
#include "[Packer]BeaEngine_Asm.h"
#include <iostream>
using namespace std;

/*
VOID WINAPI GetAllVMBlockSize32(DWORD64 qwStartAddress, DWORD64 lpBuffer, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize) {
	cout << endl;
	BYTE* address = (BYTE*)(qwStartAddress);
	DWORD dwVMBlockSize = 0;

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)lpBuffer;
	PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD64)lpBuffer + pDos->e_lfanew);
	while (address < (BYTE*)(qwEndAddress - LVMPROTECT_BEGIN_SIGNATURE_SIZE + 1)) {
		if (memcmp(address, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
			//---------------------------------------
			dwVMBlockSize = 0;
			static int count = 0;
			count += 1;
			cout << " 发现第" << count << "块VMBlock!" << endl;
			cout << "_____________________________________" << endl;
			INT len = 0, Error = 0;
			conDisasm.EIP = (DWORD64)address + LVMPROTECT_BEGIN_SIGNATURE_SIZE;

			conDisasm.VirtualAddr = (DWORD64)FOAToRVA32(pNt, (DWORD)((DWORD64)address - (DWORD64)lpBuffer) + LVMPROTECT_BEGIN_SIGNATURE_SIZE) + (DWORD64)pNt->OptionalHeader.ImageBase;
			while ((!Error)) {
				len = Disasm((LPDISASM)&conDisasm);
				if (len != UNKNOWN_OPCODE) {
					if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
						//发现VM终止标志
						cout << "_____________________________________" << endl;

						DWORD dwOriginBlockSize = (DWORD64)conDisasm.EIP - (DWORD64)((DWORD64)address + LVMPROTECT_BEGIN_SIGNATURE_SIZE);
						cout << "        原始代码区域的大小为: 0x" << dwOriginBlockSize << " Bytes" << endl;
						cout << "        VM虚拟化后的大小为: 0x" << dwVMBlockSize << " Bytes" << endl << endl << endl;

						dwVMBlockSize = Align(dwVMBlockSize, 0x10);
						dwAllVMBlockSize += dwVMBlockSize;
						break;
					}

					DWORD dwVMOpcodeLen = VMOpcodeProcessor(&conDisasm, NULL, TRUE);//指令虚拟化后的长度
					DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, NULL, NULL, len, NULL, NULL, NULL, NULL, TRUE);//特殊指令所构建的代码占用的字节数
					DWORD dwVMUnknownOpcodeLen = 0;
					if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
						dwVMUnknownOpcodeLen = VMUnknownOpcodeProcessor(&conDisasm, NULL, NULL, NULL, len, TRUE);
					}

					dwVMBlockSize += dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen;


					cout << "|0x" << conDisasm.VirtualAddr << " | " << conDisasm.CompleteInstr << "              VirtualSize: 0x" << dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen << " Bytes" << endl;
					conDisasm.EIP = conDisasm.EIP + len;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
				}
				else {
					Error = 1;
				}
			}
			//---------------------------------------
			address += LVMPROTECT_BEGIN_SIGNATURE_SIZE;
		}
		else {
			address++;
		}
	}
	cout << endl;

}
*/
/*
VOID WINAPI SetVMBlock32(DWORD64 qwStartAddress, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA) {
	BYTE* address = (BYTE*)(qwStartAddress);

	DWORD dwVMBlockCodeIndex = 0;//用于VMBlock Code 的索引(第1块VMBlock,第2块VMBlock...)
	DWORD dwVMBlockCodeWriteOffset = 0;//写入VMBlock Code中具体字节位置的偏移(第1块VMBlock第1个字节,第1块VMBlock第2个字节...)

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	while (address < (BYTE*)(qwEndAddress - LVMPROTECT_BEGIN_SIGNATURE_SIZE + 1)) {
		if (memcmp(address, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
			//---------------------------------------
			//此时已到达VM起始标志
			dwVMBlockCodeWriteOffset = 0;
			INT len = 0, Error = 0;
			conDisasm.EIP = (DWORD64)address + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
			conDisasm.VirtualAddr = (DWORD64)FOAToRVA32(pNt, (DWORD)((DWORD64)address - (DWORD64)lpBuffer) + LVMPROTECT_BEGIN_SIGNATURE_SIZE) + (DWORD64)pNt->OptionalHeader.ImageBase;
			while ((!Error)) {
				len = Disasm((LPDISASM)&conDisasm);
				if (len != UNKNOWN_OPCODE) {
					if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
						//此时已到达VM终止标志
						DWORD dwOriginBlockSize = (DWORD64)conDisasm.EIP - (DWORD64)((DWORD64)address + LVMPROTECT_BEGIN_SIGNATURE_SIZE);

						//1.清除原始VM区域的数据[包括起始及终止标志](数据全部设为0x90)
						memset(address, 0x90, LVMPROTECT_BEGIN_SIGNATURE_SIZE + dwOriginBlockSize + LVMPROTECT_END_SIGNATURE_SIZE);

						//2.构建VMStart引导代码并写入
						//		push 字节码起始位置
						//		push VMEntry
						//		retn
						BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
						*(DWORD*)(code_VMEntryStub + 0x1) = pNt->OptionalHeader.ImageBase + dwVMBlockAreaBufferRVA + dwVMBlockCodeIndex; //字节码起始位置
						*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddress; //VMEntry入口地址
						RtlCopyMemory(address, code_VMEntryStub, sizeof(code_VMEntryStub));
						//----------------------------------------------
						dwVMBlockCodeWriteOffset = Align(dwVMBlockCodeWriteOffset, 0x10);
						dwVMBlockCodeIndex += dwVMBlockCodeWriteOffset;
						break;
					}
					BYTE* pbvmCode = (BYTE*)(lpVMBlockAreaBuffer + dwVMBlockCodeIndex);
					pbvmCode += dwVMBlockCodeWriteOffset;

					DWORD dwVMOpcodeLen = VMOpcodeProcessor(&conDisasm, pbvmCode, FALSE); //指令虚拟化后的长度
					DWORD dwVMBlockCodeVirtualAddr = FOAToRVA32(pNt, (DWORD)((DWORD64)pbvmCode - lpBuffer)) + pNt->OptionalHeader.ImageBase; //字节码指针的VA
					DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, pbvmCode, dwVMBlockCodeVirtualAddr, len, lpVMBlockAreaBuffer, dwVMEntryAddress, NULL, NULL, FALSE);//特殊指令所构建的代码占用的字节数(包括VMOpcode)

					DWORD dwVMUnknownOpcodeLen = 0;
					if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
						dwVMUnknownOpcodeLen = VMUnknownOpcodeProcessor(&conDisasm, pbvmCode, dwVMEntryAddress, dwVMBlockCodeVirtualAddr, len, FALSE);
					}

					dwVMBlockCodeWriteOffset += dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen;

					conDisasm.EIP = conDisasm.EIP + len;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
				}
				else {
					Error = 1;
				}
			};
			//---------------------------------------
			address += LVMPROTECT_BEGIN_SIGNATURE_SIZE;
		}
		else {
			address++;
		}
	}
}
*/

//SDK Functions

VOID WINAPI LVMProtect_PreAnalysis_SDKFunction(DWORD64 qwSectionStartAddress, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize, DWORD& dwVMBlockNum, DWORD* dwVCSehFuncSize) {
	BYTE* address = (BYTE*)(qwSectionStartAddress);
	DWORD dwVMBlockSize = 0;

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	while ((DWORD64)address < (qwEndAddress)) {
		if (memcmp(address, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
			DWORD64 qwFuncHeadAddr = FindSDKFunctionHead((DWORD64)address, qwSectionStartAddress, dwSectionSize, bFileType);
			if (qwFuncHeadAddr == 0) { return; }
			DWORD dwFuncHeadAddrVA = FOAToRVA32(pNt, qwFuncHeadAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
			DWORD dwRetnCodeLen = 0;
			DWORD64 qwFuncTailAddr = FindSDKFunctionTail((DWORD64)address, qwSectionStartAddress, dwSectionSize, bFileType, dwRetnCodeLen);
			if (qwFuncTailAddr == 0) { return; }
			DWORD dwFuncTailAddrVA = FOAToRVA32(pNt, qwFuncTailAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
			//if (((qwFuncTailAddr + dwRetnCodeLen) - qwFuncHeadAddr) < MIN_ORIGINCODE_SIZE_CONDITION) {
			//	//虚拟化长度不够
			//  //SDK方式还需要清空VM标志
			//	continue;
			//}
			
			// 处理VC-SEH异常
			DWORD dwVirtualScopeTableAddr = 0;
			if (IsVcSehFunction(qwFuncHeadAddr, qwFuncTailAddr, dwFuncHeadAddrVA, dwFuncTailAddrVA, bFileType, &dwVirtualScopeTableAddr) == TRUE) {
				
				//解析ScopeTable数组
				DWORD* pqwScopeTableAddr = (DWORD*)((DWORD64)RVAToFOA32(pNt, dwVirtualScopeTableAddr - pNt->OptionalHeader.ImageBase) + lpBuffer);
				for (UINT i = 0, uCount = 0; i < 100; i++) { //默认检测前100条DWORD
					if ((pqwScopeTableAddr[i] >= dwFuncHeadAddrVA) && (pqwScopeTableAddr[i] <= dwFuncTailAddrVA)) {
						*dwVCSehFuncSize += MIN_ORIGINCODE_SIZE_CONDITION;

					}
				}

			}

			dwVMBlockSize = 0;
			dwVMBlockNum += 1;

			conDisasm.EIP = qwFuncHeadAddr;
			conDisasm.VirtualAddr = (DWORD64)FOAToRVA32(pNt, (DWORD)(qwFuncHeadAddr - (DWORD64)lpBuffer)) + (DWORD64)pNt->OptionalHeader.ImageBase;
			INT len = 0, Error = 0;
			while ((conDisasm.EIP <= qwEndAddress) && (!Error)) {
				len = Disasm((LPDISASM)&conDisasm);
				if (len != UNKNOWN_OPCODE) {
					if (conDisasm.EIP == (qwFuncTailAddr + dwRetnCodeLen)) {
						dwVMBlockSize = Align(dwVMBlockSize, 0x10);
						dwAllVMBlockSize += dwVMBlockSize;
						break;
					}
					if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
						continue;
					}
					if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_END_SIGNATURE_SIZE;
						continue;
					}

					if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_BEGIN_SIGNATURE_SIZE;
						continue;
					}
					if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_END_SIGNATURE_SIZE;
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

VOID WINAPI LVMProtect_WriteVMCode_SDKFunction(DWORD64 qwSectionStartAddress, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD& dwEchoVMBlockNum, DWORD64& lpVCSehVMBlockAreaBuffer) {
	BYTE* address = (BYTE*)(qwSectionStartAddress);

	DWORD dwVMBlockCodeIndex = 0;//用于VMBlock Code 的索引(第1块VMBlock,第2块VMBlock...)
	DWORD dwVMBlockCodeWriteOffset = 0;//写入VMBlock Code中具体字节位置的偏移(第1块VMBlock第1个字节,第1块VMBlock第2个字节...)
	DWORD dwSubSignSize = 0; //VM标志所占用的字节，仅用于统计

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	while ((DWORD64)address < (qwEndAddress)) {
		if (memcmp(address, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
			DWORD64 qwFuncHeadAddr = FindSDKFunctionHead((DWORD64)address, qwSectionStartAddress, dwSectionSize, bFileType);
			if (qwFuncHeadAddr == 0) { return; }
			DWORD dwFuncHeadAddrVA = FOAToRVA32(pNt, qwFuncHeadAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
			DWORD dwRetnCodeLen = 0;
			DWORD64 qwFuncTailAddr = FindSDKFunctionTail((DWORD64)address, qwSectionStartAddress, dwSectionSize, bFileType, dwRetnCodeLen);
			if (qwFuncTailAddr == 0) { return; }
			DWORD dwFuncTailAddrVA = FOAToRVA32(pNt, qwFuncTailAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
			//if (((qwFuncTailAddr + dwRetnCodeLen) - qwFuncHeadAddr) < MIN_ORIGINCODE_SIZE_CONDITION) {
			//	//虚拟化长度不够
			//  //SDK方式还需要清空VM标志
			//	continue;
			//}

			dwVMBlockCodeWriteOffset = 0;
			dwSubSignSize = 0;
			dwEchoVMBlockNum += 1;
			cout << " 发现第" << dec << dwEchoVMBlockNum << hex << "块VMBlock" << endl;
			cout << " 函数头位置: 0x" << dwFuncHeadAddrVA << "    函数尾位置: 0x" << dwFuncTailAddrVA;
			cout << "    虚拟指令字节码位置: 0x" << pNt->OptionalHeader.ImageBase + dwVMBlockAreaBufferRVA + dwVMBlockCodeIndex << endl;


			// 处理VC-SEH异常
			DWORD dwVirtualScopeTableAddr = 0;
			std::vector<FillBackVCSehVMCodeInfo> fillBackVCSehInfoArray;
			fillBackVCSehInfoArray.clear();
			if (IsVcSehFunction(qwFuncHeadAddr, qwFuncTailAddr, dwFuncHeadAddrVA, dwFuncTailAddrVA, bFileType, &dwVirtualScopeTableAddr) == TRUE) {
				cout << endl << "[#][VC-SEH] 发现VC-SEH异常处理特征!   ScopeTable地址:0x" << dwVirtualScopeTableAddr << endl;
				//解析ScopeTable数组
				DWORD* pqwScopeTableAddr = (DWORD*)((DWORD64)RVAToFOA32(pNt, dwVirtualScopeTableAddr - pNt->OptionalHeader.ImageBase) + lpBuffer);
				for (UINT i = 0, uCount = 0; i < 100; i++) { //默认检测前100条DWORD
					if ((pqwScopeTableAddr[i] >= dwFuncHeadAddrVA) && (pqwScopeTableAddr[i] <= dwFuncTailAddrVA)) {

						cout << "[#][VC-SEH] Exception Function Address: 0x" << pqwScopeTableAddr[i];

						FillBackVCSehVMCodeInfo fillBackVcSeh = { 0 };
						DWORD64 qwVCSehFuncAddr = (DWORD64)RVAToFOA32(pNt, pqwScopeTableAddr[i] - pNt->OptionalHeader.ImageBase) + lpBuffer;
						DWORD dwVirtualVCSehVMBlockAreaBuffer = FOAToRVA32(pNt, lpVCSehVMBlockAreaBuffer - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;


						fillBackVcSeh.qwTargetCheckEIP = qwVCSehFuncAddr;
						fillBackVcSeh.pdwFillVMCodeAddr = (DWORD*)(lpVCSehVMBlockAreaBuffer + 1);
						pqwScopeTableAddr[i] = dwVirtualVCSehVMBlockAreaBuffer;

						BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
						*(DWORD*)(code_VMEntryStub + 0x1) = 0x8FFFFFFF; //字节码起始位置
						*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddress; //VMEntry入口地址
						RtlCopyMemory((LPVOID)lpVCSehVMBlockAreaBuffer, code_VMEntryStub, sizeof(code_VMEntryStub) - 1);
						lpVCSehVMBlockAreaBuffer += sizeof(code_VMEntryStub) - 1;

						fillBackVCSehInfoArray.push_back(fillBackVcSeh);

						cout << "      ScopeTable Point Set to 0x" << dwVirtualVCSehVMBlockAreaBuffer << endl;
					}
				}
				cout << "[#][VC-SEH] 异常处理VM虚拟化完成。" << endl;
			}

			cout << "_________________________________________________________________________" << endl;

			conDisasm.EIP = qwFuncHeadAddr;
			conDisasm.VirtualAddr = (DWORD64)FOAToRVA32(pNt, (DWORD)(qwFuncHeadAddr - (DWORD64)lpBuffer)) + (DWORD64)pNt->OptionalHeader.ImageBase;
			INT len = 0, Error = 0;
			while ((conDisasm.EIP <= qwEndAddress) && (!Error)) {
				len = Disasm((LPDISASM)&conDisasm);
				if (len != UNKNOWN_OPCODE) {
					if (conDisasm.EIP == (qwFuncTailAddr + dwRetnCodeLen)) {
						DWORD dwOriginBlockSize = (qwFuncTailAddr + dwRetnCodeLen) - qwFuncHeadAddr;

						//1.清除原始VM区域的数据[包括起始及终止标志](数据全部设为0x90)
						memset((LPVOID)qwFuncHeadAddr, 0x90, dwOriginBlockSize);

						//2.构建VMStart引导代码并写入
						BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
						*(DWORD*)(code_VMEntryStub + 0x1) = pNt->OptionalHeader.ImageBase + dwVMBlockAreaBufferRVA + dwVMBlockCodeIndex; //字节码起始位置
						*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddress; //VMEntry入口地址
						RtlCopyMemory((LPVOID)qwFuncHeadAddr, code_VMEntryStub, sizeof(code_VMEntryStub) - 1);
						//----------------------------------------------

						cout << "|________________________________________________________________________" << endl;

						cout << "        原始代码区域的大小为: 0x" << dwOriginBlockSize - dwSubSignSize << " Bytes" << endl;
						cout << "        VM虚拟化后的大小为: 0x" << dwVMBlockCodeWriteOffset << " Bytes" << endl << endl << endl;

						dwVMBlockCodeWriteOffset = Align(dwVMBlockCodeWriteOffset, 0x10);
						dwVMBlockCodeIndex += dwVMBlockCodeWriteOffset;
						break;
					}
					if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
						dwSubSignSize += LVMPROTECT_BEGIN_SIGNATURE_SIZE;
						continue;
					}
					if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_END_SIGNATURE_SIZE;
						dwSubSignSize += LVMPROTECT_END_SIGNATURE_SIZE;
						continue;
					}

					if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_BEGIN_SIGNATURE_SIZE;
						dwSubSignSize += VMPROTECT_BEGIN_SIGNATURE_SIZE;
						continue;
					}
					if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_END_SIGNATURE_SIZE;
						dwSubSignSize += VMPROTECT_END_SIGNATURE_SIZE;
						continue;
					}

					BYTE* pbvmCode = (BYTE*)(lpVMBlockAreaBuffer + dwVMBlockCodeIndex);
					pbvmCode += dwVMBlockCodeWriteOffset;

					//异常处理字节码回填
					for (UINT i = 0; i < fillBackVCSehInfoArray.size(); i++) {
						if (fillBackVCSehInfoArray[i].qwTargetCheckEIP == conDisasm.EIP) {
							DWORD dwFillVmCodeAddr = FOAToRVA32(pNt, (DWORD)((DWORD64)pbvmCode - lpBuffer)) + pNt->OptionalHeader.ImageBase;//pbvmCode
							*fillBackVCSehInfoArray[i].pdwFillVMCodeAddr = dwFillVmCodeAddr;
						}
					}

					DWORD dwVMOpcodeLen = VMOpcodeProcessor(&conDisasm, pbvmCode, FALSE); //指令虚拟化后的长度
					DWORD dwVMBlockCodeVirtualAddr = FOAToRVA32(pNt, (DWORD)((DWORD64)pbvmCode - lpBuffer)) + pNt->OptionalHeader.ImageBase; //字节码指针的VA
					DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, pbvmCode, dwVMBlockCodeVirtualAddr, len, lpVMBlockAreaBuffer, dwVMEntryAddress, dwFuncHeadAddrVA, dwFuncTailAddrVA, FALSE);//特殊指令所构建的代码占用的字节数(包括VMOpcode)

					DWORD dwVMUnknownOpcodeLen = 0;
					if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
						dwVMUnknownOpcodeLen = VMUnknownOpcodeProcessor(&conDisasm, pbvmCode, dwVMEntryAddress, dwVMBlockCodeVirtualAddr, len, FALSE);
					}

					dwVMBlockCodeWriteOffset += dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen;
					cout << "| 0x" << conDisasm.VirtualAddr << " | ";
					cout << "VirtualSize: 0x" << dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen << " Bytes" << "       ";
					cout << "字节码位置: 0x" << dwVMBlockCodeVirtualAddr << "          ";
					cout << conDisasm.CompleteInstr << endl;


					conDisasm.EIP = conDisasm.EIP + len;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
				}
				else {
					cout << "[-][LVMProtect]反汇编解析发生错误,VM虚拟化操作提前终止!" << endl;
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


// All Functions


VOID WINAPI LVMProtect_PreAnalysis_AllFunction(DWORD64 qwSectionStartAddress, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize, DWORD& dwVMBlockNum, DWORD* dwVCSehFuncSize) {
	BYTE* address = (BYTE*)(qwSectionStartAddress);
	DWORD dwVMBlockSize = 0;

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;

	while ((DWORD64)address < (qwEndAddress)) {
		DWORD64 qwFuncHeadAddr = FindFunctionHead((DWORD64)address, qwEndAddress, bFileType);
		if (qwFuncHeadAddr == 0) { return; }
		DWORD dwFuncHeadAddrVA = FOAToRVA32(pNt, qwFuncHeadAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
		DWORD dwRetnCodeLen = 0;
		DWORD64 qwFuncTailAddr = FindFunctionTail(qwFuncHeadAddr, qwEndAddress, bFileType, dwRetnCodeLen);
		if (qwFuncTailAddr == 0) { return; }
		DWORD dwFuncTailAddrVA = FOAToRVA32(pNt, qwFuncTailAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
		if (((qwFuncTailAddr + dwRetnCodeLen) - qwFuncHeadAddr) < MIN_ORIGINCODE_SIZE_CONDITION) {
			//虚拟化长度不够
			address = (BYTE*)(qwFuncTailAddr + dwRetnCodeLen);
			continue;
		}

		// 处理VC-SEH异常
		DWORD dwVirtualScopeTableAddr = 0;
		if (IsVcSehFunction(qwFuncHeadAddr, qwFuncTailAddr, dwFuncHeadAddrVA, dwFuncTailAddrVA, bFileType, &dwVirtualScopeTableAddr) == TRUE) {

			//解析ScopeTable数组
			DWORD* pqwScopeTableAddr = (DWORD*)((DWORD64)RVAToFOA32(pNt, dwVirtualScopeTableAddr - pNt->OptionalHeader.ImageBase) + lpBuffer);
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
					break;
				}
				if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
					continue;
				}
				if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_END_SIGNATURE_SIZE;
					continue;
				}

				if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_BEGIN_SIGNATURE_SIZE;
					continue;
				}
				if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_END_SIGNATURE_SIZE;
					continue;
				}

				//交叉引用分析(仅针对AllFunction)
				//针对Call Imm类型，即Call偏移量类型的调用，将地址加入到一个数组里边，然后在主动分析结束之后再解析数组里边的地址并也一个个进行VM分析
				//深度搜索算法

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
}


VOID WINAPI LVMProtect_WriteVMCode_AllFunction(DWORD64 qwSectionStartAddress, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD& dwEchoVMBlockNum, DWORD64& lpVCSehVMBlockAreaBuffer) {
	BYTE* address = (BYTE*)(qwSectionStartAddress);

	DWORD dwVMBlockCodeIndex = 0;//用于VMBlock Code 的索引(第1块VMBlock,第2块VMBlock...)
	DWORD dwVMBlockCodeWriteOffset = 0;//写入VMBlock Code中具体字节位置的偏移(第1块VMBlock第1个字节,第1块VMBlock第2个字节...)
	DWORD dwSubSignSize = 0; //VM标志所占用的字节，仅用于统计

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	BYTE* pbVCSehVMBlockAreaBuffer = (BYTE*)lpVCSehVMBlockAreaBuffer;
	
	while ((DWORD64)address < (qwEndAddress)) {
		DWORD64 qwFuncHeadAddr = FindFunctionHead((DWORD64)address, qwEndAddress, bFileType);
		if (qwFuncHeadAddr == 0) { return; }
		DWORD dwFuncHeadAddrVA = FOAToRVA32(pNt, qwFuncHeadAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
		DWORD dwRetnCodeLen = 0;
		DWORD64 qwFuncTailAddr = FindFunctionTail(qwFuncHeadAddr, qwEndAddress, bFileType, dwRetnCodeLen);
		if (qwFuncTailAddr == 0) { return; }
		DWORD dwFuncTailAddrVA = FOAToRVA32(pNt, qwFuncTailAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
		if (((qwFuncTailAddr + dwRetnCodeLen) - qwFuncHeadAddr) < MIN_ORIGINCODE_SIZE_CONDITION) {
			//虚拟化长度不够
			address = (BYTE*)(qwFuncTailAddr + dwRetnCodeLen);
			continue;
		}

		//if (dwFuncHeadAddrVA != 0x00402195) {
		//	//DEBUG   0x00402195函数有问题 (将此函数VM之后程序会崩溃出错)
		//	address = (BYTE*)(qwFuncTailAddr + dwRetnCodeLen);
		//	continue;
		//}

		dwVMBlockCodeWriteOffset = 0;
		dwSubSignSize = 0;
		dwEchoVMBlockNum += 1;
		cout << " 发现第" << dec << dwEchoVMBlockNum << hex << "块VMBlock" << endl;
		cout << " 函数头位置: 0x" << dwFuncHeadAddrVA << "    函数尾位置: 0x" << dwFuncTailAddrVA;
		cout << "    虚拟指令字节码位置: 0x" << pNt->OptionalHeader.ImageBase + dwVMBlockAreaBufferRVA + dwVMBlockCodeIndex << endl;

		// 处理VC-SEH异常
		DWORD dwVirtualScopeTableAddr = 0;
		std::vector<FillBackVCSehVMCodeInfo> fillBackVCSehInfoArray;
		fillBackVCSehInfoArray.clear();
		if (IsVcSehFunction(qwFuncHeadAddr, qwFuncTailAddr, dwFuncHeadAddrVA, dwFuncTailAddrVA, bFileType, &dwVirtualScopeTableAddr) == TRUE) {
			cout << endl <<"[#][VC-SEH] 发现VC-SEH异常处理特征!   ScopeTable地址:0x" << dwVirtualScopeTableAddr << endl;
			//解析ScopeTable数组
			DWORD* pqwScopeTableAddr = (DWORD*)((DWORD64)RVAToFOA32(pNt, dwVirtualScopeTableAddr - pNt->OptionalHeader.ImageBase) + lpBuffer);
			for (UINT i = 0, uCount = 0; i < 100; i++) { //默认检测前100条DWORD
				if ((pqwScopeTableAddr[i] >= dwFuncHeadAddrVA) && (pqwScopeTableAddr[i] <= dwFuncTailAddrVA)) {

					cout << "[#][VC-SEH] Exception Function Address: 0x" << pqwScopeTableAddr[i];

					FillBackVCSehVMCodeInfo fillBackVcSeh = { 0 };
					DWORD64 qwVCSehFuncAddr = (DWORD64)RVAToFOA32(pNt, pqwScopeTableAddr[i] - pNt->OptionalHeader.ImageBase) + lpBuffer;
					DWORD dwVirtualVCSehVMBlockAreaBuffer = FOAToRVA32(pNt, lpVCSehVMBlockAreaBuffer - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;


					fillBackVcSeh.qwTargetCheckEIP = qwVCSehFuncAddr;
					fillBackVcSeh.pdwFillVMCodeAddr = (DWORD*)(lpVCSehVMBlockAreaBuffer + 1);
					pqwScopeTableAddr[i] = dwVirtualVCSehVMBlockAreaBuffer;

					BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
					*(DWORD*)(code_VMEntryStub + 0x1) = 0x8FFFFFFF; //字节码起始位置
					*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddress; //VMEntry入口地址
					RtlCopyMemory((LPVOID)lpVCSehVMBlockAreaBuffer, code_VMEntryStub, sizeof(code_VMEntryStub) - 1);
					lpVCSehVMBlockAreaBuffer += sizeof(code_VMEntryStub) - 1;

					fillBackVCSehInfoArray.push_back(fillBackVcSeh);

					cout << "      ScopeTable Point Set to 0x" << dwVirtualVCSehVMBlockAreaBuffer << endl;
				}
			}
			cout << "[#][VC-SEH] 异常处理VM虚拟化完成。" << endl;
		}

		cout << "_________________________________________________________________________" << endl;
		conDisasm.EIP = qwFuncHeadAddr;
		conDisasm.VirtualAddr = (DWORD64)dwFuncHeadAddrVA;
		INT len = 0, Error = 0;
		while ((conDisasm.EIP <= qwEndAddress) && (!Error)) {
			len = Disasm((LPDISASM)&conDisasm);
			if (len != UNKNOWN_OPCODE) {
				if (conDisasm.EIP == (qwFuncTailAddr + dwRetnCodeLen)) {
					DWORD dwOriginBlockSize = (qwFuncTailAddr + dwRetnCodeLen) - qwFuncHeadAddr;

					//1.清除原始VM区域的数据[包括起始及终止标志](数据全部设为0x90)
					memset((LPVOID)qwFuncHeadAddr, 0x90, dwOriginBlockSize);

					//2.构建VMStart引导代码并写入
					BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
					*(DWORD*)(code_VMEntryStub + 0x1) = pNt->OptionalHeader.ImageBase + dwVMBlockAreaBufferRVA + dwVMBlockCodeIndex; //字节码起始位置
					*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddress; //VMEntry入口地址
					RtlCopyMemory((LPVOID)qwFuncHeadAddr, code_VMEntryStub, sizeof(code_VMEntryStub) - 1);
					//----------------------------------------------

					cout << "|________________________________________________________________________" << endl;

					cout << "        原始代码区域的大小为: 0x" << dwOriginBlockSize - dwSubSignSize << " Bytes" << endl;
					cout << "        VM虚拟化后的大小为: 0x" << dwVMBlockCodeWriteOffset << " Bytes" << endl << endl << endl;

					dwVMBlockCodeWriteOffset = Align(dwVMBlockCodeWriteOffset, 0x10);
					dwVMBlockCodeIndex += dwVMBlockCodeWriteOffset;
					break;
				}
				if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
					continue;
				}
				if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_END_SIGNATURE_SIZE;
					continue;
				}

				if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_BEGIN_SIGNATURE_SIZE;
					continue;
				}
				if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
					conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_END_SIGNATURE_SIZE;
					continue;
				}
				
				//交叉引用分析(仅针对AllFunction)
				//针对Call Imm类型，即Call偏移量类型的调用，将地址加入到一个数组里边，然后在主动分析结束之后再解析数组里边的地址并也一个个进行VM分析
				//深度搜索算法

				BYTE* pbvmCode = (BYTE*)(lpVMBlockAreaBuffer + dwVMBlockCodeIndex);
				pbvmCode += dwVMBlockCodeWriteOffset;

				//异常处理字节码回填
				for (UINT i = 0; i < fillBackVCSehInfoArray.size(); i++){
					if (fillBackVCSehInfoArray[i].qwTargetCheckEIP == conDisasm.EIP) {
						DWORD dwFillVmCodeAddr = FOAToRVA32(pNt, (DWORD)((DWORD64)pbvmCode - lpBuffer)) + pNt->OptionalHeader.ImageBase;//pbvmCode
						*fillBackVCSehInfoArray[i].pdwFillVMCodeAddr = dwFillVmCodeAddr;
					}
				}

				DWORD dwVMOpcodeLen = VMOpcodeProcessor(&conDisasm, pbvmCode, FALSE); //指令虚拟化后的长度
				DWORD dwVMBlockCodeVirtualAddr = FOAToRVA32(pNt, (DWORD)((DWORD64)pbvmCode - lpBuffer)) + pNt->OptionalHeader.ImageBase; //字节码指针的VA
				DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, pbvmCode, dwVMBlockCodeVirtualAddr, len, lpVMBlockAreaBuffer, dwVMEntryAddress, dwFuncHeadAddrVA, dwFuncTailAddrVA, FALSE);//特殊指令所构建的代码占用的字节数(包括VMOpcode)

				DWORD dwVMUnknownOpcodeLen = 0;
				if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
					dwVMUnknownOpcodeLen = VMUnknownOpcodeProcessor(&conDisasm, pbvmCode, dwVMEntryAddress, dwVMBlockCodeVirtualAddr, len, FALSE);
				}

				dwVMBlockCodeWriteOffset += dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen;
				cout << "| 0x" << conDisasm.VirtualAddr << " | ";
				cout << "VirtualSize: 0x" << dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen << " Bytes" << "       ";
				cout << "字节码位置: 0x" << dwVMBlockCodeVirtualAddr << "          ";
				cout << conDisasm.CompleteInstr << endl;

				conDisasm.EIP = conDisasm.EIP + len;
				conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
			}
			else {
				cout << "[-][LVMProtect]反汇编解析发生错误,VM虚拟化操作提前终止!" << endl;
				Error = 1;
			}
		}
		address = (BYTE*)(qwFuncTailAddr + dwRetnCodeLen);
	}
}