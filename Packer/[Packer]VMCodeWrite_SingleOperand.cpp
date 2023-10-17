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