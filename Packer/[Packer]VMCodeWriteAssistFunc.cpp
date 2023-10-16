#include <Windows.h>

#include "[Packer]VMCodeWrite.h"
#include "[Packer]basic_define.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"

DWORD WINAPI FillPushRegOpCode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, Int32 opSize, CHAR* opMnemonic) {
	//if (opSize == OP32) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_REG32);
	//}
	//if (opSize == OP16) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_REG16);
	//}
	//if (opSize == OP8) {
	//	BYTE bHL8bit = JudgeHL8Bit(opMnemonic);
	//	if (bHL8bit != 0xFF && bHL8bit == 0) { //Low 8Bit
	//		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_REG8L);
	//	}
	//	if (bHL8bit != 0xFF && bHL8bit == 1) { //High 8Bit
	//		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_REG8H);
	//	}
	//}

	switch (opSize) {
	case OP32:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_REG32);

	case OP16:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_REG16);

	case OP8:
		BYTE bHL8bit = JudgeHL8Bit(opMnemonic);
		if (bHL8bit != 0xFF && bHL8bit == 0) { //Low 8Bit
			return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_REG8L);
		}
		if (bHL8bit != 0xFF && bHL8bit == 1) { //High 8Bit
			return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_REG8H);
		}

	}

	return 0xFFFFFFFF;
}

DWORD WINAPI FillPopRegOpCode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, Int32 opSize, CHAR* opMnemonic) {
	//if (opSize == OP32) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_REG32);
	//}
	//if (opSize == OP16) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_REG16);
	//}
	//if (opSize == OP8) {
	//	BYTE bHL8bit = JudgeHL8Bit(opMnemonic);
	//	if (bHL8bit != 0xFF && bHL8bit == 0) { //Low 8Bit
	//		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_REG8L);
	//	}
	//	if (bHL8bit != 0xFF && bHL8bit == 1) { //High 8Bit
	//		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_REG8H);
	//	}
	//}

	switch (opSize) {
	case OP32:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_REG32);

	case OP16:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_REG16);

	case OP8:
		BYTE bHL8bit = JudgeHL8Bit(opMnemonic);
		if (bHL8bit != 0xFF && bHL8bit == 0) { //Low 8Bit
			return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_REG8L);
		}
		if (bHL8bit != 0xFF && bHL8bit == 1) { //High 8Bit
			return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_REG8H);
		}

	}

	return 0xFFFFFFFF;
}

DWORD WINAPI FillPushMemOpCode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, Int32 opSize) {
	//if (opSize == OP32) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_MEM32);
	//}
	//if (opSize == OP16) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_MEM16);
	//}
	//if (opSize == OP8) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_MEM8);
	//}

	switch (opSize) {
	case OP32:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_MEM32);

	case OP16:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_MEM16);

	case OP8:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_MEM8);

	}

	return 0xFFFFFFFF;
}

DWORD WINAPI FillPopMemOpCode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, Int32 opSize) {
	//if (opSize == OP32) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_MEM32);
	//}
	//if (opSize == OP16) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_MEM16);
	//}
	//if (opSize == OP8) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_MEM8);
	//}

	switch (opSize) {
	case OP32:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_MEM32);

	case OP16:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_MEM16);

	case OP8:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_POP_MEM8);

	}

	return 0xFFFFFFFF;
}

DWORD WINAPI FillPushImmOpcode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, Int32 opSize) {
	//if (opSize == OP32) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_IMM32);
	//}
	//if (opSize == OP16) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_IMM16);
	//}
	//if (opSize == OP8) {
	//	return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_IMM8);
	//}

	switch (opSize){
	case OP32:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_IMM32);

	case OP16:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_IMM16);

	case OP8:
		return FillVMOpcode(bStackBackTrackBytes, bVMEIPBackTrackBytes, VMD_PUSH_IMM8);

	}

	return 0xFFFFFFFF;
}

