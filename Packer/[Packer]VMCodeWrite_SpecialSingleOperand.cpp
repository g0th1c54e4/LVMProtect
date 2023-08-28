#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

DWORD WINAPI SpecialOpcode1OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	//if (strcmp(pConDisasm->Instruction.Mnemonic, "call") == 0) {
	if (pConDisasm->Instruction.BranchType == CallType) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			BYTE bVMOpcode = VM_CALL;
			BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
			if (onlyReturnLenght == TRUE) { return 8 + sizeof(code_VMEntryStub); }

			*(pbVMBlockCode) = VMD_PUSH_REG32;
			*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			*(pbVMBlockCode + 2) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 3) = (DWORD)(dwVMBlockCodeVirtualAddress + 8);

			*(pbVMBlockCode + 7) = bVMOpcode;

			*(DWORD*)(code_VMEntryStub + 0x1) = (dwVMBlockCodeVirtualAddress + 8 + sizeof(code_VMEntryStub));//字节码起始位置
			*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddr; //VMEntry入口地址
			RtlCopyMemory((pbVMBlockCode + 8), code_VMEntryStub, sizeof(code_VMEntryStub) - 1);

			return 8 + sizeof(code_VMEntryStub);
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			BYTE bVMOpcode = VM_CALL;
			BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
			if (onlyReturnLenght == TRUE) { return 24 + sizeof(code_VMEntryStub); }

			*(pbVMBlockCode) = VMD_PUSH_MEM32;
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 1);

			*(pbVMBlockCode + 18) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 19) = (DWORD)(dwVMBlockCodeVirtualAddress + 24);

			*(pbVMBlockCode + 23) = bVMOpcode;

			*(DWORD*)(code_VMEntryStub + 0x1) = (dwVMBlockCodeVirtualAddress + 24 + sizeof(code_VMEntryStub)); //字节码起始位置
			*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddr; //VMEntry入口地址
			RtlCopyMemory((pbVMBlockCode + 24), code_VMEntryStub, sizeof(code_VMEntryStub) - 1);

			return 24 + sizeof(code_VMEntryStub);

		}
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_CALL;
			BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
			if (onlyReturnLenght == TRUE) { return 11 + sizeof(code_VMEntryStub); }

			*(pbVMBlockCode + 0) = VMD_PUSH_IMM32;

			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;

			*(pbVMBlockCode + 5) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 6) = (DWORD)(dwVMBlockCodeVirtualAddress + 11);

			*(pbVMBlockCode + 10) = bVMOpcode;

			*(DWORD*)(code_VMEntryStub + 0x1) = (dwVMBlockCodeVirtualAddress + 11 + sizeof(code_VMEntryStub)); //字节码起始位置
			*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddr; //VMEntry入口地址
			RtlCopyMemory((pbVMBlockCode + 11), code_VMEntryStub, sizeof(code_VMEntryStub) - 1);

			return 11 + sizeof(code_VMEntryStub);
		}
	}
	if ((strcmp(pConDisasm->Instruction.Mnemonic, "loop") == 0) && (pConDisasm->Instruction.BranchType == JE)) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 6; }

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = VM_LOOP;
			return 6;
		}
	}
	if ((strcmp(pConDisasm->Instruction.Mnemonic, "loope") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "loopz") == 0) && (pConDisasm->Instruction.BranchType == JE)) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 6; }

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = VM_LOOPE;
			return 6;
		}
	}
	if ((strcmp(pConDisasm->Instruction.Mnemonic, "loopne") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "loopnz") == 0) && (pConDisasm->Instruction.BranchType == JNE)) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 6; }

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = VM_LOOPNE;
			return 6;
		}
	}
	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jmp") == 0) {
	if (pConDisasm->Instruction.BranchType == JmpType) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			BYTE bVMOpcode = VM_JMP;
			if (onlyReturnLenght == TRUE) { return 3; }

			*(pbVMBlockCode) = VMD_PUSH_REG32;
			*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			*(pbVMBlockCode + 2) = bVMOpcode;
			//退出虚拟机再跳转
			return 3;
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			BYTE bVMOpcode = VM_JMP;
			if (onlyReturnLenght == TRUE) { return 19; }
			*(pbVMBlockCode) = VMD_PUSH_MEM32;
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 1);

			*(pbVMBlockCode + 18) = bVMOpcode;
			//退出虚拟机再跳转
			return 19;
		}
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JMP;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JMP_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "je") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jz") == 0) {
	if (pConDisasm->Instruction.BranchType == JE) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JE;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JE_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jne") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnz") == 0) {
	if (pConDisasm->Instruction.BranchType == JNE) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JNE;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JNE_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jg") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnle") == 0) {
	if (pConDisasm->Instruction.BranchType == JG) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JG;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JG_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "ja") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnbe") == 0) {
	if (pConDisasm->Instruction.BranchType == JA) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JA;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JA_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jae") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnb") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnc") == 0) {
	if (pConDisasm->Instruction.BranchType == JNB) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JAE;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JAE_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jb") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jc") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnae") == 0) {
	if (pConDisasm->Instruction.BranchType == JB) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JB;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JB_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jle") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jng") == 0 ) {
	if (pConDisasm->Instruction.BranchType == JNG) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JLE;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JLE_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jge") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnl") == 0) {
	if (pConDisasm->Instruction.BranchType == JNL) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JGE;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JGE_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jl") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jnge") == 0) {
	if (pConDisasm->Instruction.BranchType == JL) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JL;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JL_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jnp") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jpo") == 0) {
	if (pConDisasm->Instruction.BranchType == JNP) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JNP;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JNP_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jp") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jpe") == 0) {
	if (pConDisasm->Instruction.BranchType == JP) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JP;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JP_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jbe") == 0 || strcmp(pConDisasm->Instruction.Mnemonic, "jna") == 0) {
	if (pConDisasm->Instruction.BranchType == JNA) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JBE;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JBE_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jo") == 0) {
	if (pConDisasm->Instruction.BranchType == JO) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JO;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JO_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jno") == 0) {
	if (pConDisasm->Instruction.BranchType == JNO) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JNO;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JNO_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "js") == 0) {
	if (pConDisasm->Instruction.BranchType == JS) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JS;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JS_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}

	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jns") == 0) {
	if (pConDisasm->Instruction.BranchType == JNS) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JNS;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JNS_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}
	//if (strcmp(pConDisasm->Instruction.Mnemonic, "jecxz") == 0) {
	if ((strcmp(pConDisasm->Instruction.Mnemonic, "jecxz") == 0) && (pConDisasm->Instruction.BranchType == JECXZ)) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JECXZ;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JECXZ_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}
	if ((strcmp(pConDisasm->Instruction.Mnemonic, "jcxz") == 0) && (pConDisasm->Instruction.BranchType == JECXZ)) {
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_JCXZ;
			if (onlyReturnLenght == TRUE) { return 6; }

			if (((DWORD)pConDisasm->Instruction.AddrValue < dwFuncHeadVA) || ((DWORD)pConDisasm->Instruction.AddrValue > dwFuncTailVA)) { //判断跳转地址是否在VMBlock外
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.AddrValue;
				*(pbVMBlockCode + 5) = VM_JCXZ_OUT;
				return 6;
			}

			DWORD dwJumpOffset = JumpOffsetCount(pConDisasm, (DWORD)pConDisasm->Instruction.AddrValue, dwOriginCodelen); //计算
			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = dwJumpOffset;

			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
	}
	//if (strcmp(pConDisasm->Instruction.Mnemonic, "retn") == 0) {
	if (pConDisasm->Instruction.BranchType == RetType) {
		if (pConDisasm->Operand1.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VMD_RETN;
			if (onlyReturnLenght == TRUE) { return 3; }

			*(pbVMBlockCode) = VMD_RETN;
			*(WORD*)(pbVMBlockCode + 1) = (WORD)pConDisasm->Instruction.Immediat;
			return 3;
		}
	}
	return 0;
}