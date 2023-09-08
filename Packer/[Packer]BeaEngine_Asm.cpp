#include <Windows.h>
#include "[Packer]BeaEngine_Asm.h"
#include "[Packer]VMCodeWrite.h"
#include "../StubInfo_Public.h"

#define STD_FUNCTION_HEADCODE "\x55\x8B\xEC" //push ebp|mov ebp,esp
#define STD_FUNCTION_HEADCODE2 "\x56\x8B\xF1" //push esi|mov esi,ecx
#define STD_FUNCTION_HEADCODE3 "\x55\x89\xE5" //push ebp|mov ebp,esp

DWORD64 WINAPI FindSDKFunctionHead(CONST DWORD64 qwLVMPBeginAddress, DWORD64 qwSectionStartAddress, DWORD dwSectionSize, BOOL bFileType) {
	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	conDisasm.EIP = qwSectionStartAddress;
	
	INT len = 0, Error = 0;
	DWORD64 qwReturnValue = 0;
	while((conDisasm.EIP <= (qwSectionStartAddress + dwSectionSize)) && (!Error)){
		len = Disasm((LPDISASM)&conDisasm);
		if (len != UNKNOWN_OPCODE) {
			if (memcmp((LPVOID)conDisasm.EIP, STD_FUNCTION_HEADCODE, 3) == 0) {
				qwReturnValue = conDisasm.EIP;
			}
			if (conDisasm.EIP == qwLVMPBeginAddress) {
				break;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}
			conDisasm.EIP = conDisasm.EIP + len;
		}
		else {
			qwReturnValue = 0; //有可能检测到其他的VM标志.
			Error = 1;
		}
	}

	return qwReturnValue;
}

DWORD64 WINAPI FindSDKFunctionTail(CONST DWORD64 qwLVMPBeginAddress, DWORD64 qwSectionStartAddress, DWORD dwSectionSize, BOOL bFileType, DWORD& dwRetnCodeLen) {
	DISASM conDisasm = { 0 };
	DWORD64 dwJumpMaxAddress = 0;
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	conDisasm.EIP = qwLVMPBeginAddress + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
	
	INT len = 0, Error = 0;
	DWORD64 qwReturnValue = 0;
	while ((conDisasm.EIP <= (qwSectionStartAddress + dwSectionSize)) && (!Error)) {
		len = Disasm((LPDISASM)&conDisasm);
		if (len != UNKNOWN_OPCODE) {
			if (conDisasm.Instruction.BranchType == RetType) {
				if (dwJumpMaxAddress > conDisasm.EIP) {
					conDisasm.EIP = dwJumpMaxAddress;
					continue;
				}
				else {
					dwRetnCodeLen = len;
					qwReturnValue = conDisasm.EIP;
					break;
				}
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}
			if ((conDisasm.Instruction.BranchType != 0) && (conDisasm.Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) && (conDisasm.Instruction.Mnemonic[0] == 'j')) {
				if (conDisasm.Instruction.AddrValue > dwJumpMaxAddress) {
					dwJumpMaxAddress = conDisasm.Instruction.AddrValue;
				}
			}
			if (strcmp(conDisasm.Instruction.Mnemonic, "nop") == 0) { //NOP
				dwRetnCodeLen = 1;
				qwReturnValue = conDisasm.EIP;
				break;
			}

			if ((memcmp((LPVOID)conDisasm.EIP, "\xCC\xCC", 2) == 0) || (memcmp((LPVOID)conDisasm.EIP, "\x00\x00", 2) == 0)) {
				dwRetnCodeLen = 2;
				qwReturnValue = conDisasm.EIP;
				break;
			}

			conDisasm.EIP = conDisasm.EIP + len;
		}
		else {
			qwReturnValue = 0; //有可能检测到其他的VM标志.
			Error = 1;
		}
	}

	return qwReturnValue;
}


DWORD64 WINAPI FindFunctionHead(DWORD64 qwStartFindAddress, DWORD64 qwEndAddress, BOOL bFileType) {
	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	conDisasm.EIP = qwStartFindAddress;
	INT len = 0, Error = 0;
	DWORD64 qwReturnValue = 0;
	while ((conDisasm.EIP <= qwEndAddress) && (!Error)) {
		len = Disasm((LPDISASM)&conDisasm);
		if (len != UNKNOWN_OPCODE) {
			if (memcmp((LPVOID)conDisasm.EIP, STD_FUNCTION_HEADCODE, 3) == 0) { //push ebp
				qwReturnValue = conDisasm.EIP;
				break;
			}
			if (memcmp((LPVOID)conDisasm.EIP, STD_FUNCTION_HEADCODE2, 3) == 0) {
				qwReturnValue = conDisasm.EIP;
				break;
			}
			if (memcmp((LPVOID)conDisasm.EIP, STD_FUNCTION_HEADCODE3, 3) == 0) {
				qwReturnValue = conDisasm.EIP;
				break;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}
			conDisasm.EIP = conDisasm.EIP + len;
		}
		else {
			qwReturnValue = 0; //有可能检测到其他的VM标志.
			Error = 1;
		}
	}
	return qwReturnValue;
}

