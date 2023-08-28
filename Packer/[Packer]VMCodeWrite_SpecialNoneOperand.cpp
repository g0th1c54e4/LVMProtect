#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

DWORD WINAPI SpecialOpcode0OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	//if (strcmp(pConDisasm->Instruction.Mnemonic, "ret") == 0) {
	if (pConDisasm->Instruction.BranchType == RetType) {
		BYTE bVMOpcode = VMD_RETN;
		if (onlyReturnLenght == TRUE) { return 3; }

		*(pbVMBlockCode) = VMD_RETN;
		*(WORD*)(pbVMBlockCode + 1) = (WORD)0x0000;
		return 3;
	}

	return 0;
}