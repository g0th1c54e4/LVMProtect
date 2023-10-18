#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"
#include "[Packer]VMCodeWriteFactory.h"

DWORD WINAPI Build_call(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_loop(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_loope(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_loopne(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jmp(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jo(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jno(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jb(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jnb(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_je(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jne(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jna(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_ja(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_js(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jns(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jp(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jnp(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jl(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jnl(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jng(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jg(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jecxz(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_jcxz(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);
DWORD WINAPI Build_retn(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght);

DWORD WINAPI SpecialOpcode1OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	
	//if (strcmp(pConDisasm->Instruction.Mnemonic, "call") == 0) {
	if (pConDisasm->Instruction.BranchType == CallType) {
		return Build_call(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	if ((strcmp(pConDisasm->Instruction.Mnemonic, "loop") == 0) && (pConDisasm->Instruction.BranchType == JE)) {
		return Build_loop(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	if ((strcmp(pConDisasm->Instruction.Mnemonic, "loope") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "loopz") == 0) && (pConDisasm->Instruction.BranchType == JE)) {
		return Build_loope(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	if ((strcmp(pConDisasm->Instruction.Mnemonic, "loopne") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "loopnz") == 0) && (pConDisasm->Instruction.BranchType == JNE)) {
		return Build_loopne(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "retn") == 0) {
	if (pConDisasm->Instruction.BranchType == RetType) {
		return Build_retn(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}
	//可以判断第一个字符是不是'j'
	
	//这里可以优化一下，助记符的字符串判断和指令类型都可以判断一下
	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jmp") == 0) {
	if (pConDisasm->Instruction.BranchType == JmpType) {
		return Build_jmp(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "je") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jz") == 0) {
	if (pConDisasm->Instruction.BranchType == JE) {
		return Build_je(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jne") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnz") == 0) {
	if (pConDisasm->Instruction.BranchType == JNE) {
		return Build_jne(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jg") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnle") == 0) {
	if (pConDisasm->Instruction.BranchType == JG) {
		return Build_jg(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "ja") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnbe") == 0) {
	if (pConDisasm->Instruction.BranchType == JA) {
		return Build_ja(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jae") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnb") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnc") == 0) {
	if (pConDisasm->Instruction.BranchType == JNB) {
		return Build_jnb(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jb") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jc") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnae") == 0) {
	if (pConDisasm->Instruction.BranchType == JB) {
		return Build_jb(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jle") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jng") == 0 ) {
	if (pConDisasm->Instruction.BranchType == JNG) {
		return Build_jng(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jge") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnl") == 0) {
	if (pConDisasm->Instruction.BranchType == JNL) {
		return Build_jnl(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jl") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnge") == 0) {
	if (pConDisasm->Instruction.BranchType == JL) {
		return Build_jl(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jnp") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jpo") == 0) {
	if (pConDisasm->Instruction.BranchType == JNP) {
		return Build_jnp(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jp") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jpe") == 0) {
	if (pConDisasm->Instruction.BranchType == JP) {
		return Build_jp(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jbe") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jna") == 0) {
	if (pConDisasm->Instruction.BranchType == JNA) {
		return Build_jna(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jo") == 0) {
	if (pConDisasm->Instruction.BranchType == JO) {
		return Build_jo(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jno") == 0) {
	if (pConDisasm->Instruction.BranchType == JNO) {
		return Build_jno(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "js") == 0) {
	if (pConDisasm->Instruction.BranchType == JS) {
		return Build_js(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jns") == 0) {
	if (pConDisasm->Instruction.BranchType == JNS) {
		return Build_jns(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}
	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jecxz") == 0) {
	if ((strcmp(pConDisasm->Instruction.Mnemonic, "jecxz") == 0) && (pConDisasm->Instruction.BranchType == JECXZ)) {
		return Build_jecxz(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}
	if ((strcmp(pConDisasm->Instruction.Mnemonic, "jcxz") == 0) && (pConDisasm->Instruction.BranchType == JECXZ)) {
		return Build_jcxz(pConDisasm, pbVMBlockCode, dwVMBlockCodeVirtualAddress, dwOriginCodelen, lpVMBlockAreaBuffer, dwVMEntryAddr, dwFuncHeadVA, dwFuncTailVA, onlyReturnLenght);
	}

	return 0;
}

DWORD WINAPI Build_call(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)  {
	//VMCodeWriteFactory vmwf;
	//vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数1
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Register) {
		BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
		if (onlyReturnLenght == TRUE) { return 17 + sizeof(code_VMEntryStub); }

		*(DWORD*)(pbVMBlockCode) = FillVMOpcode(4, VMD_PUSH_REG32);
		*(pbVMBlockCode + 4) = GprGetRegOffset(operand1->Registers.gpr); //跳转地址

		*(DWORD*)(pbVMBlockCode + 5) = FillVMOpcode(9, VMD_PUSH_IMM32);
		*(DWORD*)(pbVMBlockCode + 9) = (DWORD)(dwVMBlockCodeVirtualAddress + 17); //返回地址

		*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(17, VM_CALL);

		*(DWORD*)(code_VMEntryStub + 0x1) = (dwVMBlockCodeVirtualAddress + 17 + sizeof(code_VMEntryStub));//下一个字节码起始位置
		*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddr; //VMEntry入口地址
		RtlCopyMemory((pbVMBlockCode + 17), code_VMEntryStub, sizeof(code_VMEntryStub) - 1);

		return 17 + sizeof(code_VMEntryStub);
	}

	if (operand1->OpType == Type_Memory) {
		BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
		if (onlyReturnLenght == TRUE) { return 33 + sizeof(code_VMEntryStub); }

		*(DWORD*)(pbVMBlockCode) = FillVMOpcode(4, VMD_PUSH_MEM32);
		FillMemParam(operand1, pbVMBlockCode + 4);

		*(DWORD*)(pbVMBlockCode + 21) = FillVMOpcode(25, VMD_PUSH_IMM32);
		*(DWORD*)(pbVMBlockCode + 25) = (DWORD)(dwVMBlockCodeVirtualAddress + 33);

		*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(33, VM_CALL);

		*(DWORD*)(code_VMEntryStub + 0x1) = (dwVMBlockCodeVirtualAddress + 33 + sizeof(code_VMEntryStub)); //字节码起始位置
		*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddr; //VMEntry入口地址
		RtlCopyMemory((pbVMBlockCode + 33), code_VMEntryStub, sizeof(code_VMEntryStub) - 1);

		return 33 + sizeof(code_VMEntryStub);
	}

	if (operand1->OpType == Type_Immediat_Relative) {
		BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
		if (onlyReturnLenght == TRUE) { return 20 + sizeof(code_VMEntryStub); }

		*(DWORD*)(pbVMBlockCode) = FillVMOpcode(4, VMD_PUSH_IMM32);
		*(DWORD*)(pbVMBlockCode + 4) = dwTargetJumpAddress;

		*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(12, VMD_PUSH_IMM32);
		*(DWORD*)(pbVMBlockCode + 12) = (DWORD)(dwVMBlockCodeVirtualAddress + 20);

		*(DWORD*)(pbVMBlockCode + 16) = FillVMOpcode(20, VM_CALL);

		*(DWORD*)(code_VMEntryStub + 0x1) = (dwVMBlockCodeVirtualAddress + 20 + sizeof(code_VMEntryStub)); //字节码起始位置
		*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddr; //VMEntry入口地址
		RtlCopyMemory((pbVMBlockCode + 20), code_VMEntryStub, sizeof(code_VMEntryStub) - 1);

		return 20 + sizeof(code_VMEntryStub);
	}

	return 0;
}

DWORD WINAPI Build_loop(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)  {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址


	if (operand1->OpType == Type_Immediat_Relative) {

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算
		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_LOOP);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_loope(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算
		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_LOOPE);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_loopne(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算
		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_LOOPNE);
		
		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jmp(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Register) {

		vmwf.BuildVMOpcode(VMD_PUSH_REG32);
		vmwf.InsertByteData(GprGetRegOffset(operand1->Registers.gpr));
		vmwf.BuildVMOpcode(VM_JMP_OUT);

		goto write_end;
	}

	if (operand1->OpType == Type_Memory) {

		vmwf.BuildVMOpcode(VMD_PUSH_REG32);
		vmwf.DFillMemParam(operand1);
		vmwf.BuildVMOpcode(VM_JMP_OUT);

		goto write_end;
	}

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JMP_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算
		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JMP);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jo(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JO_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JO);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jno(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JNO_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JNO);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jb(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JB_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JB);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jnb(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JAE_OUT);

			goto write_end;
		}


		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JAE);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_je(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JE_OUT);

			goto write_end;
		}


		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JE);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jne(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JNE_OUT);

			goto write_end;
		}


		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JNE);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jna(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JBE_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JBE);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_ja(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JA_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JA);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_js(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JS_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JS);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jns(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JNS_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JNS);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jp(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JP_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JP);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jnp(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JNP_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JNP);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jl(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JL_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JL);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jnl(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JGE_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JGE);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jng(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JLE_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JLE);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jg(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JG_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JG);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jecxz(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);                         m					1
			vmwf.BuildVMOpcode(VM_JECXZ_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JECXZ);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_jcxz(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)  {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD dwTargetJumpAddress = (DWORD)pConDisasm->Instruction.AddrValue; //目标跳转地址

	if (operand1->OpType == Type_Immediat_Relative) {

		if ((dwTargetJumpAddress < dwFuncHeadVA) || (dwTargetJumpAddress > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外

			vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
			vmwf.InsertDwordData(dwTargetJumpAddress);
			vmwf.BuildVMOpcode(VM_JCXZ_OUT);

			goto write_end;
		}

		DWORD dwJumpOffset = vmwf.JumpOffsetCount(pConDisasm, dwTargetJumpAddress, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(VM_JCXZ);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_retn(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

	if (operand1->OpType == Type_Immediat_Absolute) {
		
		vmwf.vdRetn((WORD)immediat);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}