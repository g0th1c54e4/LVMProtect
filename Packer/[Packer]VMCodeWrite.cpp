#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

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

DWORD WINAPI GetOperandNum(DISASM* pConDisasm) {
	DWORD dwNum = 0;
	if (strcmp(pConDisasm->Operand1.OpMnemonic, "") != 0) {
		dwNum += 1;
	}
	if (strcmp(pConDisasm->Operand2.OpMnemonic, "") != 0) {
		dwNum += 1;
	}
	return dwNum;
}

//无操作数
DWORD WINAPI Opcode0OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	/*
	if (strcmp(pConDisasm->Instruction.Mnemonic, "pushad") == 0) {
		BYTE bVMOpcode = VM_PUSHAD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "pushfd") == 0) {
		BYTE bVMOpcode = VM_PUSHFD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "popad") == 0) {
		BYTE bVMOpcode = VM_POPAD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "popfd") == 0) {
		BYTE bVMOpcode = VM_POPFD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}
	*/
	if (strcmp(pConDisasm->Instruction.Mnemonic, "nop") == 0) {
		BYTE bVMOpcode = VM_NOP;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "clc") == 0) {
		BYTE bVMOpcode = VM_CLC;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "stc") == 0) {
		BYTE bVMOpcode = VM_STC;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cmc") == 0) {
		BYTE bVMOpcode = VM_CMC;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cld") == 0) {
		BYTE bVMOpcode = VM_CLD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "std") == 0) {
		BYTE bVMOpcode = VM_STD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cli") == 0) {
		BYTE bVMOpcode = VM_CLI;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "sti") == 0) {
		BYTE bVMOpcode = VM_STI;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	return 0;
}

