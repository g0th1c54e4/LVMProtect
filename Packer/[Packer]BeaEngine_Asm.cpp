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