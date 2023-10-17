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

//Ë«²Ù×÷Êý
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

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();
		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
			
			vmwf.vdPushMem(&pConDisasm->Operand2);
			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			
			vmwf.vdPushImm_unsignedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand1.OpSize);
			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();
		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_unsignedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand1.OpSize);
			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();
		}
	}
	return 0;
}


DWORD WINAPI Build_sub(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_SUB32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_SUB16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_SUB8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {

			vmwf.vdPushMem(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_SUB32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_SUB16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_SUB8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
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
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_SUB32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_SUB16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_SUB8);

			}

			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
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
	}
	return 0;
}

DWORD WINAPI Build_add(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_ADD32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_ADD16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_ADD8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {

			vmwf.vdPushMem(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_ADD32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_ADD16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_ADD8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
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
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_ADD32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_ADD16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_ADD8);

			}

			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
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
	}
	return 0;
}

DWORD WINAPI Build_and(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_AND32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_AND16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_AND8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {

			vmwf.vdPushMem(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_AND32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_AND16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_AND8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_AND32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_AND16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_AND8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_AND32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_AND16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_AND8);

			}

			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_AND32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_AND16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_AND8);

			}

			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
	}
	return 0;
}
DWORD WINAPI Build_or(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_OR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_OR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_OR8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {

			vmwf.vdPushMem(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_OR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_OR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_OR8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_OR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_OR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_OR8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_OR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_OR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_OR8);

			}

			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_OR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_OR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_OR8);

			}

			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
	}
	return 0;
}
DWORD WINAPI Build_xor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {

			vmwf.vdPushMem(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushMem(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR8);

			}

			vmwf.vdPopReg(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_XOR8);

			}

			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_XOR32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_XOR16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_XOR8);

			}

			vmwf.vdPopMem(&pConDisasm->Operand1);

			return vmwf.WriteEnd();

		}
	}
	return 0;
}

DWORD WINAPI Build_cmp(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);

	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_CMP32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_CMP16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_CMP8);

			}

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {

			vmwf.vdPushMem(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_CMP32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_CMP16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_CMP8);

			}

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_CMP32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_CMP16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_CMP8);

			}

			return vmwf.WriteEnd();

		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_CMP32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_CMP16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_CMP8);

			}

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_CMP32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_CMP16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_CMP8);

			}

			return vmwf.WriteEnd();

		}
	}
	return 0;
}

DWORD WINAPI Build_test(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	
	if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_TEST32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_TEST16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_TEST8);

			}

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
			vmwf.vdPushReg(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_TEST32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_TEST16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_TEST8);

			}

			return vmwf.WriteEnd();

		}
	}
	if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {

			vmwf.vdPushReg(&pConDisasm->Operand2);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_TEST32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_TEST16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand2.OpSize) + GetOpSizeBytes(pConDisasm->Operand1.OpSize), VM_TEST8);

			}

			return vmwf.WriteEnd();

		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {

			vmwf.vdPushImm_signedImm(pConDisasm->Instruction.Immediat, pConDisasm->Operand2.OpSize, pConDisasm->Operand1.OpSize);
			vmwf.vdPushMem(&pConDisasm->Operand1);

			if (pConDisasm->Operand1.OpSize == OP32) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_TEST32);
			}
			if (pConDisasm->Operand1.OpSize == OP16) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_TEST16);
			}
			if (pConDisasm->Operand1.OpSize == OP8) {
				vmwf.BuildVMOpcode(GetOpSizeBytes(pConDisasm->Operand1.OpSize) * 2, VM_TEST8);

			}

			return vmwf.WriteEnd();

		}
	}
	return 0;
}

