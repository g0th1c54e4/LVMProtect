#include <Windows.h>
#include <iostream>
#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"
#include "[Packer]BeaEngine_Asm.h"
using namespace std;

DWORD WINAPI VMOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	DWORD dwOperandNum = GetOperandNum(pConDisasm);//获取操作数数量
	DWORD dwVMBlockCodeLen = 0;
	switch (dwOperandNum) {
	case 0://无操作数
		dwVMBlockCodeLen = Opcode0OperandHandle(pConDisasm, pbVMBlockCode, onlyReturnLenght);
		break;
	case 1://单操作数
		dwVMBlockCodeLen = Opcode1OperandHandle(pConDisasm, pbVMBlockCode, onlyReturnLenght);
		break;
	case 2://双操作数
		dwVMBlockCodeLen = Opcode2OperandHandle(pConDisasm, pbVMBlockCode, onlyReturnLenght);
		break;
	}
	return dwVMBlockCodeLen;
}

DWORD WINAPI VMSpecialOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	//dwFuncHeadVA及dwFuncTailVA为0时，则调用是从JumpOffsetCount来的
	DWORD dwOperandNum = GetOperandNum(pConDisasm);//获取操作数数量
	DWORD dwVMBlockCodeLen = 0;
	switch (dwOperandNum) {
	case 0://无操作数
		dwVMBlockCodeLen = SpecialOpcode0OperandHandle(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
		break;
	case 1://单操作数
		dwVMBlockCodeLen = SpecialOpcode1OperandHandle(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
		break;
	case 2://双操作数
		dwVMBlockCodeLen = SpecialOpcode2OperandHandle(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
		break;
	}
	return dwVMBlockCodeLen;
}

DWORD WINAPI VMUnknownOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMEntryAddr, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, BOOL onlyReturnLenght){
	BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
	if (onlyReturnLenght == TRUE) { return (12 + dwOriginCodelen + sizeof(code_VMEntryStub) + 1); }

	*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
	*(DWORD*)(pbVMBlockCode + 4) = (DWORD)(dwVMBlockCodeVirtualAddress + 12); //要跳转的地址

	*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_UNKNOWN_OPCODE);

	*(DWORD*)(code_VMEntryStub + 0x1) = (dwVMBlockCodeVirtualAddress + 12 + dwOriginCodelen + sizeof(code_VMEntryStub) + 1); //写入下一个字节码的位置
	*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddr; //VMEntry入口地址
	RtlCopyMemory((pbVMBlockCode + 12 + dwOriginCodelen), code_VMEntryStub, sizeof(code_VMEntryStub) - 1);
	RtlCopyMemory((LPVOID)(pbVMBlockCode + 12), (LPVOID)pConDisasm->EIP, dwOriginCodelen);

	return (12 + dwOriginCodelen + sizeof(code_VMEntryStub) + 1);
}

DWORD WINAPI VMOpcodeProcessor_VCSEH3(DWORD64 qwFuncHeadAddr, DWORD dwVirtualFuncHeadAddr, DWORD64 qwFuncTailAddr, DWORD dwVirtualFuncTailAddr, DWORD64 qwScopeTableAddr, std::vector<DWORD64>* JmpFuncAddressArray, PIMAGE_NT_HEADERS32 pNt, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD* pdwVMBlockCodeIndex, DWORD64 lpBuffer) {
	//目前只能处理__try/__except,还无法处理__try/__finally
	//我们要做的就是把Filter和Handler的VM_EntryStub都换到其他地方(更换ScopeTable地址),然后常规地翻译成虚拟字节码
	//然后返回让VMOpcodeWriteEngine接着处理整个函数就可以了
	//所以你只管处理Filter和Handler就可以了
	DWORD* pdwScopeTable = (DWORD*)qwScopeTableAddr;
	
	std::vector<DWORD> FilterFuncAddrArray;
	std::vector<DWORD> HandlerFuncAddrArray;
	for (UINT i = 0, uCount = 0; i < 50 * sizeof(DWORD); i++) { //默认检测50条DWORD
		if ((pdwScopeTable[i] >= dwVirtualFuncHeadAddr) && (pdwScopeTable[i] <= dwVirtualFuncTailAddr)) {
			uCount += 1;
			if (uCount % 2 == 0) {
				HandlerFuncAddrArray.push_back(pdwScopeTable[i]);
			}
			else {
				FilterFuncAddrArray.push_back(pdwScopeTable[i]);
			}
			
		}
	}
	//先处理Fliter Function
	for (UINT i = 0; i < FilterFuncAddrArray.size(); i++) {
		cout << "[#][VC-SEH3] Filter Head Address: 0x" << FilterFuncAddrArray[i];
		DWORD64 qwFilterFuncHeadAddr = (DWORD64)RVAToFOA32(pNt, FilterFuncAddrArray[i] - pNt->OptionalHeader.ImageBase) + lpBuffer;
		DWORD dwRetnCodeLen = 0;
		DWORD64 qwFilterFuncTailAddr = FindFunctionTailNew(qwFilterFuncHeadAddr, qwFuncTailAddr, bFileType, dwRetnCodeLen);
		if (qwFilterFuncTailAddr == 0) { return 0; }
		// 函数大小: (qwFilterFuncTailAddr + dwRetnCodeLen) - qwFilterFuncHeadAddr
		//仅用于输出提示
		DWORD dwVirtualFilterTailFuncAddr = FilterFuncAddrArray[i] + (qwFilterFuncTailAddr - qwFilterFuncHeadAddr);
		cout << "   Filter Tail Address: 0x" << dwVirtualFilterTailFuncAddr << endl;


	}

	//再处理Handler Function
	for (UINT i = 0; i < HandlerFuncAddrArray.size(); i++) {
		cout << "[#][VC-SEH3] Handler Head Address: 0x" << HandlerFuncAddrArray[i];
		DWORD64 qwHandlerFuncHeadAddr = (DWORD64)RVAToFOA32(pNt, HandlerFuncAddrArray[i] - pNt->OptionalHeader.ImageBase) + lpBuffer;
		DWORD dwRetnCodeLen = 0;
		DWORD64 qwHandlerFuncTailAddr = 0;
		DWORD64 qwHandlerFuncCount = qwFuncTailAddr;//记录在Handler的前面而又最近的跳转地址
		for (UINT i2 = 0; i2 < JmpFuncAddressArray->size(); i2++) {
			DWORD64 qwHandlerJumpFuncAddr = (DWORD64)RVAToFOA32(pNt, (*JmpFuncAddressArray)[i2] - pNt->OptionalHeader.ImageBase) + lpBuffer;
			if (qwHandlerFuncHeadAddr > qwHandlerJumpFuncAddr) {
				continue;
			}
			else {
				if (qwHandlerFuncCount > qwHandlerJumpFuncAddr) {
					qwHandlerFuncCount = qwHandlerJumpFuncAddr;
				}
			}
		}
		qwHandlerFuncTailAddr = qwHandlerFuncCount;
		//仅用于输出提示
		DWORD dwVirtualHandlerTailFuncAddr = HandlerFuncAddrArray[i] + (qwHandlerFuncTailAddr - qwHandlerFuncHeadAddr);
		cout << "   Handler Tail Address: 0x" << dwVirtualHandlerTailFuncAddr << endl;



	}




	return 0;
}