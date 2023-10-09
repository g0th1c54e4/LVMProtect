#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"
#include "[Packer]VMCodeWriteFactory.h"

DWORD WINAPI Build_mov(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_sub(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_add(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_and(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_or(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_xor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_cmp(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_test(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);

//双操作数
DWORD WINAPI Opcode2OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	
	if (strcmp(pConDisasm->Instruction.Mnemonic, "mov") == 0) {
		return Build_mov(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}
	
	if (strcmp(pConDisasm->Instruction.Mnemonic, "add") == 0) {
		return Build_add(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}
	
	if (strcmp(pConDisasm->Instruction.Mnemonic, "sub") == 0) {
		return Build_sub(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "and") == 0) {
		return Build_and(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}
	
	if (strcmp(pConDisasm->Instruction.Mnemonic, "or") == 0) {
		return Build_or(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}
	
	if (strcmp(pConDisasm->Instruction.Mnemonic, "xor") == 0) {
		return Build_xor(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}
	
	if (strcmp(pConDisasm->Instruction.Mnemonic, "cmp") == 0) {
		return Build_cmp(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "test") == 0) {
		return Build_test(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	return 0;
}

DWORD WINAPI Build_mov(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			//if (onlyReturnLenght == TRUE) { return 10; }
			//
			//*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			//*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);
			//
			//*(DWORD*)(pbVMBlockCode + 5) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			//*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
			//
			//return 10;

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();
		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
			//if (onlyReturnLenght == TRUE) { return 26; }
			//
			//*(DWORD*)(pbVMBlockCode) = FillPushMemOpCode(0x00, 4, &pConDisasm->Operand2);
			//FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 4);
			//
			//*(DWORD*)(pbVMBlockCode + 21) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 25, &pConDisasm->Operand1);
			//*(pbVMBlockCode + 25) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
			//
			//return 26;

			vmwf.vdPushMem(&pConDisasm->Operand2);
			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			//if (onlyReturnLenght == TRUE) { return 13; }
			//
			//*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1); //这里必须是Operand1，因为类型是看被操作数而不是立即数的类型
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.Immediat;
			//
			//*(DWORD*)(pbVMBlockCode + 8) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			//*(pbVMBlockCode + 12) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
			//return 13;

			vmwf.vdPushImm(pConDisasm, pConDisasm->Operand1.OpSize);
			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();
		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			//if (onlyReturnLenght == TRUE) { return 26; }
			//
			//*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			//*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);
			//
			//*(DWORD*)(pbVMBlockCode + 5) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			//FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 9);
			//
			//return 26;

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			//if (onlyReturnLenght == TRUE) { return 29; }
			//
			//*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);//这里必须是Operand1，因为类型是看被操作数而不是立即数的类型
			//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.Immediat;
			//
			//*(DWORD*)(pbVMBlockCode + 8) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			//FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 12);
			//
			//return 29;

			vmwf.vdPushImm(pConDisasm, pConDisasm->Operand1.OpSize);
			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();
		}
	}
	return 0;
}


DWORD WINAPI Build_sub(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 19; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_SUB32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_SUB16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_SUB8);
			}

			*(DWORD*)(pbVMBlockCode + 14) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 18, &pConDisasm->Operand1);
			*(pbVMBlockCode + 18) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 19;
		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
			if (onlyReturnLenght == TRUE) { return 35; }

			*(DWORD*)(pbVMBlockCode) = FillPushMemOpCode(0x00, 4, &pConDisasm->Operand2);
			FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 4);

			*(DWORD*)(pbVMBlockCode + 21) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 25, &pConDisasm->Operand1);
			*(pbVMBlockCode + 25) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_SUB32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_SUB16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_SUB8);
			}

			*(DWORD*)(pbVMBlockCode + 30) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 34, &pConDisasm->Operand1);
			*(pbVMBlockCode + 34) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 35;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 22; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			*(pbVMBlockCode + 12) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_SUB32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_SUB16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_SUB8);
			}

			*(DWORD*)(pbVMBlockCode + 17) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 21, &pConDisasm->Operand1);
			*(pbVMBlockCode + 21) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 22;
		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 51; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 9);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_SUB32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_SUB16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_SUB8);
			}

			*(DWORD*)(pbVMBlockCode + 30) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 34, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 34);

			return 51;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 54; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 12);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_SUB32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_SUB16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_SUB8);
			}

			*(DWORD*)(pbVMBlockCode + 33) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 37, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 37);
			return 54;
		}
	}
	return 0;
}