DWORD64 WINAPI FindFunctionTail(DWORD64 qwFuncHeadAddress, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwRetnCodeLen) {
	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	conDisasm.EIP = qwFuncHeadAddress;

	INT len = 0, Error = 0;
	DWORD64 qwReturnValue = 0;
	while ((conDisasm.EIP <= qwEndAddress) && (!Error)) {
		len = Disasm((LPDISASM)&conDisasm);
		if (len != UNKNOWN_OPCODE) {
			if (conDisasm.Instruction.BranchType == RetType) {
				dwRetnCodeLen = len;
				qwReturnValue = conDisasm.EIP;
				break;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}
			conDisasm.EIP = conDisasm.EIP + len;
		}
		else {
			qwReturnValue = 0; //有可能检测到其他的VM标志.
			Error = 1;
		}
	}

	return qwReturnValue;
}

DWORD64 WINAPI FindFunctionTailNew(DWORD64 qwFuncHeadAddress, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwRetnCodeLen) {
	DISASM conDisasm = { 0 };
	DWORD64 dwJumpMaxAddress = 0; //记录的最大跳转地址
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	conDisasm.EIP = qwFuncHeadAddress;

	INT len = 0, Error = 0;
	DWORD64 qwReturnValue = 0;
	while ((conDisasm.EIP <= qwEndAddress) && (!Error)) {
		len = Disasm((LPDISASM)&conDisasm);
		if (len != UNKNOWN_OPCODE) {
			if (conDisasm.Instruction.BranchType == RetType) {
				if (dwJumpMaxAddress > conDisasm.EIP) {
					conDisasm.EIP = dwJumpMaxAddress;
					continue;
				}
				else {
					dwRetnCodeLen = len;
					qwReturnValue = conDisasm.EIP;
					break;
				}
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
				continue;
			}
			if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
				conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
				continue;
			}
			if ((conDisasm.Instruction.BranchType != 0) && (conDisasm.Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) && (conDisasm.Instruction.Mnemonic[0] == 'j')) {
				if (conDisasm.Instruction.AddrValue > dwJumpMaxAddress) {
					dwJumpMaxAddress = conDisasm.Instruction.AddrValue;
				}
			}

			if (strcmp(conDisasm.Instruction.Mnemonic, "nop") == 0) { //NOP
				dwRetnCodeLen = 1;
				qwReturnValue = conDisasm.EIP;
				break;
			}

			if ((memcmp((LPVOID)conDisasm.EIP, "\xCC\xCC", 2) == 0) || (memcmp((LPVOID)conDisasm.EIP, "\x00\x00", 2) == 0)) {
				dwRetnCodeLen = 2;
				qwReturnValue = conDisasm.EIP;
				break;
			}
			if ((conDisasm.Instruction.BranchType == JmpType) && (conDisasm.Operand1.OpType == RELATIVE_ + CONSTANT_TYPE) && (conDisasm.Instruction.Mnemonic[0] == 'j')) {
				if (conDisasm.Instruction.AddrValue > qwFuncHeadAddress) {
					if (conDisasm.EIP == qwFuncHeadAddress) {
						dwRetnCodeLen = len;
						qwReturnValue = conDisasm.EIP;
						break;
					}
				}
				else {
					dwRetnCodeLen = len;
					qwReturnValue = conDisasm.EIP;
					break;
				}
			}

			if (((memcmp((LPVOID)conDisasm.EIP, STD_FUNCTION_HEADCODE, 3) == 0) || (memcmp((LPVOID)conDisasm.EIP, STD_FUNCTION_HEADCODE2, 3) == 0) || (memcmp((LPVOID)conDisasm.EIP, STD_FUNCTION_HEADCODE3, 3) == 0)) && (conDisasm.EIP != qwFuncHeadAddress)) {
				dwRetnCodeLen = 3;
				qwReturnValue = conDisasm.EIP;
				break;
			}

			conDisasm.EIP = conDisasm.EIP + len;
		}
		else {
			qwReturnValue = 0; //有可能检测到其他的VM标志.
			Error = 1;
		}
	}

	return qwReturnValue;
}