BYTE WINAPI JudgeHL8Bit(CHAR* opMnemonic) {
	if (strstr("al|bl|cl|dl", opMnemonic) != 0) {
		return 0;
	}
	if (strstr("ah|bh|ch|dh", opMnemonic) != 0) {
		return 1;
	}
	return 0xFF;

}

DWORD WINAPI TransformImmSingleValue(DWORD64 qwImmValue, Int32 pImmOpSize, Int32 pDestOpSize) {
	DWORD dwValue = 0;
	//if (pImmOpSize == OP32) {
	//	dwValue = (DWORD)(qwImmValue);
	//	signed long dwSignedByte = (signed long)dwValue;
	//	dwValue = (DWORD)dwSignedByte;
	//}
	//if (pImmOpSize == OP16) {
	//	dwValue = (DWORD)(qwImmValue);
	//	signed short int dwSignedByte = (signed short int)dwValue;
	//	dwValue = (DWORD)dwSignedByte;
	//}
	//if (pImmOpSize == OP8) {
	//	dwValue = (DWORD)(qwImmValue);
	//	signed char dwSignedByte = (signed char)dwValue;
	//	dwValue = (DWORD)dwSignedByte;
	//}
	signed short int dwSignedByte = 0;

	switch (pImmOpSize) {
	case OP32:
		dwValue = (DWORD)(qwImmValue);
		dwSignedByte = (signed long)dwValue;
		dwValue = (DWORD)dwSignedByte;
		break;
	case OP16:
		dwValue = (DWORD)(qwImmValue);
		dwSignedByte = (signed short int)dwValue;
		dwValue = (DWORD)dwSignedByte;
		break;

	case OP8:
		dwValue = (DWORD)(qwImmValue);
		dwSignedByte = (signed char)dwValue;
		dwValue = (DWORD)dwSignedByte;
		break;
	}

	//if (pDestOpSize == OP32) {
	//	dwValue = (DWORD)(DWORD)(dwValue);
	//}
	//if (pDestOpSize == OP16) {
	//	dwValue = (DWORD)(WORD)(dwValue);
	//}
	//if (pDestOpSize == OP8) {
	//	dwValue = (DWORD)(BYTE)(dwValue);
	//}

	switch (pDestOpSize) {
	case OP32:
		dwValue = (DWORD)(DWORD)(dwValue);
		break;

	case OP16:
		dwValue = (DWORD)(WORD)(dwValue);
		break;

	case OP8:
		dwValue = (DWORD)(BYTE)(dwValue);
		break;

	}

	return dwValue;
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

DWORD WINAPI FillVMOpcode(BYTE bStackBackTrackBytes, BYTE bVMEIPBackTrackBytes, WORD wdVMOpcode) {
	DWORD dwOpcodeRet = 0;
	BYTE* pbOpcodeRet = (BYTE*)&dwOpcodeRet;
	*(WORD*)pbOpcodeRet = wdVMOpcode;
	bVMEIPBackTrackBytes -= 4;  //这里之所以要减4,是因为VMDispatcher里面已经预先让字节码移动了4个字节,所以减去4字节后就是回溯到上一条指令的偏移.(bVMEIPBackTrackBytes本身是虚拟指令总长度)
	*(BYTE*)(pbOpcodeRet + 2) = bVMEIPBackTrackBytes;
	*(BYTE*)(pbOpcodeRet + 3) = bStackBackTrackBytes;
	return dwOpcodeRet;
}

BYTE WINAPI GetOpSizeBytes(Int32 opSize){
	//if (opSize == OP32) {
	//	return 0x04;
	//}
	//if (opSize == OP16) {
	//	return 0x02;
	//}
	//if (opSize == OP8) {
	//	return 0x01;
	//}

	switch (opSize) {
	case OP32:
		return 0x04;

	case OP16:
		return 0x02;

	case OP8:
		return 0x01;

	}

	return 0x00;
}