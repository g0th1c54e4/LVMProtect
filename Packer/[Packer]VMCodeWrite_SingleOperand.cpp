#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"
#include "[Packer]VMCodeWriteFactory.h"

DWORD WINAPI Build_push(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_pop(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_inc(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_dec(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD WINAPI Build_not(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);

//单操作数
DWORD WINAPI Opcode1OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	
	if (strcmp(pConDisasm->Instruction.Mnemonic, "push") == 0) {
		return Build_push(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "pop") == 0) {
		return Build_pop(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "inc") == 0) {
		return Build_inc(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "dec") == 0) {
		return Build_dec(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}
	
	if (strcmp(pConDisasm->Instruction.Mnemonic, "not") == 0) {
		return Build_not(pConDisasm, pbVMBlockCode, onlyReturnLenght);
	}

	return 0;
}

DWORD WINAPI Build_push(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	// BeaEngine BUG:push的操作数保存到了Operand2而不是Operand1
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 9; }
		//
		//*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand2);
		//*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);
		//
		//if (pConDisasm->Operand2.OpSize == OP32) {
		//	*(DWORD*)(pbVMBlockCode + 5) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2), 9, VM_PUSH32);
		//}
		//if (pConDisasm->Operand2.OpSize == OP16) {
		//	*(DWORD*)(pbVMBlockCode + 5) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2), 9, VM_PUSH16);
		//}
		//
		//return 9;

		vmwf.vdPushReg(&pConDisasm->Operand2);
		if (pConDisasm->Operand2.OpSize == OP32) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize), VM_PUSH32);
		}
		if (pConDisasm->Operand2.OpSize == OP16) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize), VM_PUSH16);
		}

		return vmwf.WriteEnd();
	}

	if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 25; }
		//
		//*(DWORD*)(pbVMBlockCode) = FillPushMemOpCode(0x00, 4, &pConDisasm->Operand2);
		//FillMemParam(&pConDisasm->Operand2, pbVMBlockCode + 4);
		//
		//if (pConDisasm->Operand2.OpSize == OP32) {
		//	*(DWORD*)(pbVMBlockCode + 21) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2), 25, VM_PUSH32);
		//}
		//if (pConDisasm->Operand2.OpSize == OP16) {
		//	*(DWORD*)(pbVMBlockCode + 21) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand2), 25, VM_PUSH16);
		//}
		//return 25;

		vmwf.vdPushMem(&pConDisasm->Operand2);
		if (pConDisasm->Operand2.OpSize == OP32) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize), VM_PUSH32);
		}
		if (pConDisasm->Operand2.OpSize == OP16) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize), VM_PUSH16);
		}

		return vmwf.WriteEnd();
	}

	if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
		//push imm : 无论入栈的立即数是什么位数，到栈中的永远都是一个32位的立即数值
		
		//if (onlyReturnLenght == TRUE) { return 12; }

		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.Immediat;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_PUSH32);
		//
		//return 12;

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)pConDisasm->Instruction.Immediat);
		vmwf.BuildVMOpcode(0x04, VM_PUSH32);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_pop(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 12; }
		//
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
		//
		//if (pConDisasm->Operand1.OpSize == OP32) { //这里的0x04是指刚刚push进来的32位的寄存器偏移值
		//	*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_POP_REG32);
		//}
		//if (pConDisasm->Operand1.OpSize == OP16) {
		//	*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VM_POP_REG16);
		//}
		//return 12;


		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)GprGetRegOffset(pConDisasm->Operand1.Registers.gpr));

		if (pConDisasm->Operand1.OpSize == OP32) {
			vmwf.BuildVMOpcode(0x04, VM_POP_REG32);
		}
		if (pConDisasm->Operand1.OpSize == OP16) {
			vmwf.BuildVMOpcode(0x04, VM_POP_REG16);
		}

		return vmwf.WriteEnd();

	}

	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 44; }
		//
		//*(DWORD*)(pbVMBlockCode) = FillVMOpcode(0x00, 4, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)GprGetRegOffsetMem(pConDisasm->Operand1.Memory.BaseRegister);
		//*(DWORD*)(pbVMBlockCode + 8) = FillVMOpcode(0x04, 12, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 12) = (DWORD)GprGetRegOffsetMem(pConDisasm->Operand1.Memory.IndexRegister);
		//*(DWORD*)(pbVMBlockCode + 16) = FillVMOpcode(0x08, 20, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 20) = (DWORD)pConDisasm->Operand1.Memory.Scale;
		//*(DWORD*)(pbVMBlockCode + 24) = FillVMOpcode(0x0C, 28, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 28) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
		//*(DWORD*)(pbVMBlockCode + 32) = FillVMOpcode(0x10, 36, VMD_PUSH_IMM32);
		//*(DWORD*)(pbVMBlockCode + 36) = (DWORD)pConDisasm->Operand1.SegmentReg;
		//
		//if (pConDisasm->Operand1.OpSize == OP32) {
		//	*(DWORD*)(pbVMBlockCode + 40) = FillVMOpcode(0x14, 44, VM_POP_MEM32);
		//}
		//if (pConDisasm->Operand1.OpSize == OP16) {
		//	*(DWORD*)(pbVMBlockCode + 40) = FillVMOpcode(0x14, 44, VM_POP_MEM16);
		//}
		//return 44;

		vmwf.BuildVMOpcode(0x00, VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)GprGetRegOffsetMem(pConDisasm->Operand1.Memory.BaseRegister));
		vmwf.BuildVMOpcode(0x04, VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)GprGetRegOffsetMem(pConDisasm->Operand1.Memory.IndexRegister));
		vmwf.BuildVMOpcode(0x08, VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)pConDisasm->Operand1.Memory.Scale);
		vmwf.BuildVMOpcode(0x0C, VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)pConDisasm->Operand1.Memory.Displacement);
		vmwf.BuildVMOpcode(0x10, VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)pConDisasm->Operand1.SegmentReg);

		if (pConDisasm->Operand1.OpSize == OP32) {
			vmwf.BuildVMOpcode(0x14, VM_POP_MEM32);
        }
        if (pConDisasm->Operand1.OpSize == OP16) {
			vmwf.BuildVMOpcode(0x14, VM_POP_MEM16);
        }

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_inc(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 22; }
		//*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
		//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)1;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
		//*(pbVMBlockCode + 12) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
		//
		//if (pConDisasm->Operand1.OpSize == OP32) {
		//	*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_ADD32);
		//}
		//if (pConDisasm->Operand1.OpSize == OP16) {
		//	*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_ADD16);
		//}
		//if (pConDisasm->Operand1.OpSize == OP8) {
		//	*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_ADD8);
		//}
		//
		//*(DWORD*)(pbVMBlockCode + 17) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 21, &pConDisasm->Operand1);
		//*(pbVMBlockCode + 21) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
		//
		//return 22;

		vmwf.vdPushImm_unsignedImm(1, pConDisasm->Operand1.OpSize);
		vmwf.vdPushReg(&pConDisasm->Operand1);
		
		if (pConDisasm->Operand1.OpSize == OP32) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_ADD32);
		}
		if (pConDisasm->Operand1.OpSize == OP16) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_ADD16);
		}
		if (pConDisasm->Operand1.OpSize == OP8) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_ADD8);
		}
		
		vmwf.vdPopReg(&pConDisasm->Operand1);

		return vmwf.WriteEnd();

	}

	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 54; }
		//*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
		//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)1;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
		//FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 12);
		//
		//if (pConDisasm->Operand1.OpSize == OP32) {
		//	*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_ADD32);
		//}
		//if (pConDisasm->Operand1.OpSize == OP16) {
		//	*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_ADD16);
		//}
		//if (pConDisasm->Operand1.OpSize == OP8) {
		//	*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_ADD8);
		//}
		//
		//*(DWORD*)(pbVMBlockCode + 33) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 37, &pConDisasm->Operand1);
		//FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 37);
		//
		//return 54;

		vmwf.vdPushImm_unsignedImm(1, pConDisasm->Operand1.OpSize);
		vmwf.vdPushMem(&pConDisasm->Operand1);

		if (pConDisasm->Operand1.OpSize == OP32) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_ADD32);
		}
		if (pConDisasm->Operand1.OpSize == OP16) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_ADD16);
		}
		if (pConDisasm->Operand1.OpSize == OP8) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_ADD8);
		}

		vmwf.vdPopMem(&pConDisasm->Operand1);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_dec(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 22; }
		//*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
		//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)1;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
		//*(pbVMBlockCode + 12) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
		//
		//if (pConDisasm->Operand1.OpSize == OP32) {
		//	*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_SUB32);
		//}
		//if (pConDisasm->Operand1.OpSize == OP16) {
		//	*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_SUB16);
		//}
		//if (pConDisasm->Operand1.OpSize == OP8) {
		//	*(DWORD*)(pbVMBlockCode + 13) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 17, VM_SUB8);
		//}
		//
		//*(DWORD*)(pbVMBlockCode + 17) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 21, &pConDisasm->Operand1);
		//*(pbVMBlockCode + 21) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
		//
		//return 22;

		vmwf.vdPushImm_unsignedImm(1, pConDisasm->Operand1.OpSize);
		vmwf.vdPushReg(&pConDisasm->Operand1);

		if (pConDisasm->Operand1.OpSize == OP32) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_SUB32);
		}
		if (pConDisasm->Operand1.OpSize == OP16) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_SUB16);
		}
		if (pConDisasm->Operand1.OpSize == OP8) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_SUB8);
		}

		vmwf.vdPopReg(&pConDisasm->Operand1);

		return vmwf.WriteEnd();
	}

	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 54; }
		//*(DWORD*)(pbVMBlockCode) = FillPushImmOpcode(0x00, 4, &pConDisasm->Operand1);
		//*(DWORD*)(pbVMBlockCode + 4) = (DWORD)1;
		//
		//*(DWORD*)(pbVMBlockCode + 8) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 12, &pConDisasm->Operand1);
		//FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 12);
		//
		//if (pConDisasm->Operand1.OpSize == OP32) {
		//	*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_SUB32);
		//}
		//if (pConDisasm->Operand1.OpSize == OP16) {
		//	*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_SUB16);
		//}
		//if (pConDisasm->Operand1.OpSize == OP8) {
		//	*(DWORD*)(pbVMBlockCode + 29) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 33, VM_SUB8);
		//}
		//
		//*(DWORD*)(pbVMBlockCode + 33) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 37, &pConDisasm->Operand1);
		//FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 37);
		//
		//return 54;

		vmwf.vdPushImm_unsignedImm(1, pConDisasm->Operand1.OpSize);
		vmwf.vdPushMem(&pConDisasm->Operand1);

		if (pConDisasm->Operand1.OpSize == OP32) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_SUB32);
		}
		if (pConDisasm->Operand1.OpSize == OP16) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_SUB16);
		}
		if (pConDisasm->Operand1.OpSize == OP8) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_SUB8);
		}

		vmwf.vdPopMem(&pConDisasm->Operand1);

		return vmwf.WriteEnd();
	}
	return 0;
}

