#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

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
			//push imm:无论imm是几位数，push到栈中的永远都是一个32位值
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

