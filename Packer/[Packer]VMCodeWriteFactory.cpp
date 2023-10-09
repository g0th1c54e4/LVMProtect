#include "[Packer]VMCodeWriteFactory.h"
#include "[Packer]VMCodeWrite.h"
#include "../VMInstructionSet.h"
#include <Windows.h>


VOID VMCodeWriteFactory::WriteBegin(BYTE* pbVMBlockCode, BOOL bOnlyRetuenLen){
	m_dwVMCodeLen = 0;
	m_pbVMBlockCode = pbVMBlockCode;
	m_bOnlyRetuenLen = bOnlyRetuenLen;
	m_bExceptionPushBytes = 0;
	m_bExceptionWriteBytes = 0;


	return;
}



DWORD VMCodeWriteFactory::WriteEnd(){
	m_pbVMBlockCode = 0;
	m_bOnlyRetuenLen = FALSE;
	m_bExceptionPushBytes = 0;
	m_bExceptionWriteBytes = 0;
	return m_dwVMCodeLen;
}


VOID VMCodeWriteFactory::vdRetn(){



	return ;
}

VOID VMCodeWriteFactory::vdFree(){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 4;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillVMOpcode(m_bExceptionPushBytes, m_bExceptionWriteBytes, VMD_FREE);
	m_bExceptionPushBytes -= 4;
	m_bExceptionWriteBytes += 4;

	m_dwVMCodeLen += 4;
	m_pbVMBlockCode += m_dwVMCodeLen;
	return;
}

VOID VMCodeWriteFactory::vdPushMem(OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 21;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillPushMemOpCode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, pOpType);
	FillMemParam(pOpType, m_pbVMBlockCode + 4);

	m_bExceptionPushBytes += GetOpSizeBytes(pOpType);
	m_bExceptionWriteBytes += 21;

	m_dwVMCodeLen += 21;
	m_pbVMBlockCode += m_dwVMCodeLen;
	return;
}

VOID VMCodeWriteFactory::vdPushReg(OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 5;
		return;
	}

	*(DWORD*)(m_pbVMBlockCode) = FillPushRegOpCode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, pOpType);
	*(m_pbVMBlockCode + 4) = GprGetRegOffset(pOpType->Registers.gpr);

	m_bExceptionPushBytes += GetOpSizeBytes(pOpType);
	m_bExceptionWriteBytes += 5;

	m_dwVMCodeLen += 5;
	m_pbVMBlockCode += m_dwVMCodeLen;
	return;
}

VOID VMCodeWriteFactory::vdPushImm(DISASM* pConDisasm, OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 8;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillPushImmOpcode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, pOpType); 
	*(DWORD*)(m_pbVMBlockCode + 4) = (DWORD)pConDisasm->Instruction.Immediat;

	m_bExceptionPushBytes += GetOpSizeBytes(pOpType);
	m_bExceptionWriteBytes += 8;

	m_dwVMCodeLen += 8;
	m_pbVMBlockCode += m_dwVMCodeLen;
	return;
	
}


VOID VMCodeWriteFactory::vdPopReg(OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 5;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillPopRegOpCode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, pOpType);
	*(m_pbVMBlockCode + 4) = GprGetRegOffset(pOpType->Registers.gpr);

	m_bExceptionPushBytes -= GetOpSizeBytes(pOpType);
	m_bExceptionWriteBytes += 5;

	m_dwVMCodeLen += 5;
	m_pbVMBlockCode += m_dwVMCodeLen;
	return;

}


VOID VMCodeWriteFactory::vdPopMem(OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 21;
		return;
	}

	*(DWORD*)(m_pbVMBlockCode) = FillPopMemOpCode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, pOpType);
	FillMemParam(pOpType, m_pbVMBlockCode + 4);

	m_bExceptionPushBytes -= GetOpSizeBytes(pOpType);
	m_bExceptionWriteBytes += 21;

	m_dwVMCodeLen += 21;
	m_pbVMBlockCode += m_dwVMCodeLen;
	return;

}

VOID VMCodeWriteFactory::BuildVMOpcode(){
	
	return;

}