DWORD WINAPI Build_add(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 19; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_ADD32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_ADD16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_ADD8);
			}

			*(DWORD*)(pbVMBlockCode + 14) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 18, &pConDisasm->Operand1);
			*(pbVMBlockCode + 18) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 19;
		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
			if (onlyReturnLenght == TRUE) { return 35; }

			*(DWORD*)(pbVMBlockCode) = FillPushMemOpCode(0x00, 4, &pConDisasm->Operand2);
			FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 4);

			*(DWORD*)(pbVMBlockCode + 21) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 25, &pConDisasm->Operand1);
			*(pbVMBlockCode + 25) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_ADD32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_ADD16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_ADD8);
			}

			*(DWORD*)(pbVMBlockCode + 30) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 34, &pConDisasm->Operand1);
			*(pbVMBlockCode + 34) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 35;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 22; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			*(pbVMBlockCode + 12) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_ADD32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_ADD16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_ADD8);
			}

			*(DWORD*)(pbVMBlockCode + 17) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 21, &pConDisasm->Operand1);
			*(pbVMBlockCode + 21) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 22;
		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 51; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 9);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_ADD32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_ADD16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_ADD8);
			}

			*(DWORD*)(pbVMBlockCode + 30) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 34, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 34);

			return 51;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 54; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 12);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_ADD32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_ADD16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_ADD8);
			}

			*(DWORD*)(pbVMBlockCode + 33) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 37, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 37);
			return 54;
		}
	}
	return 0;
}

