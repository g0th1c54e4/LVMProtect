#include "[Packer]VMCodeWriteFactory.h"
#include "[Packer]VMCodeWrite.h"
#include "../VMInstructionSet.h"
#include "../StubInfo_Public.h"
#include <Windows.h>


VOID VMCodeWriteFactory::WriteBegin(BYTE* pbVMBlockCode, BOOL bOnlyRetuenLen){
	m_dwVMCodeLen = 0;
	m_pbVMBlockCode = pbVMBlockCode;
	m_bOnlyRetuenLen = bOnlyRetuenLen;
	m_bExceptionWriteBytes = 0;

	return;
}

DWORD VMCodeWriteFactory::WriteEnd(){
	m_pbVMBlockCode = 0;
	m_bOnlyRetuenLen = FALSE;
	m_bExceptionWriteBytes = 0;
	return m_dwVMCodeLen;
}


VOID VMCodeWriteFactory::vdRetn(WORD wdReleaseBytes){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 6;
		return;
	}

	*(DWORD*)(m_pbVMBlockCode) = FillVMOpcode(m_bExceptionWriteBytes + 4, VMD_RETN);
	*(WORD*)(m_pbVMBlockCode + 4) = wdReleaseBytes;
	m_bExceptionWriteBytes += 6;

	m_dwVMCodeLen += 6;
	m_pbVMBlockCode += 6;
	return;
}

VOID VMCodeWriteFactory::vdFree(){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 4;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillVMOpcode(m_bExceptionWriteBytes + 4, VMD_FREE);
	m_bExceptionWriteBytes += 4;

	m_dwVMCodeLen += 4;
	m_pbVMBlockCode += 4;
	return;
}

VOID VMCodeWriteFactory::vdPushMem(OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		if ((GprGetRegOffset(pOpType->Memory.BaseRegister) == VM_CONTEXT_ESP_OFFSET) || (GprGetRegOffset(pOpType->Memory.IndexRegister) == VM_CONTEXT_ESP_OFFSET)) {
			// 针对真实堆栈寄存器Esp
			vdUpdateEsp();
		}
		m_dwVMCodeLen += 21;
		return;
	}

	if ((GprGetRegOffset(pOpType->Memory.BaseRegister) == VM_CONTEXT_ESP_OFFSET) || (GprGetRegOffset(pOpType->Memory.IndexRegister) == VM_CONTEXT_ESP_OFFSET)) {
		// 针对真实堆栈寄存器Esp
		vdUpdateEsp();
	}

	*(DWORD*)(m_pbVMBlockCode) = FillPushMemOpCode(m_bExceptionWriteBytes + 4, pOpType->OpSize);
	FillMemParam(pOpType, m_pbVMBlockCode + 4);

	m_bExceptionWriteBytes += 21;

	m_dwVMCodeLen += 21;
	m_pbVMBlockCode += 21;
	return;
}

VOID VMCodeWriteFactory::vdPushReg(OPTYPE* pOpType){

	if (m_bOnlyRetuenLen == TRUE) {
		if (GprGetRegOffset(pOpType->Registers.gpr) == VM_CONTEXT_ESP_OFFSET) {
			// 针对真实堆栈寄存器Esp
			vdUpdateEsp();
		}
		m_dwVMCodeLen += 5;
		return;
	}

	if (GprGetRegOffset(pOpType->Registers.gpr) == VM_CONTEXT_ESP_OFFSET) {
		// 针对真实堆栈寄存器Esp
		vdUpdateEsp();
	}

	*(DWORD*)(m_pbVMBlockCode) = FillPushRegOpCode(m_bExceptionWriteBytes + 4, pOpType->OpSize, pOpType->OpMnemonic);
	*(m_pbVMBlockCode + 4) = GprGetRegOffset(pOpType->Registers.gpr);

	m_bExceptionWriteBytes += 5;

	m_dwVMCodeLen += 5;
	m_pbVMBlockCode += 5;

	return;
}

VOID VMCodeWriteFactory::vdPushImm_unsignedImm(DWORD dwImmValue, Int32 Opsize){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 8;
		return;
	}

	*(DWORD*)(m_pbVMBlockCode) = FillPushImmOpcode(m_bExceptionWriteBytes + 4, Opsize);
	*(DWORD*)(m_pbVMBlockCode + 4) = (DWORD)dwImmValue;

	m_bExceptionWriteBytes += 8;

	m_dwVMCodeLen += 8;
	m_pbVMBlockCode += 8;
	return;
	
}

VOID VMCodeWriteFactory::vdPushImm_signedImm(DWORD dwImmValue, Int32 opImmOpSize, Int32 opDestOpSize){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 8;
		return;
	}

	*(DWORD*)(m_pbVMBlockCode) = FillPushImmOpcode(m_bExceptionWriteBytes + 4, opDestOpSize);
	*(DWORD*)(m_pbVMBlockCode + 4) = (DWORD)TransformImmSingleValue(dwImmValue, opImmOpSize, opDestOpSize);

	m_bExceptionWriteBytes += 8;

	m_dwVMCodeLen += 8;
	m_pbVMBlockCode += 8;
	return;
}

VOID VMCodeWriteFactory::vdPopReg(OPTYPE* pOpType){

	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 5;
		if (GprGetRegOffset(pOpType->Registers.gpr) == VM_CONTEXT_ESP_OFFSET) {
			// 针对真实堆栈寄存器Esp
			vdRestoreEsp();
		}
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillPopRegOpCode(m_bExceptionWriteBytes + 4, pOpType->OpSize, pOpType->OpMnemonic);
	*(m_pbVMBlockCode + 4) = GprGetRegOffset(pOpType->Registers.gpr);

	m_bExceptionWriteBytes += 5;

	m_dwVMCodeLen += 5;
	m_pbVMBlockCode += 5;

	if (GprGetRegOffset(pOpType->Registers.gpr) == VM_CONTEXT_ESP_OFFSET) {
		// 针对真实堆栈寄存器Esp
		vdRestoreEsp();
	}

	return;

}