//单操作数
DWORD WINAPI Opcode1OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	//BeaEngine BUG:push的操作数保存到了Operand2而不是Operand1
	if (strcmp(pConDisasm->Instruction.Mnemonic, "push") == 0) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 3; }

			*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
			*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			if (pConDisasm->Operand2.OpSize == OP32) {
				*(pbVMBlockCode + 2) = VM_PUSH32;
			}
			if (pConDisasm->Operand2.OpSize == OP16) {
				*(pbVMBlockCode + 2) = VM_PUSH16;
			}

			return 3;
		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
			if (onlyReturnLenght == TRUE) { return 19; }

			*(pbVMBlockCode) = FillPushMemOpCode(&pConDisasm->Operand2);
			FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 1);
			
			if (pConDisasm->Operand2.OpSize == OP32) {
				*(pbVMBlockCode + 18) = VM_PUSH32;
			}
			if (pConDisasm->Operand2.OpSize == OP16) {
				*(pbVMBlockCode + 18) = VM_PUSH16;
			}
			return 19;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 6; }

			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

			*(pbVMBlockCode + 5) = VM_PUSH32;
			
			return 6;
		}
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "pop") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 6; }

			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
			
			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode + 5) = VM_POP_REG32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode + 5) = VM_POP_REG16;
			}
			return 6;
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (onlyReturnLenght == TRUE) { return 26; }

			*(pbVMBlockCode) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)GprGetRegOffsetMem(pConDisasm->Operand1.Memory.BaseRegister);
			*(pbVMBlockCode + 5) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 6) = (DWORD)GprGetRegOffsetMem(pConDisasm->Operand1.Memory.IndexRegister);
			*(pbVMBlockCode + 10) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 11) = (DWORD)pConDisasm->Operand1.Memory.Scale;
			*(pbVMBlockCode + 15) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 16) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
			*(pbVMBlockCode + 20) = VMD_PUSH_IMM32;
			*(DWORD*)(pbVMBlockCode + 21) = (DWORD)pConDisasm->Operand1.SegmentReg;

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode + 25) = VM_POP_MEM32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode + 25) = VM_POP_MEM16;
			}
			return 26;
		}
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "inc") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 10; }

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode) = VMD_PUSH_IMM16;
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(pbVMBlockCode) = VMD_PUSH_IMM8;
			}
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)1;

			*(pbVMBlockCode + 5) = FillPushRegOpCode(&pConDisasm->Operand1);
			*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode + 7) = VM_ADD32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode + 7) = VM_ADD16;
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(pbVMBlockCode + 7) = VM_ADD8;
			}

			*(pbVMBlockCode + 8) = FillPopRegOpCode(&pConDisasm->Operand1);
			*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
			
			return 10;
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (onlyReturnLenght == TRUE) { return 42; }

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode) = VMD_PUSH_IMM16;
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(pbVMBlockCode) = VMD_PUSH_IMM8;
			}
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)1;

			*(pbVMBlockCode + 5) = FillPushMemOpCode(&pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode + 23) = VM_ADD32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode + 23) = VM_ADD16;
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(pbVMBlockCode + 23) = VM_ADD8;
			}

			*(pbVMBlockCode + 24) = FillPopMemOpCode(&pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 25);

			return 42;
		}
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "dec") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 10; }

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode) = VMD_PUSH_IMM16;
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(pbVMBlockCode) = VMD_PUSH_IMM8;
			}
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)1;

			*(pbVMBlockCode + 5) = FillPushRegOpCode(&pConDisasm->Operand1);
			*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode + 7) = VM_SUB32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode + 7) = VM_SUB16;
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(pbVMBlockCode + 7) = VM_SUB8;
			}

			*(pbVMBlockCode + 8) = FillPopRegOpCode(&pConDisasm->Operand1);
			*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
			
			return 10;
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (onlyReturnLenght == TRUE) { return 42; }

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode) = VMD_PUSH_IMM32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode) = VMD_PUSH_IMM16;
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(pbVMBlockCode) = VMD_PUSH_IMM8;
			}
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)1;

			*(pbVMBlockCode + 5) = FillPushMemOpCode(&pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode + 23) = VM_SUB32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode + 23) = VM_SUB16;
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(pbVMBlockCode + 23) = VM_SUB8;
			}

			*(pbVMBlockCode + 24) = FillPopMemOpCode(&pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 25);

			return 42;
		}
	}
	//
	if (strcmp(pConDisasm->Instruction.Mnemonic, "not") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 7; }
			*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand1);
			*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			*(pbVMBlockCode + 2) = FillPushRegOpCode(&pConDisasm->Operand1);
			*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode + 4) = VM_NOR32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode + 4) = VM_NOR16;
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(pbVMBlockCode + 4) = VM_NOR8;
			}

			*(pbVMBlockCode + 5) = FillPopRegOpCode(&pConDisasm->Operand1);
			*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 7;
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (onlyReturnLenght == TRUE) { return 55; }

			*(pbVMBlockCode) = FillPushMemOpCode(&pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 1);

			*(pbVMBlockCode + 18) = FillPushMemOpCode(&pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 19);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(pbVMBlockCode + 36) = VM_NOR32;
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(pbVMBlockCode + 36) = VM_NOR16;
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(pbVMBlockCode + 36) = VM_NOR8;
			}

			*(pbVMBlockCode + 37) = FillPopMemOpCode(&pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 38);
			return 55;
		}
	}

	return 0;
}

