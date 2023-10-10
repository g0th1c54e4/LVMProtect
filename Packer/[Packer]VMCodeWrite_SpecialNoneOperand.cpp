#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"
#include "[Packer]VMCodeWriteFactory.h"

DWORD WINAPI Build_retn(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);

DWORD WINAPI SpecialOpcode0OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	//if (strcmp(pConDisasm->Instruction.Mnemonic, "ret") == 0) {
	if (pConDisasm->Instruction.BranchType == RetType) {
		return Build_retn(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	return 0;
}

DWORD WINAPI Build_retn(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	//if (onlyReturnLenght == TRUE) { return 6; }
	//
	//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_RETN);
	//*(WORD*)(pbVMBlockCode + 4) = (WORD)0x0000;
	//return 6;

	vmwf.vdRetn(0x0000);

	return vmwf.WriteEnd();
}