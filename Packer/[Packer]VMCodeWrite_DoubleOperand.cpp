#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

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