//双操作数
DWORD WINAPI Opcode2OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	if (strcmp(pConDisasm->Instruction.Mnemonic, "mov") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 4; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 4;
			}
			if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
				if (onlyReturnLenght == TRUE) { return 20; }

				*(pbVMBlockCode) = FillPushMemOpCode(&pConDisasm->Operand2);
				FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 1);
				
				*(pbVMBlockCode + 18) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 19) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 20;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 7; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

				*(pbVMBlockCode + 5) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
				return 7;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 20; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 3);

				return 20;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 23; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

				*(pbVMBlockCode + 5) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

				return 23;
			}
		}
	}
	// ----------------------
	if (strcmp(pConDisasm->Instruction.Mnemonic, "add") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 7; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 4) = VM_ADD32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 4) = VM_ADD16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 4) = VM_ADD8;
				}

				*(pbVMBlockCode + 5) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 7;
			}
			if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
				if (onlyReturnLenght == TRUE) { return 23; }

				*(pbVMBlockCode) = FillPushMemOpCode(&pConDisasm->Operand2);
				FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 1);

				*(pbVMBlockCode + 18) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 19) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_ADD32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_ADD16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_ADD8;
				}

				*(pbVMBlockCode + 21) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 22) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 23;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 10; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);//以被操作数为主
				//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 7) = VM_ADD32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 7) = VM_ADD16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 7) = VM_ADD8;
				}

				*(pbVMBlockCode + 8) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 10;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 39; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 3);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_ADD32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_ADD16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_ADD8;
				}

				*(pbVMBlockCode + 21) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 22);

				return 39;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 42; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 23) = VM_ADD32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 23) = VM_ADD16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 23) = VM_ADD8;
				}

				*(pbVMBlockCode + 24) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 25);

				return 42;
			}
		}
	}
	// ----------------------
	if (strcmp(pConDisasm->Instruction.Mnemonic, "sub") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 7; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 4) = VM_SUB32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 4) = VM_SUB16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 4) = VM_SUB8;
				}

				*(pbVMBlockCode + 5) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 7;
			}
			if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
				if (onlyReturnLenght == TRUE) { return 23; }

				*(pbVMBlockCode) = FillPushMemOpCode(&pConDisasm->Operand2);
				FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 1);

				*(pbVMBlockCode + 18) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 19) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_SUB32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_SUB16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_SUB8;
				}

				*(pbVMBlockCode + 21) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 22) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 23;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 10; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 7) = VM_SUB32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 7) = VM_SUB16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 7) = VM_SUB8;
				}

				*(pbVMBlockCode + 8) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 10;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 39; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 3);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_SUB32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_SUB16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_SUB8;
				}

				*(pbVMBlockCode + 21) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 22);

				return 39;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 42; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 23) = VM_SUB32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 23) = VM_SUB16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 23) = VM_SUB8;
				}

				*(pbVMBlockCode + 24) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 25);
				return 42;
			}
		}
	}
	// ----------------------

	if (strcmp(pConDisasm->Instruction.Mnemonic, "and") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 7; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 4) = VM_AND32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 4) = VM_AND16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 4) = VM_AND8;
				}

				*(pbVMBlockCode + 5) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 7;
			}
			if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
				if (onlyReturnLenght == TRUE) { return 23; }

				*(pbVMBlockCode) = FillPushMemOpCode(&pConDisasm->Operand2);
				FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 1);

				*(pbVMBlockCode + 18) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 19) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_AND32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_AND16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_AND8;
				}

				*(pbVMBlockCode + 21) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 22) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 23;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 10; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);//以被操作数为主
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 7) = VM_AND32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 7) = VM_AND16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 7) = VM_AND8;
				}

				*(pbVMBlockCode + 8) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 10;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 39; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 3);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_AND32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_AND16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_AND8;
				}

				*(pbVMBlockCode + 21) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 22);

				return 39;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 42; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 23) = VM_AND32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 23) = VM_AND16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 23) = VM_AND8;
				}

				*(pbVMBlockCode + 24) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 25);

				return 42;
			}
		}
	}
	//
	if (strcmp(pConDisasm->Instruction.Mnemonic, "or") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 7; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 4) = VM_OR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 4) = VM_OR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 4) = VM_OR8;
				}

				*(pbVMBlockCode + 5) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 7;
			}
			if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
				if (onlyReturnLenght == TRUE) { return 23; }

				*(pbVMBlockCode) = FillPushMemOpCode(&pConDisasm->Operand2);
				FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 1);

				*(pbVMBlockCode + 18) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 19) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_OR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_OR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_OR8;
				}

				*(pbVMBlockCode + 21) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 22) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 23;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 10; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);//以被操作数为主
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 7) = VM_OR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 7) = VM_OR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 7) = VM_OR8;
				}

				*(pbVMBlockCode + 8) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 10;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 39; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 3);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_OR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_OR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_OR8;
				}

				*(pbVMBlockCode + 21) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 22);

				return 39;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 42; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 23) = VM_OR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 23) = VM_OR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 23) = VM_OR8;
				}

				*(pbVMBlockCode + 24) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 25);

				return 42;
			}
		}
	}
	//
	if (strcmp(pConDisasm->Instruction.Mnemonic, "xor") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 7; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 4) = VM_XOR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 4) = VM_XOR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 4) = VM_XOR8;
				}

				*(pbVMBlockCode + 5) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 7;
			}
			if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
				if (onlyReturnLenght == TRUE) { return 23; }

				*(pbVMBlockCode) = FillPushMemOpCode(&pConDisasm->Operand2);
				FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 1);

				*(pbVMBlockCode + 18) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 19) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_XOR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_XOR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_XOR8;
				}

				*(pbVMBlockCode + 21) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 22) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 23;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 10; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);//以被操作数为主
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 7) = VM_XOR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 7) = VM_XOR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 7) = VM_XOR8;
				}

				*(pbVMBlockCode + 8) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 10;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 39; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 3);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_XOR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_XOR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_XOR8;
				}

				*(pbVMBlockCode + 21) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 22);

				return 39;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 42; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 23) = VM_XOR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 23) = VM_XOR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 23) = VM_XOR8;
				}

				*(pbVMBlockCode + 24) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 25);

				return 42;
			}
		}
	}
	//

	/*
	if (strcmp(pConDisasm->Instruction.Mnemonic, "shr") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 7; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 4) = VM_SHR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 4) = VM_SHR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 4) = VM_SHR8;
				}

				*(pbVMBlockCode + 5) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 7;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 10; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);//以被操作数为主
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

				*(pbVMBlockCode + 5) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 7) = VM_SHR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 7) = VM_SHR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 7) = VM_SHR8;
				}

				*(pbVMBlockCode + 8) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 10;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 39; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 3);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_SHR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_SHR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_SHR8;
				}

				*(pbVMBlockCode + 21) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 22);

				return 39;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 42; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

				*(pbVMBlockCode + 5) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 23) = VM_SHR32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 23) = VM_SHR16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 23) = VM_SHR8;
				}

				*(pbVMBlockCode + 24) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 25);

				return 42;
			}
		}
	}
	//
	if (strcmp(pConDisasm->Instruction.Mnemonic, "shl") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 7; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 4) = VM_SHL32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 4) = VM_SHL16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 4) = VM_SHL8;
				}

				*(pbVMBlockCode + 5) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 7;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 10; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);//以被操作数为主
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

				*(pbVMBlockCode + 5) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 7) = VM_SHL32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 7) = VM_SHL16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 7) = VM_SHL8;
				}

				*(pbVMBlockCode + 8) = FillPopRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 10;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 39; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 3);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_SHL32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_SHL16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_SHL8;
				}

				*(pbVMBlockCode + 21) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 22);

				return 39;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 42; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

				*(pbVMBlockCode + 5) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 23) = VM_SHL32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 23) = VM_SHL16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 23) = VM_SHL8;
				}

				*(pbVMBlockCode + 24) = FillPopMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 25);

				return 42;
			}
		}
	}
	*/
	//

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cmp") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 5; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 4) = VM_CMP32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 4) = VM_CMP16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 4) = VM_CMP8;
				}
				return 5;
			}
			if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
				if (onlyReturnLenght == TRUE) { return 21; }

				*(pbVMBlockCode) = FillPushMemOpCode(&pConDisasm->Operand2);
				FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 1);

				*(pbVMBlockCode + 18) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 19) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_CMP32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_CMP16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_CMP8;
				}
				
				return 21;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 8; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);//以被操作数为主
				//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 7) = VM_CMP32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 7) = VM_CMP16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 7) = VM_CMP8;
				}


				return 8;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 21; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 3);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_CMP32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_CMP16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_CMP8;
				}


				return 21;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 24; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 23) = VM_CMP32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 23) = VM_CMP16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 23) = VM_CMP8;
				}

				return 24;
			}
		}
	}
	//
	if (strcmp(pConDisasm->Instruction.Mnemonic, "test") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 5; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 4) = VM_TEST32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 4) = VM_TEST16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 4) = VM_TEST8;
				}
				return 5;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 8; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);//以被操作数为主
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushRegOpCode(&pConDisasm->Operand1);
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 7) = VM_TEST32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 7) = VM_TEST16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 7) = VM_TEST8;
				}


				return 8;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				if (onlyReturnLenght == TRUE) { return 21; }

				*(pbVMBlockCode) = FillPushRegOpCode(&pConDisasm->Operand2);
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 3);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 20) = VM_TEST32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 20) = VM_TEST16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 20) = VM_TEST8;
				}


				return 21;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				if (onlyReturnLenght == TRUE) { return 24; }

				*(pbVMBlockCode) = FillPushImmOpcode(&pConDisasm->Operand1);
				*(DWORD*)(pbVMBlockCode + 1) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

				*(pbVMBlockCode + 5) = FillPushMemOpCode(&pConDisasm->Operand1);
				FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 6);

				if (pConDisasm->Operand1.OpSize == OP32) {
					*(pbVMBlockCode + 23) = VM_TEST32;
				}
				if (pConDisasm->Operand1.OpSize == OP16) {
					*(pbVMBlockCode + 23) = VM_TEST16;
				}
				if (pConDisasm->Operand1.OpSize == OP8) {
					*(pbVMBlockCode + 23) = VM_TEST8;
				}

				return 24;
			}
		}
	}
	return 0;
}

