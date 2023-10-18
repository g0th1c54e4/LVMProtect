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
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand2; //操作数1 (BeaEngine BUG:push的操作数保存到了Operand2而不是Operand1)
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

	if (operand1->OpType == Type_Register) {

		vmwf.vdPushReg(operand1);
		if (operand1->OpSize == OP32) {
			vmwf.BuildVMOpcode(VM_PUSH32);
		}
		if (operand1->OpSize == OP16) {
			vmwf.BuildVMOpcode(VM_PUSH16);
		}

		goto write_end;
	}

	if (operand1->OpType == Type_Memory) {

		vmwf.vdPushMem(operand1);
		if (operand1->OpSize == OP32) {
			vmwf.BuildVMOpcode(VM_PUSH32);
		}
		if (operand1->OpSize == OP16) {
			vmwf.BuildVMOpcode(VM_PUSH16);
		}

		goto write_end;
	}

	if (operand1->OpType == Type_Immediat_Absolute) {
		//push imm : 无论入栈的立即数是什么位数，到栈中的永远都是一个32位的立即数值
		
		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData(immediat);
		vmwf.BuildVMOpcode(VM_PUSH32);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_pop(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

	if (operand1->OpType == Type_Register) {

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)GprGetRegOffset(operand1->Registers.gpr));

		if (operand1->OpSize == OP32) {
			vmwf.BuildVMOpcode(VM_POP_REG32);
		}
		if (operand1->OpSize == OP16) {
			vmwf.BuildVMOpcode(VM_POP_REG16);
		}

		goto write_end;

	}

	if (operand1->OpType == Type_Memory) {

		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)GprGetRegOffsetMem(operand1->Memory.BaseRegister));
		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)GprGetRegOffsetMem(operand1->Memory.IndexRegister));
		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)operand1->Memory.Scale);
		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)operand1->Memory.Displacement);
		vmwf.BuildVMOpcode(VMD_PUSH_IMM32);
		vmwf.InsertDwordData((DWORD)operand1->SegmentReg);

		if (operand1->OpSize == OP32) {
			vmwf.BuildVMOpcode(VM_POP_MEM32);
        }
        if (operand1->OpSize == OP16) {
			vmwf.BuildVMOpcode(VM_POP_MEM16);
        }

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_inc(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

	if (operand1->OpType == Type_Register) {

		vmwf.vdPushImm_unsignedImm(1, operand1->OpSize);
		vmwf.vdPushReg(operand1);
		
		if (operand1->OpSize == OP32) {
			vmwf.BuildVMOpcode(VM_ADD32);
		}
		if (operand1->OpSize == OP16) {
			vmwf.BuildVMOpcode(VM_ADD16);
		}
		if (operand1->OpSize == OP8) {
			vmwf.BuildVMOpcode(VM_ADD8);
		}
		
		vmwf.vdPopReg(operand1);

		goto write_end;

	}

	if (operand1->OpType == Type_Memory) {

		vmwf.vdPushImm_unsignedImm(1, operand1->OpSize);
		vmwf.vdPushMem(operand1);

		if (operand1->OpSize == OP32) {
			vmwf.BuildVMOpcode(VM_ADD32);
		}
		if (operand1->OpSize == OP16) {
			vmwf.BuildVMOpcode(VM_ADD16);
		}
		if (operand1->OpSize == OP8) {
			vmwf.BuildVMOpcode(VM_ADD8);
		}

		vmwf.vdPopMem(operand1);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_dec(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

	if (operand1->OpType == Type_Register) {

		vmwf.vdPushImm_unsignedImm(1, operand1->OpSize);
		vmwf.vdPushReg(operand1);

		if (operand1->OpSize == OP32) {
			vmwf.BuildVMOpcode(VM_SUB32);
		}
		if (operand1->OpSize == OP16) {
			vmwf.BuildVMOpcode(VM_SUB16);
		}
		if (operand1->OpSize == OP8) {
			vmwf.BuildVMOpcode(VM_SUB8);
		}

		vmwf.vdPopReg(operand1);

		goto write_end;
	}

	if (operand1->OpType == Type_Memory) {

		vmwf.vdPushImm_unsignedImm(1, operand1->OpSize);
		vmwf.vdPushMem(operand1);

		if (operand1->OpSize == OP32) {
			vmwf.BuildVMOpcode(VM_SUB32);
		}
		if (operand1->OpSize == OP16) {
			vmwf.BuildVMOpcode(VM_SUB16);
		}
		if (operand1->OpSize == OP8) {
			vmwf.BuildVMOpcode(VM_SUB8);
		}

		vmwf.vdPopMem(operand1);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_not(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

	if (operand1->OpType == Type_Register) {

		vmwf.vdPushReg(operand1);
		vmwf.vdPushReg(operand1);

		if (operand1->OpSize == OP32) {
			vmwf.BuildVMOpcode(VM_NOR32);
		}
		if (operand1->OpSize == OP16) {
			vmwf.BuildVMOpcode(VM_NOR16);
		}
		if (operand1->OpSize == OP8) {
			vmwf.BuildVMOpcode(VM_NOR8);
		}

		vmwf.vdPopReg(operand1);

		goto write_end;
	}

	if (operand1->OpType == Type_Memory) {

		vmwf.vdPushMem(operand1);
		vmwf.vdPushMem(operand1);
		if (operand1->OpSize == OP32) {
			vmwf.BuildVMOpcode(VM_NOR32);
		}
		if (operand1->OpSize == OP16) {
			vmwf.BuildVMOpcode(VM_NOR16);
		}
		if (operand1->OpSize == OP8) {
			vmwf.BuildVMOpcode(VM_NOR8);
		}

		vmwf.vdPopMem(operand1);

		goto write_end;
	}
	write_end:
	return vmwf.WriteEnd();
}