VOID VMCodeWriteFactory::vdPopMem(OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		if ((GprGetRegOffset(pOpType->Memory.BaseRegister) == VM_CONTEXT_ESP_OFFSET) || (GprGetRegOffset(pOpType->Memory.IndexRegister) == VM_CONTEXT_ESP_OFFSET)) {
			// 针对真实堆栈寄存器Esp
			vdUpdateEsp();
		}
		m_dwVMCodeLen += 21;
		return;
	}
	if ((GprGetRegOffset(pOpType->Memory.BaseRegister) == VM_CONTEXT_ESP_OFFSET) || (GprGetRegOffset(pOpType->Memory.IndexRegister) == VM_CONTEXT_ESP_OFFSET)) {
		// 针对真实堆栈寄存器Esp
		vdUpdateEsp();
	}
	*(DWORD*)(m_pbVMBlockCode) = FillPopMemOpCode(m_bExceptionWriteBytes + 4, pOpType->OpSize);
	FillMemParam(pOpType, m_pbVMBlockCode + 4);

	m_bExceptionWriteBytes += 21;

	m_dwVMCodeLen += 21;
	m_pbVMBlockCode += 21;
	return;

}

VOID VMCodeWriteFactory::BuildVMOpcode(WORD wdVMOpcode){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 4;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillVMOpcode(m_bExceptionWriteBytes + 4, wdVMOpcode);
	
	m_bExceptionWriteBytes += 4;
	
	m_dwVMCodeLen += 4;
	m_pbVMBlockCode += 4;
	return;
}

VOID VMCodeWriteFactory::InsertQwordData(DWORD64 qwData){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 8;
		return;
	}
	*(DWORD64*)(m_pbVMBlockCode) = qwData;

	m_bExceptionWriteBytes += 8;

	m_dwVMCodeLen += 8;
	m_pbVMBlockCode += 8;
	return;
}

VOID VMCodeWriteFactory::InsertDwordData(DWORD dwData) {
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 4;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = dwData;

	m_bExceptionWriteBytes += 4;

	m_dwVMCodeLen += 4;
	m_pbVMBlockCode += 4;
	return;
}

VOID VMCodeWriteFactory::InsertWordData(WORD wdData) {
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 2;
		return;
	}
	*(WORD*)(m_pbVMBlockCode) = wdData;

	m_bExceptionWriteBytes += 2;

	m_dwVMCodeLen += 2;
	m_pbVMBlockCode += 2;
	return;
}

VOID VMCodeWriteFactory::InsertByteData(BYTE bData) {
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 1;
		return;
	}
	*(BYTE*)(m_pbVMBlockCode) = bData;

	m_bExceptionWriteBytes += 1;

	m_dwVMCodeLen += 1;
	m_pbVMBlockCode += 1;
	return;
}

VOID VMCodeWriteFactory::InsertData(LPVOID lpData, DWORD dwSize) {
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += dwSize;
		return;
	}
	RtlCopyMemory(m_pbVMBlockCode, lpData, dwSize);

	m_bExceptionWriteBytes += dwSize;

	m_dwVMCodeLen += dwSize;
	m_pbVMBlockCode += dwSize;
	return;
}

VOID VMCodeWriteFactory::DFillMemParam(OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 17;
		return;
	}

	DWORD bBaseRegOffset = (DWORD)GprGetRegOffsetMem(pOpType->Memory.BaseRegister);
	DWORD bIndexRegOffset = (DWORD)GprGetRegOffsetMem(pOpType->Memory.IndexRegister);
	DWORD dwScale = (DWORD)pOpType->Memory.Scale;
	DWORD dwDisplacement = (DWORD)pOpType->Memory.Displacement;
	BYTE bSegReg = (BYTE)pOpType->SegmentReg;
	if (dwScale == 0) {
		dwScale = 1;
	}
	*(DWORD*)(m_pbVMBlockCode) = bBaseRegOffset;
	*(DWORD*)(m_pbVMBlockCode + 4) = bIndexRegOffset;
	*(DWORD*)(m_pbVMBlockCode + 8) = dwScale;
	*(DWORD*)(m_pbVMBlockCode + 12) = dwDisplacement;
	*(m_pbVMBlockCode + 16) = bSegReg;

	m_bExceptionWriteBytes += 17;

	m_pbVMBlockCode += 17;
	m_dwVMCodeLen += 17;
	return;
}


DWORD VMCodeWriteFactory::JumpOffsetCount(CONST DISASM* conCurrentDisasm, DWORD dwTargetVirtualAddr, DWORD dwCurrentCodeLen) {
	if (m_bOnlyRetuenLen == TRUE) {
		// 防止嵌套调用而导致的堆栈溢出
		return 0x00000000;
	}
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

VOID VMCodeWriteFactory::vdUpdateEsp(){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 4;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillVMOpcode(m_bExceptionWriteBytes + 4, VMD_UPDATEESP);
	m_bExceptionWriteBytes += 4;

	m_dwVMCodeLen += 4;
	m_pbVMBlockCode += 4;


	return;
}

VOID VMCodeWriteFactory::vdRestoreEsp(){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 4;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillVMOpcode(m_bExceptionWriteBytes + 4, VMD_RESTOREESP);
	m_bExceptionWriteBytes += 4;

	m_dwVMCodeLen += 4;
	m_pbVMBlockCode += 4;


	return;
}