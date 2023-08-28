#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

//ÎÞ²Ù×÷Êý
DWORD WINAPI Opcode0OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	if (strcmp(pConDisasm->Instruction.Mnemonic, "pushad") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_PUSHAD;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "popad") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_POPAD;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "pushfd") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_PUSHFD;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "popfd") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_POPFD;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "nop") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_NOP;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "clc") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_CLC;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "stc") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_STC;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cmc") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_CMC;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cld") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_CLD;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "std") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_STD;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cli") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_CLI;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "sti") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_STI;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "leave") == 0) {
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = VM_LEAVE;
		return 1;
	}
	return 0;
}