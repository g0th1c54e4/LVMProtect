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

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
		if (onlyReturnLenght == TRUE) { return 17 + sizeof(code_VMEntryStub); }

		*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_REG32);
		*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr); //跳转地址

		*(DWORD*)(pbVMBlockCode + 5) = FillVMOpcode(0x04, 9, VMD_PUSH_IMM32);
		*(DWORD*)(pbVMBlockCode + 9) = (DWORD)(dwVMBlockCodeVirtualAddress + 17); //返回地址

		*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(0x08, 17, VM_CALL);

		*(DWORD*)(code_VMEntryStub + 0x1) = (dwVMBlockCodeVirtualAddress + 17 + sizeof(code_VMEntryStub));//下一个字节码起始位置
		*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddr; //VMEntry入口地址
		RtlCopyMemory((pbVMBlockCode + 17), code_VMEntryStub, sizeof(code_VMEntryStub) - 1);

		return 17 + sizeof(code_VMEntryStub);
	}

	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
		if (onlyReturnLenght == TRUE) { return 33 + sizeof(code_VMEntryStub); }

		*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_MEM32);
		FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 4);

		*(DWORD*)(pbVMBlockCode + 21) = FillVMOpcode(0x04, 25, VMD_PUSH_IMM32);
		*(DWORD*)(pbVMBlockCode + 25) = (DWORD)(dwVMBlockCodeVirtualAddress + 33);

		*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(0x08, 33, VM_CALL);

		*(DWORD*)(code_VMEntryStub + 0x1) = (dwVMBlockCodeVirtualAddress + 33 + sizeof(code_VMEntryStub)); //字节码起始位置
		*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddr; //VMEntry入口地址
		RtlCopyMemory((pbVMBlockCode + 33), code_VMEntryStub, sizeof(code_VMEntryStub) - 1);

		return 33 + sizeof(code_VMEntryStub);
	}

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
		if (onlyReturnLenght == TRUE) { return 20 + sizeof(code_VMEntryStub); }

		*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;

		*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VMD_PUSH_IMM32);
		*(DWORD*)(pbVMBlockCode + 12) = (DWORD)(dwVMBlockCodeVirtualAddress + 20);

		*(DWORD*)(pbVMBlockCode + 16) = FillVMOpcode(0x08, 20, VM_CALL);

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

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }
		//
		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_LOOP);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_LOOP);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_loope(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }
		//
		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_LOOPE);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_LOOPE);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_loopne(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }
		//
		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_LOOPNE);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_LOOPNE);
		
		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jmp(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 9; }
		//
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_REG32);
		//*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
		//
		//*(DWORD*)(pbVMBlockCode + 5) = FillVMOpcode(0x04, 9, VM_JMP_OUT);
		////退出虚拟机再跳转
		//return 9;

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_REG32);
		vmwf.InsertByteData(GprGetRegOffset(pConDisasm->Operand1.Registers.gpr));
		vmwf.BuildVMOpcode(0x04, VM_JMP_OUT);

		return vmwf.WriteEnd();
	}

	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 25; }
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_MEM32);
		//FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 4);
		//
		//*(DWORD*)(pbVMBlockCode + 21) = FillVMOpcode(0x04, 25, VM_JMP_OUT);
		////退出虚拟机再跳转
		//return 25;

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_REG32);
		vmwf.DFillMemParam(&pConDisasm->Operand1);
		vmwf.BuildVMOpcode(0x04, VM_JMP_OUT);

		return vmwf.WriteEnd();
	}

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JMP_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JMP_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JMP);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JMP);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jo(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JO_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JO_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JO);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JO);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jno(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JNO_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JNO_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JNO);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JNO);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jb(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JB_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JB_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JB);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JB);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jnb(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JAE_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JAE_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JAE);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JAE);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_je(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JE_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JE_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JE);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JE);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jne(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JNE_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JNE_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JNE);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JNE);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jna(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JBE_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JBE_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JBE);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JBE);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_ja(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JA_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JA_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JA);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JA);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_js(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JS_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JS_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JS);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JS);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jns(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JNS_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JNS_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JNS);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JNS);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jp(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JP_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JP_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JP);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JP);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jnp(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JNP_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JNP_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JNP);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JNP);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jl(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JL_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JL_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JL);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JL);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jnl(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JGE_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JGE_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JGE);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JGE);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jng(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)   {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JLE_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JLE_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JLE);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JLE);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jg(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)    {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JG_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JG_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JG);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JG);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jecxz(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JECXZ_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JECXZ_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JECXZ);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JECXZ);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_jcxz(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght)  {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
		if (onlyReturnLenght == TRUE) { return 12; }

		if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
			//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.AddrValue;
			//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JCXZ_OUT);
			//return 12;

			vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
			vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.AddrValue);
			vmwf.BuildVMOpcode(0x04, VM_JCXZ_OUT);

			return vmwf.WriteEnd();
		}

		//DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = dwJumpOffset;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_JCXZ);
		//return 12;

		DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData(dwJumpOffset);
		vmwf.BuildVMOpcode(0x04, VM_JCXZ);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_retn(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	if (pConDisasm->Operand1.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 6; }
		//
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_RETN);
		//*(WORD*)(pbVMBlockCode + 4) = (WORD)pConDisasm->Instruction.Immediat;
		//return 6;

		vmwf.vdRetn((WORD)pConDisasm->Instruction.Immediat);

		return vmwf.WriteEnd();
	}
	return 0;
}