DWORD WINAPI Build_and(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 19; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_AND32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_AND16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_AND8);
			}

			*(DWORD*)(pbVMBlockCode + 14) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 18, &pConDisasm->Operand1);
			*(pbVMBlockCode + 18) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 19;
		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
			if (onlyReturnLenght == TRUE) { return 35; }

			*(DWORD*)(pbVMBlockCode) = FillPushMemOpCode(0x00, 4, &pConDisasm->Operand2);
			FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 4);

			*(DWORD*)(pbVMBlockCode + 21) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 25, &pConDisasm->Operand1);
			*(pbVMBlockCode + 25) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_AND32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_AND16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_AND8);
			}

			*(DWORD*)(pbVMBlockCode + 30) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 34, &pConDisasm->Operand1);
			*(pbVMBlockCode + 34) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 35;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 22; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			*(pbVMBlockCode + 12) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_AND32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_AND16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_AND8);
			}

			*(DWORD*)(pbVMBlockCode + 17) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 21, &pConDisasm->Operand1);
			*(pbVMBlockCode + 21) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 22;
		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 51; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 9);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_AND32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_AND16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_AND8);
			}

			*(DWORD*)(pbVMBlockCode + 30) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 34, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 34);

			return 51;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 54; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 12);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_AND32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_AND16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_AND8);
			}

			*(DWORD*)(pbVMBlockCode + 33) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 37, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 37);
			return 54;
		}
	}
	return 0;
}
DWORD WINAPI Build_or(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 19; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_OR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_OR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_OR8);
			}

			*(DWORD*)(pbVMBlockCode + 14) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 18, &pConDisasm->Operand1);
			*(pbVMBlockCode + 18) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 19;
		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
			if (onlyReturnLenght == TRUE) { return 35; }

			*(DWORD*)(pbVMBlockCode) = FillPushMemOpCode(0x00, 4, &pConDisasm->Operand2);
			FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 4);

			*(DWORD*)(pbVMBlockCode + 21) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 25, &pConDisasm->Operand1);
			*(pbVMBlockCode + 25) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_OR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_OR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_OR8);
			}

			*(DWORD*)(pbVMBlockCode + 30) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 34, &pConDisasm->Operand1);
			*(pbVMBlockCode + 34) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 35;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 22; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			*(pbVMBlockCode + 12) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_OR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_OR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_OR8);
			}

			*(DWORD*)(pbVMBlockCode + 17) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 21, &pConDisasm->Operand1);
			*(pbVMBlockCode + 21) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 22;
		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 51; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 9);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_OR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_OR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_OR8);
			}

			*(DWORD*)(pbVMBlockCode + 30) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 34, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 34);

			return 51;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 54; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 12);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_OR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_OR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_OR8);
			}

			*(DWORD*)(pbVMBlockCode + 33) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 37, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 37);
			return 54;
		}
	}
	return 0;
}
DWORD WINAPI Build_xor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 19; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_XOR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_XOR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_XOR8);
			}

			*(DWORD*)(pbVMBlockCode + 14) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 18, &pConDisasm->Operand1);
			*(pbVMBlockCode + 18) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 19;
		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
			if (onlyReturnLenght == TRUE) { return 35; }

			*(DWORD*)(pbVMBlockCode) = FillPushMemOpCode(0x00, 4, &pConDisasm->Operand2);
			FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 4);

			*(DWORD*)(pbVMBlockCode + 21) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 25, &pConDisasm->Operand1);
			*(pbVMBlockCode + 25) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_XOR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_XOR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_XOR8);
			}

			*(DWORD*)(pbVMBlockCode + 30) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 34, &pConDisasm->Operand1);
			*(pbVMBlockCode + 34) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 35;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 22; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			*(pbVMBlockCode + 12) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_XOR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_XOR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_XOR8);
			}

			*(DWORD*)(pbVMBlockCode + 17) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 21, &pConDisasm->Operand1);
			*(pbVMBlockCode + 21) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			return 22;
		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 51; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 9);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_XOR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_XOR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_XOR8);
			}

			*(DWORD*)(pbVMBlockCode + 30) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 34, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 34);

			return 51;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 54; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 12);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_XOR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_XOR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_XOR8);
			}

			*(DWORD*)(pbVMBlockCode + 33) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 37, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 37);
			return 54;
		}
	}
	return 0;
}
DWORD WINAPI Build_cmp(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 14; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_CMP32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_CMP16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_CMP8);
			}

			return 14;
		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
			if (onlyReturnLenght == TRUE) { return 30; }

			*(DWORD*)(pbVMBlockCode) = FillPushMemOpCode(0x00, 4, &pConDisasm->Operand2);
			FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 4);

			*(DWORD*)(pbVMBlockCode + 21) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 25, &pConDisasm->Operand1);
			*(pbVMBlockCode + 25) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_CMP32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_CMP16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_CMP8);
			}


			return 30;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 17; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			*(pbVMBlockCode + 12) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_CMP32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_CMP16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_CMP8);
			}


			return 17;
		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 30; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 9);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_CMP32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_CMP16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_CMP8);
			}


			return 30;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 33; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 12);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_CMP32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_CMP16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_CMP8);
			}

			return 33;
		}
	}
	return 0;
}

DWORD WINAPI Build_test(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 14; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_TEST32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_TEST16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 14, VM_TEST8);
			}

			return 14;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 17; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			//*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			*(pbVMBlockCode + 12) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_TEST32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_TEST16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_TEST8);
			}


			return 17;
		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			if (onlyReturnLenght == TRUE) { return 30; }

			*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
			*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(DWORD*)(pbVMBlockCode + 5) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand2), 9, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 9);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_TEST32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_TEST16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 26) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2) + GetOpSizeBytes(&pConDisasm->Operand1), 30, VM_TEST8);
			}


			return 30;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			if (onlyReturnLenght == TRUE) { return 33; }

			*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
			*(DWORD*)(pbVMBlockCode + 4) = TransformImmSingleValue(pConDisasm->Instruction.Immediat, &pConDisasm->Operand2, &pConDisasm->Operand1);

			*(DWORD*)(pbVMBlockCode + 8) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
			FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 12);

			if (pConDisasm->Operand1.OpSize == OP32) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_TEST32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_TEST16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_TEST8);
			}

			return 33;
		}
	}
	return 0;
}