DWORD WINAPI FillMemParam(OPTYPE* pOpType, BYTE* pbVMBlockCode) { //长度:17 Bytes
	DWORD bBaseRegOffset = (DWORD)GprGetRegOffsetMem(pOpType->Memory.BaseRegister);
	DWORD bIndexRegOffset = (DWORD)GprGetRegOffsetMem(pOpType->Memory.IndexRegister);
	DWORD dwScale = (DWORD)pOpType->Memory.Scale;
	DWORD dwDisplacement = (DWORD)pOpType->Memory.Displacement;
	BYTE bSegReg = (BYTE)pOpType->SegmentReg;
	if (dwScale == 0) {
		dwScale = 1;
	}
	*(DWORD*)(pbVMBlockCode) = bBaseRegOffset;
	*(DWORD*)(pbVMBlockCode + 4) = bIndexRegOffset;
	*(DWORD*)(pbVMBlockCode + 8) = dwScale;
	*(DWORD*)(pbVMBlockCode + 12) = dwDisplacement;
	*(pbVMBlockCode + 16) = bSegReg;

	return 17;
}

BYTE WINAPI GprGetRegOffset(Int64 gprValue) {
	BYTE RegOffset = 0xFF;
	switch (gprValue) {
	case REG0:
		RegOffset = VM_CONTEXT_EAX_OFFSET;
		break;
	case REG1:
		RegOffset = VM_CONTEXT_ECX_OFFSET;
		break;
	case REG2:
		RegOffset = VM_CONTEXT_EDX_OFFSET;
		break;
	case REG3:
		RegOffset = VM_CONTEXT_EBX_OFFSET;
		break;
	case REG4:
		RegOffset = VM_CONTEXT_ESP;
		break;
	case REG5:
		RegOffset = VM_CONTEXT_EBP_OFFSET;
		break;
	case REG6:
		RegOffset = VM_CONTEXT_ESI_OFFSET;
		break;
	case REG7:
		RegOffset = VM_CONTEXT_EDI_OFFSET;
		break;
	}
	return RegOffset;
}

