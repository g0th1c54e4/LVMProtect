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
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数1
	OPTYPE* operand2 = &pConDisasm->Operand2; //操作数2
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数
	
	if (operand1->OpType == Type_Register) {
		if (operand2->OpType == Type_Register) {
			
			vmwf.vdPushReg(operand2);
			vmwf.vdPopReg(operand1);

			goto write_end;
		}
		if (operand2->OpType == Type_Memory) {
			
			vmwf.vdPushMem(operand2);
			vmwf.vdPopReg(operand1);

			goto write_end;
		}
		if (operand2->OpType == Type_Immediat_Absolute) {
			
			vmwf.vdPushImm_unsignedImm(immediat, operand1->OpSize);
			vmwf.vdPopReg(operand1);

			goto write_end;
		}
	}
	if (operand1->OpType == Type_Memory) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
			vmwf.vdPopMem(operand1);

			goto write_end;

		}
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_unsignedImm(immediat, operand1->OpSize);
			vmwf.vdPopMem(operand1);

			goto write_end;
		}
	}
	write_end:
	return vmwf.WriteEnd();
}


DWORD WINAPI Build_sub(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数1
	OPTYPE* operand2 = &pConDisasm->Operand2; //操作数2
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

	if (operand1->OpType == Type_Register) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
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
		if (operand2->OpType == Type_Memory) {

			vmwf.vdPushMem(operand2);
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
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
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
	}
	if (operand1->OpType == Type_Memory) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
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
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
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
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_add(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数1
	OPTYPE* operand2 = &pConDisasm->Operand2; //操作数2
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

	if (operand1->OpType == Type_Register) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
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
		if (operand2->OpType == Type_Memory) {

			vmwf.vdPushMem(operand2);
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
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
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
	}
	if (operand1->OpType == Type_Memory) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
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
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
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
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_and(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数1
	OPTYPE* operand2 = &pConDisasm->Operand2; //操作数2
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

	if (operand1->OpType == Type_Register) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_AND32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_AND16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_AND8);

			}

			vmwf.vdPopReg(operand1);

			goto write_end;

		}
		if (operand2->OpType == Type_Memory) {

			vmwf.vdPushMem(operand2);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_AND32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_AND16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_AND8);

			}

			vmwf.vdPopReg(operand1);

			goto write_end;

		}
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_AND32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_AND16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_AND8);

			}

			vmwf.vdPopReg(operand1);

			goto write_end;

		}
	}
	if (operand1->OpType == Type_Memory) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
			vmwf.vdPushMem(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_AND32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_AND16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_AND8);

			}

			vmwf.vdPopMem(operand1);

			goto write_end;
		}
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
			vmwf.vdPushMem(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_AND32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_AND16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_AND8);

			}

			vmwf.vdPopMem(operand1);

			goto write_end;

		}
	}
	write_end:
	return vmwf.WriteEnd();
}
DWORD WINAPI Build_or(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数1
	OPTYPE* operand2 = &pConDisasm->Operand2; //操作数2
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

	if (operand1->OpType == Type_Register) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_OR32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_OR16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_OR8);

			}

			vmwf.vdPopReg(operand1);

			goto write_end;

		}
		if (operand2->OpType == Type_Memory) {

			vmwf.vdPushMem(operand2);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_OR32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_OR16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_OR8);

			}

			vmwf.vdPopReg(operand1);

			goto write_end;

		}
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_OR32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_OR16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_OR8);

			}

			vmwf.vdPopReg(operand1);

			goto write_end;

		}
	}
	if (operand1->OpType == Type_Memory) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
			vmwf.vdPushMem(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_OR32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_OR16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_OR8);

			}

			vmwf.vdPopMem(operand1);

			goto write_end;
		}
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
			vmwf.vdPushMem(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_OR32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_OR16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_OR8);

			}

			vmwf.vdPopMem(operand1);

			goto write_end;

		}
	}
	write_end:
	return vmwf.WriteEnd();
}
DWORD WINAPI Build_xor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数1
	OPTYPE* operand2 = &pConDisasm->Operand2; //操作数2
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

		if (operand1->OpType == Type_Register) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_XOR32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_XOR16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_XOR8);

			}

			vmwf.vdPopReg(operand1);

			goto write_end;

		}
		if (operand2->OpType == Type_Memory) {

			vmwf.vdPushMem(operand2);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_XOR32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_XOR16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_XOR8);

			}

			vmwf.vdPopReg(operand1);

			goto write_end;

		}
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_XOR32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_XOR16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_XOR8);

			}

			vmwf.vdPopReg(operand1);

			goto write_end;

		}
	}
	if (operand1->OpType == Type_Memory) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
			vmwf.vdPushMem(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_XOR32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_XOR16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_XOR8);

			}

			vmwf.vdPopMem(operand1);

			goto write_end;
		}
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
			vmwf.vdPushMem(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_XOR32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_XOR16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_XOR8);

			}

			vmwf.vdPopMem(operand1);

			goto write_end;

		}
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_cmp(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数1
	OPTYPE* operand2 = &pConDisasm->Operand2; //操作数2
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数

	if (operand1->OpType == Type_Register) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_CMP32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_CMP16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_CMP8);

			}

			goto write_end;

		}
		if (operand2->OpType == Type_Memory) {

			vmwf.vdPushMem(operand2);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_CMP32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_CMP16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_CMP8);

			}

			goto write_end;

		}
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_CMP32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_CMP16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_CMP8);

			}

			goto write_end;

		}
	}
	if (operand1->OpType == Type_Memory) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
			vmwf.vdPushMem(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_CMP32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_CMP16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_CMP8);

			}

			goto write_end;

		}
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
			vmwf.vdPushMem(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_CMP32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_CMP16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_CMP8);

			}

			goto write_end;

		}
	}
	write_end:
	return vmwf.WriteEnd();
}

DWORD WINAPI Build_test(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght){
	VMCodeWriteFactory vmwf;
	vmwf.WriteBegin(pbVMBlockCode, onlyReturnLenght);
	OPTYPE* operand1 = &pConDisasm->Operand1; //操作数1
	OPTYPE* operand2 = &pConDisasm->Operand2; //操作数2
	DWORD immediat = (DWORD)pConDisasm->Instruction.Immediat; //立即数
	
	if (operand1->OpType == Type_Register) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_TEST32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_TEST16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_TEST8);

			}

			goto write_end;

		}
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
			vmwf.vdPushReg(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_TEST32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_TEST16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_TEST8);

			}

			goto write_end;

		}
	}
	if (operand1->OpType == Type_Memory) {
		if (operand2->OpType == Type_Register) {

			vmwf.vdPushReg(operand2);
			vmwf.vdPushMem(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_TEST32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_TEST16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_TEST8);

			}

			goto write_end;

		}
		if (operand2->OpType == Type_Immediat_Absolute) {

			vmwf.vdPushImm_signedImm(immediat, operand2->OpSize, operand1->OpSize);
			vmwf.vdPushMem(operand1);

			if (operand1->OpSize == OP32) {
				vmwf.BuildVMOpcode(VM_TEST32);
			}
			if (operand1->OpSize == OP16) {
				vmwf.BuildVMOpcode(VM_TEST16);
			}
			if (operand1->OpSize == OP8) {
				vmwf.BuildVMOpcode(VM_TEST8);

			}

			goto write_end;

		}
	}
	write_end:
	return vmwf.WriteEnd();
}