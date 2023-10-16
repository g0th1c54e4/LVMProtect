#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"
#include "[Packer]VMCodeWriteFactory.h"

DWORD WINAPI Build_pushad(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_popad(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_pushfd(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_popfd(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_nop(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_clc(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_stc(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_cmc(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_cld(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_std(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_cli(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_sti(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_leave(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);

//ÎÞ²Ù×÷Êý
DWORD WINAPI Opcode0OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	
	if (strcmp(pConDisasm->Instruction.Mnemonic, "pushad") == 0) {
		return Build_pushad(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "popad") == 0) {
		return Build_popad(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "pushfd") == 0) {
		return Build_pushfd(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "popfd") == 0) {
		return Build_popfd(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "nop") == 0) {
		return Build_nop(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "clc") == 0) {
		return Build_clc(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "stc") == 0) {
		return Build_stc(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cmc") == 0) {
		return Build_cmc(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cld") == 0) {
		return Build_cld(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "std") == 0) {
		return Build_std(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cli") == 0) {
		return Build_cli(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "sti") == 0) {
		return Build_sti(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "leave") == 0) {
		return Build_leave(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}
	return 0;
}

DWORD WINAPI Build_pushad(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_PUSHAD);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_PUSHAD);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_popad(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_POPAD);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_POPAD);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_pushfd(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_PUSHFD);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_PUSHFD);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_popfd(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_POPFD);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_POPFD);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_nop(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght)   {
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_NOP);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_NOP);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_clc(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght)   {
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_CLC);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_CLC);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_stc(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght)   {
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_STC);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_STC);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_cmc(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght)   {
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_CMC);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_CMC);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_cld(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght)   {
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_CLD);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_CLD);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_std(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght)   {
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_STD);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_STD);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_cli(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght)   {
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_CLI);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_CLI);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_sti(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght)   {
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_STI);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_STI);

	return vmwf.WriteEnd();
}

DWORD WINAPI Build_leave(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	//if (onlyReturnLenght == TRUE) { return 4; }
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VM_LEAVE);
	//return 4;

	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	vmwf.BuildVMOpcode(0x00, VM_LEAVE);

	return vmwf.WriteEnd();
}