DWORD WINAPI GprGetRegOffsetMem(Int64 gprValue) {
	DWORD RegOffset = 0xFFFFFFFF;
	switch (gprValue) {
	case REG0:
		RegOffset = VM_CONTEXT_EAX_OFFSET;
		break;
	case REG1:
		RegOffset = VM_CONTEXT_ECX_OFFSET;
		break;
	case REG2:
		RegOffset = VM_CONTEXT_EDX_OFFSET;
		break;
	case REG3:
		RegOffset = VM_CONTEXT_EBX_OFFSET;
		break;
	case REG4:
		RegOffset = VM_CONTEXT_ESP;
		break;
	case REG5:
		RegOffset = VM_CONTEXT_EBP_OFFSET;
		break;
	case REG6:
		RegOffset = VM_CONTEXT_ESI_OFFSET;
		break;
	case REG7:
		RegOffset = VM_CONTEXT_EDI_OFFSET;
		break;
	}
	return RegOffset;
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
		if (pConDisasm->Operand1.OpType == RELATIVE_ + CONSTANT_TYPE){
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
DWORD WINAPI SpecialOpcode2OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, DWORD64 lpVMBlockAreaBuffer, DWORD dwVMEntryAddr, DWORD dwFuncHeadVA, DWORD dwFuncTailVA, BOOL onlyReturnLenght) {
	return 0;
}

DWORD WINAPI JumpOffsetCount(CONST DISASM* conCurrentDisasm, DWORD dwTargetVirtualAddr, DWORD dwCurrentCodeLen) {
	DISASM conDisasm = { 0 };
	RtlCopyMemory(&conDisasm, conCurrentDisasm, sizeof(DISASM));
	signed long dwOffset = 0;//返回值
	
	DWORD64 qwCurrenDisasmEIP = conDisasm.EIP + dwCurrentCodeLen;
	DWORD dwCurrenDisasmtVirtualAddr = conDisasm.VirtualAddr + dwCurrentCodeLen;
	signed long dwSubValue = dwTargetVirtualAddr - dwCurrenDisasmtVirtualAddr;
	DWORD64 qwTargetDisasmEIP = qwCurrenDisasmEIP + dwSubValue;

	INT len = 0, Error = 0;
	conDisasm.EIP = min(qwCurrenDisasmEIP, qwTargetDisasmEIP);
	conDisasm.VirtualAddr = min(dwCurrenDisasmtVirtualAddr, dwTargetVirtualAddr);
	while ((!Error)) {
		len = Disasm(&conDisasm);
		if (len != UNKNOWN_OPCODE) {
			if (conDisasm.VirtualAddr == max(dwCurrenDisasmtVirtualAddr, dwTargetVirtualAddr)) {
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
			DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, NULL, NULL, len, NULL, NULL, NULL, NULL, TRUE);//特殊指令所构建的代码占用的字节数
			
			if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
				//不可模拟指令
				dwOffset += VMUnknownOpcodeProcessor(&conDisasm, NULL, NULL, NULL, len, TRUE);
			}
			else {
				dwOffset += dwVMOpcodeLen + dwVMSpecialOpcodeLen;
			}

			conDisasm.EIP = conDisasm.EIP + len;
			conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
		}
		else {
			Error = 1;
		}
	}
	if (dwTargetVirtualAddr > dwCurrenDisasmtVirtualAddr) {
		return dwOffset;
	}
	else {
		return -dwOffset;
	}
}