BOOL WINAPI IsSehFunction(DWORD64 qwFuncHeadAddress, DWORD64 qwFuncTailAddress, DWORD dwVirtualFuncHeadAddress, DWORD dwVirtualFuncTailAddress, BOOL bFileType, DWORD* pdwScopeTableAddr) {
	DISASM conDisasm = { 0 };
	conDisasm.EIP = qwFuncHeadAddress;
	conDisasm.VirtualAddr = dwVirtualFuncHeadAddress;
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	DWORD64 qwCurrentEIP = 0;
	DWORD64 qwCurrentVirtualAddr = 0;
	BOOL bRet = FALSE;

	INT len_main = 0, Error = 0, len = 0;
	while ((conDisasm.EIP <= qwFuncTailAddress) && (!Error)) {
		*pdwScopeTableAddr = 0;
		qwCurrentEIP = conDisasm.EIP;
		qwCurrentVirtualAddr = conDisasm.VirtualAddr;
		len_main = Disasm((LPDISASM)&conDisasm);
		if (len_main != UNKNOWN_OPCODE) {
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
			len = len_main;
			if (strcmp(conDisasm.Instruction.Mnemonic, "push") == 0) {
				if ((conDisasm.Operand2.OpSize != 8) || (conDisasm.Operand2.OpType != ABSOLUTE_ + CONSTANT_TYPE)) {
					conDisasm.EIP = qwCurrentEIP;
					conDisasm.VirtualAddr = qwCurrentVirtualAddr;
					conDisasm.EIP += len_main;
					conDisasm.VirtualAddr += len_main;
					continue;
				}
			}
			else {
				conDisasm.EIP = qwCurrentEIP;
				conDisasm.VirtualAddr = qwCurrentVirtualAddr;
				conDisasm.EIP += len_main;
				conDisasm.VirtualAddr += len_main;
				continue;
			}
			conDisasm.EIP += len;
			conDisasm.VirtualAddr += len;
			len = Disasm((LPDISASM)&conDisasm);
			if (strcmp(conDisasm.Instruction.Mnemonic, "push") == 0) { //ScopeTable
				if ((conDisasm.Operand2.OpSize != 32) || (conDisasm.Operand2.OpType != ABSOLUTE_ + CONSTANT_TYPE)) {
					conDisasm.EIP = qwCurrentEIP;
					conDisasm.VirtualAddr = qwCurrentVirtualAddr;
					conDisasm.EIP += len_main;
					conDisasm.VirtualAddr += len_main;
					continue;
				}
			}
			else {
				conDisasm.EIP = qwCurrentEIP;
				conDisasm.VirtualAddr = qwCurrentVirtualAddr;
				conDisasm.EIP += len_main;
				conDisasm.VirtualAddr += len_main;
				continue;
			}
			*pdwScopeTableAddr = (DWORD)conDisasm.Instruction.Immediat;
			conDisasm.EIP += len;
			conDisasm.VirtualAddr += len;
			len = Disasm((LPDISASM)&conDisasm);
			if (strcmp(conDisasm.Instruction.Mnemonic, "push") == 0) {
				if ((conDisasm.Operand2.OpSize != 32) || (conDisasm.Operand2.OpType != ABSOLUTE_ + CONSTANT_TYPE)) {
					conDisasm.EIP = qwCurrentEIP;
					conDisasm.VirtualAddr = qwCurrentVirtualAddr;
					conDisasm.EIP += len_main;
					conDisasm.VirtualAddr += len_main;
					continue;
				}
			}
			else {
				conDisasm.EIP = qwCurrentEIP;
				conDisasm.VirtualAddr = qwCurrentVirtualAddr;
				conDisasm.EIP += len_main;
				conDisasm.VirtualAddr += len_main;
				continue;
			}
			conDisasm.EIP += len;
			conDisasm.VirtualAddr += len;
			len = Disasm((LPDISASM)&conDisasm);
			if (strcmp(conDisasm.Instruction.Mnemonic, "mov") == 0) {
				if ((conDisasm.Operand2.OpSize != 32) || (conDisasm.Operand2.SegmentReg != FSReg) || (conDisasm.Operand2.OpType != MEMORY_TYPE) || (conDisasm.Operand2.Memory.Displacement != 0) || (conDisasm.Operand1.OpType != REGISTER_TYPE)) {
					conDisasm.EIP = qwCurrentEIP;
					conDisasm.VirtualAddr = qwCurrentVirtualAddr;
					conDisasm.EIP += len_main;
					conDisasm.VirtualAddr += len_main;
					continue;
				}
			}
			else {
				conDisasm.EIP = qwCurrentEIP;
				conDisasm.VirtualAddr = qwCurrentVirtualAddr;
				conDisasm.EIP += len_main;
				conDisasm.VirtualAddr += len_main;
				continue;
			}
			//走到这里说明已符合VC-SEH特征
			
			bRet = TRUE;
			break;
		}
		else {
			Error = 1;
		}
		conDisasm.EIP = qwCurrentEIP;
		conDisasm.VirtualAddr = qwCurrentVirtualAddr;
		conDisasm.EIP += len_main;
		conDisasm.VirtualAddr += len_main;
	}
	return bRet;
}


