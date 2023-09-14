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