DWORD WINAPI VMUnknownOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, DWORD dwVMEntryAddr, DWORD dwVMBlockCodeVirtualAddress, DWORD dwOriginCodelen, BOOL onlyReturnLenght){
	BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
	if (onlyReturnLenght == TRUE) { return (6 + dwOriginCodelen + sizeof(code_VMEntryStub) + 1); }

	*(pbVMBlockCode) = VMD_PUSH_IMM32;
	*(DWORD*)(pbVMBlockCode + 1) = (DWORD)(dwVMBlockCodeVirtualAddress + 6); //要跳转的地址

	*(pbVMBlockCode + 5) = VM_UNKNOWN_OPCODE;

	*(DWORD*)(code_VMEntryStub + 0x1) = (dwVMBlockCodeVirtualAddress + 6 + dwOriginCodelen + sizeof(code_VMEntryStub) + 1); //指示字节码的位置
	*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddr; //VMEntry入口地址
	RtlCopyMemory((pbVMBlockCode + 6 + dwOriginCodelen), code_VMEntryStub, sizeof(code_VMEntryStub) - 1);
	memcpy((LPVOID)(pbVMBlockCode + 6), (LPVOID)pConDisasm->EIP, dwOriginCodelen);

	return (6 + dwOriginCodelen + sizeof(code_VMEntryStub) + 1);
}

BYTE WINAPI FillPushRegOpCode(OPTYPE* pOpType) {
	BYTE bOpcode = 0xFF;
	if (pOpType->OpSize == OP32) {
		bOpcode = VMD_PUSH_REG32;
	}
	if (pOpType->OpSize == OP16) {
		bOpcode = VMD_PUSH_REG16;
	}
	if (pOpType->OpSize == OP8) {
		BYTE bHL8bit = JudgeHL8Bit(pOpType);
		if (bHL8bit != 0xFF && bHL8bit == 0) { //Low 8Bit
			bOpcode = VMD_PUSH_REG8L;
		}
		if (bHL8bit != 0xFF && bHL8bit == 1) { //High 8Bit
			bOpcode = VMD_PUSH_REG8H;
		}
	}
	return bOpcode;
}