VOID WINAPI GetSehFunctionJmpAddr(DWORD64 qwFuncHeadAddress, DWORD64 qwFuncTailAddress, DWORD dwVirtualFuncHeadAddress, DWORD dwVirtualFuncTailAddress, BOOL bFileType, std::vector<DWORD64>* pJmpFuncAddressArray) {
	DISASM conDisasm = { 0 };
	conDisasm.EIP = qwFuncHeadAddress;
	conDisasm.VirtualAddr = dwVirtualFuncHeadAddress;
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	DWORD64 qwCurrentEIP = 0;
	DWORD64 qwCurrentVirtualAddr = 0;
	pJmpFuncAddressArray->clear();
	INT len_main = 0, Error = 0, len = 0;
	while ((conDisasm.EIP <= qwFuncTailAddress) && (!Error)) {
		
		qwCurrentEIP = conDisasm.EIP;
		qwCurrentVirtualAddr = conDisasm.VirtualAddr;
		len_main = Disasm((LPDISASM)&conDisasm);
		if (len_main != UNKNOWN_OPCODE) {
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
			len = len_main;
			if (strcmp(conDisasm.Instruction.Mnemonic, "mov") == 0) {
				if ((conDisasm.Operand1.OpSize != 32) || (conDisasm.Operand1.OpType != MEMORY_TYPE) || (conDisasm.Operand1.Memory.BaseRegister != REG5) || (conDisasm.Operand2.OpType != ABSOLUTE_ + CONSTANT_TYPE) || ((DWORD)conDisasm.Operand1.Memory.Displacement != -0x00000004)) {
					conDisasm.EIP = qwCurrentEIP;
					conDisasm.VirtualAddr = qwCurrentVirtualAddr;
					conDisasm.EIP += len_main;
					conDisasm.VirtualAddr += len_main;
					continue;
				}
			}
			else {
				conDisasm.EIP = qwCurrentEIP;
				conDisasm.VirtualAddr = qwCurrentVirtualAddr;
				conDisasm.EIP += len_main;
				conDisasm.VirtualAddr += len_main;
				continue;
			}
			
			conDisasm.EIP += len;
			conDisasm.VirtualAddr += len;
			len = Disasm((LPDISASM)&conDisasm);
			if (conDisasm.Instruction.Mnemonic[0] == 'j' && conDisasm.Instruction.BranchType == JmpType) {
				if ((conDisasm.Operand1.OpType != RELATIVE_ + CONSTANT_TYPE)) {
					conDisasm.EIP = qwCurrentEIP;
					conDisasm.VirtualAddr = qwCurrentVirtualAddr;
					conDisasm.EIP += len_main;
					conDisasm.VirtualAddr += len_main;
					continue;
				}
			}
			else {
				conDisasm.EIP = qwCurrentEIP;
				conDisasm.VirtualAddr = qwCurrentVirtualAddr;
				conDisasm.EIP += len_main;
				conDisasm.VirtualAddr += len_main;
				continue;
			}
			conDisasm.EIP = qwCurrentEIP;
			conDisasm.VirtualAddr = qwCurrentVirtualAddr;
			conDisasm.EIP += len_main;
			conDisasm.VirtualAddr += len_main;
			pJmpFuncAddressArray->push_back(conDisasm.Instruction.AddrValue);
			continue;
		}
		else {
			Error = 1;
			break;
		}
		conDisasm.EIP = qwCurrentEIP;
		conDisasm.VirtualAddr = qwCurrentVirtualAddr;
		conDisasm.EIP += len_main;
		conDisasm.VirtualAddr += len_main;
	}
}