DWORD WINAPI Build_not(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 19; }
		//*(DWORD*)(pbVMBlockCode) = FillPushRegOpCode(0x00, 4, &pConDisasm->Operand1);
		//*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
		//
		//*(DWORD*)(pbVMBlockCode + 5) = FillPushRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 9, &pConDisasm->Operand1);
		//*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
		//
		//if (pConDisasm->Operand1.OpSize == OP32) {
		//	*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 14, VM_NOR32);
		//}
		//if (pConDisasm->Operand1.OpSize == OP16) {
		//	*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 14, VM_NOR16);
		//}
		//if (pConDisasm->Operand1.OpSize == OP8) {
		//	*(DWORD*)(pbVMBlockCode + 10) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 14, VM_NOR8);
		//}
		//
		//*(DWORD*)(pbVMBlockCode + 14) = FillPopRegOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 18, &pConDisasm->Operand1);
		//*(pbVMBlockCode + 18) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
		//
		//return 19;

		vmwf.vdPushReg(&pConDisasm->Operand1);
		vmwf.vdPushReg(&pConDisasm->Operand1);

		if (pConDisasm->Operand1.OpSize == OP32) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_NOR32);
		}
		if (pConDisasm->Operand1.OpSize == OP16) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_NOR16);
		}
		if (pConDisasm->Operand1.OpSize == OP8) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_NOR8);
		}

		vmwf.vdPopReg(&pConDisasm->Operand1);

		return vmwf.WriteEnd();
	}

	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		//if (onlyReturnLenght == TRUE) { return 67; }
		//
		//*(DWORD*)(pbVMBlockCode) = FillPushMemOpCode(0x00, 4, &pConDisasm->Operand1);
		//FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 4);
		//
		//*(DWORD*)(pbVMBlockCode + 21) = FillPushMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 25, &pConDisasm->Operand1);
		//FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 25);
		//
		//if (pConDisasm->Operand1.OpSize == OP32) {
		//	*(DWORD*)(pbVMBlockCode + 42) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 46, VM_NOR32);
		//}
		//if (pConDisasm->Operand1.OpSize == OP16) {
		//	*(DWORD*)(pbVMBlockCode + 42) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 46, VM_NOR16);
		//}
		//if (pConDisasm->Operand1.OpSize == OP8) {
		//	*(DWORD*)(pbVMBlockCode + 42) = FillVMOpcode(GetOpSizeBytes(&pConDisasm->Operand1) * 2, 46, VM_NOR8);
		//}
		//
		//*(DWORD*)(pbVMBlockCode + 46) = FillPopMemOpCode(GetOpSizeBytes(&pConDisasm->Operand1), 50, &pConDisasm->Operand1);
		//FillMemParam(&pConDisasm->Operand1, pbVMBlockCode + 50);
		//return 67;

		vmwf.vdPushMem(&pConDisasm->Operand1);
		vmwf.vdPushMem(&pConDisasm->Operand1);
		if (pConDisasm->Operand1.OpSize == OP32) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_NOR32);
		}
		if (pConDisasm->Operand1.OpSize == OP16) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_NOR16);
		}
		if (pConDisasm->Operand1.OpSize == OP8) {
			vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_NOR8);
		}

		vmwf.vdPopMem(&pConDisasm->Operand1);

		return vmwf.WriteEnd();
	}
	return 0;
}