BYTE WINAPI FillPopRegOpCode(OPTYPE* pOpType) {
	BYTE bOpcode = 0xFF;
	if (pOpType->OpSize == OP32) {
		bOpcode = VMD_POP_REG32;
	}
	if (pOpType->OpSize == OP16) {
		bOpcode = VMD_POP_REG16;
	}
	if (pOpType->OpSize == OP8) {
		BYTE bHL8bit = JudgeHL8Bit(pOpType);
		if (bHL8bit != 0xFF && bHL8bit == 0) { //Low 8Bit
			bOpcode = VMD_POP_REG8L;
		}
		if (bHL8bit != 0xFF && bHL8bit == 1) { //High 8Bit
			bOpcode = VMD_POP_REG8H;
		}
	}
	return bOpcode;
}

BYTE WINAPI FillPushMemOpCode(OPTYPE* pOpType) {
	BYTE bOpcode = 0xFF;
	if (pOpType->OpSize == OP32) {
		bOpcode = VMD_PUSH_MEM32;
	}
	if (pOpType->OpSize == OP16) {
		bOpcode = VMD_PUSH_MEM16;
	}
	if (pOpType->OpSize == OP8) {
		bOpcode = VMD_PUSH_MEM8;
	}
	return bOpcode;
}

BYTE WINAPI FillPopMemOpCode(OPTYPE* pOpType) {
	BYTE bOpcode = 0xFF;
	if (pOpType->OpSize == OP32) {
		bOpcode = VMD_POP_MEM32;
	}
	if (pOpType->OpSize == OP16) {
		bOpcode = VMD_POP_MEM16;
	}
	if (pOpType->OpSize == OP8) {
		bOpcode = VMD_POP_MEM8;
	}
	return bOpcode;
}

BYTE WINAPI JudgeHL8Bit(OPTYPE* pOpType) {
	if (strstr("al|bl|cl|dl", pOpType->OpMnemonic) != 0) {
		return 0;
	}
	if (strstr("ah|bh|ch|dh", pOpType->OpMnemonic) != 0) {
		return 1;
	}
	return 0xFF;
}

BYTE WINAPI FillPushImmOpcode(OPTYPE* pOpType) {
	BYTE dwOpcode = 0xFF;
	if (pOpType->OpSize == OP32) {
		dwOpcode = VMD_PUSH_IMM32;
	}
	if (pOpType->OpSize == OP16) {
		dwOpcode = VMD_PUSH_IMM16;
	}
	if (pOpType->OpSize == OP8) {
		dwOpcode = VMD_PUSH_IMM8;
	}

	return dwOpcode;
}

DWORD WINAPI TransformImmSingleValue(DWORD64 qwImmValue, OPTYPE* pImmOpType, OPTYPE* pDestOpType) {
	DWORD dwValue = 0;
	if (pImmOpType->OpSize == OP32) {
		dwValue = (DWORD)(qwImmValue);
		signed long dwSignedByte = (signed long)dwValue;
		dwValue = (DWORD)dwSignedByte;
	}
	if (pImmOpType->OpSize == OP16) {
		dwValue = (DWORD)(qwImmValue);
		signed short int dwSignedByte = (signed short int)dwValue;
		dwValue = (DWORD)dwSignedByte;
	}
	if (pImmOpType->OpSize == OP8) {
		dwValue = (DWORD)(qwImmValue);
		signed char dwSignedByte = (signed char)dwValue;
		dwValue = (DWORD)dwSignedByte;
	}
	
	if (pDestOpType->OpSize == OP32) {
		dwValue = (DWORD)(DWORD)(dwValue);
	}
	if (pDestOpType->OpSize == OP16) {
		dwValue = (DWORD)(WORD)(dwValue);
	}
	if (pDestOpType->OpSize == OP8) {
		dwValue = (DWORD)(BYTE)(dwValue);
	}
	return dwValue;
}