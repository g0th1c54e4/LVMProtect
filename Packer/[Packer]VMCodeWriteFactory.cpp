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


VOID VMCodeWriteFactory::vdRetn(WORD wdReleaseBytes){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 6;
		return;
	}

	*(DWORD*)(m_pbVMBlockCode) = FillVMOpcode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, VMD_RETN);
	*(WORD*)(m_pbVMBlockCode + 4) = wdReleaseBytes;
	m_bExceptionPushBytes -= 4;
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
	*(DWORD*)(m_pbVMBlockCode) = FillVMOpcode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, VMD_FREE);
	m_bExceptionPushBytes -= 4;
	m_bExceptionWriteBytes += 4;

	m_dwVMCodeLen += 4;
	m_pbVMBlockCode += 4;
	return;
}

VOID VMCodeWriteFactory::vdPushMem(OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 21;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillPushMemOpCode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, pOpType->OpSize);
	FillMemParam(pOpType, m_pbVMBlockCode + 4);

	m_bExceptionPushBytes += GetOpSizeBytes(pOpType->OpSize);
	m_bExceptionWriteBytes += 21;

	m_dwVMCodeLen += 21;
	m_pbVMBlockCode += 21;
	return;
}

VOID VMCodeWriteFactory::vdPushReg(OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 5;
		return;
	}

	*(DWORD*)(m_pbVMBlockCode) = FillPushRegOpCode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, pOpType->OpSize, pOpType->OpMnemonic);
	*(m_pbVMBlockCode + 4) = GprGetRegOffset(pOpType->Registers.gpr);

	m_bExceptionPushBytes += GetOpSizeBytes(pOpType->OpSize);
	m_bExceptionWriteBytes += 5;

	m_dwVMCodeLen += 5;
	m_pbVMBlockCode += 5;
	return;
}

VOID VMCodeWriteFactory::vdPushImm_unsignedImm(DWORD64 dwImmValue, Int32 Opsize){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 8;
		return;
	}

	*(DWORD*)(m_pbVMBlockCode) = FillPushImmOpcode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, Opsize);
	*(DWORD*)(m_pbVMBlockCode + 4) = (DWORD)dwImmValue;

	m_bExceptionPushBytes += GetOpSizeBytes(Opsize);
	m_bExceptionWriteBytes += 8;

	m_dwVMCodeLen += 8;
	m_pbVMBlockCode += 8;
	return;
	
}

VOID VMCodeWriteFactory::vdPushImm_signedImm(DWORD64 dwImmValue, Int32 opImmOpSize, Int32 opDestOpSize){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 8;
		return;
	}

	*(DWORD*)(m_pbVMBlockCode) = FillPushImmOpcode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, opDestOpSize);
	*(DWORD*)(m_pbVMBlockCode + 4) = (DWORD)TransformImmSingleValue(dwImmValue, opImmOpSize, opDestOpSize);

	m_bExceptionPushBytes += GetOpSizeBytes(opImmOpSize);
	m_bExceptionWriteBytes += 8;

	m_dwVMCodeLen += 8;
	m_pbVMBlockCode += 8;
	return;
}

VOID VMCodeWriteFactory::vdPopReg(OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 5;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillPopRegOpCode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, pOpType->OpSize, pOpType->OpMnemonic);
	*(m_pbVMBlockCode + 4) = GprGetRegOffset(pOpType->Registers.gpr);

	m_bExceptionPushBytes -= GetOpSizeBytes(pOpType->OpSize);
	m_bExceptionWriteBytes += 5;

	m_dwVMCodeLen += 5;
	m_pbVMBlockCode += 5;
	return;

}


VOID VMCodeWriteFactory::vdPopMem(OPTYPE* pOpType){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 21;
		return;
	}

	*(DWORD*)(m_pbVMBlockCode) = FillPopMemOpCode(m_bExceptionPushBytes, m_bExceptionWriteBytes + 4, pOpType->OpSize);
	FillMemParam(pOpType, m_pbVMBlockCode + 4);

	m_bExceptionPushBytes -= GetOpSizeBytes(pOpType->OpSize);
	m_bExceptionWriteBytes += 21;

	m_dwVMCodeLen += 21;
	m_pbVMBlockCode += 21;
	return;

}

VOID VMCodeWriteFactory::BuildVMOpcode(BYTE bStackBackTrackBytes, WORD wdVMOpcode){
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 4;
		return;
	}
	*(DWORD*)(m_pbVMBlockCode) = FillVMOpcode(bStackBackTrackBytes, m_bExceptionWriteBytes + 4, wdVMOpcode);
	
	m_bExceptionPushBytes += bStackBackTrackBytes;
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

	m_dwVMCodeLen += 8;
	m_pbVMBlockCode += 8;
	return;
}

VOID VMCodeWriteFactory::InsertDwordData(DWORD dwData) {
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 4;
		return;
	}

	m_dwVMCodeLen += 4;
	m_pbVMBlockCode += 4;
	return;
}

VOID VMCodeWriteFactory::InsertWordData(WORD wdData) {
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 2;
		return;
	}

	m_dwVMCodeLen += 2;
	m_pbVMBlockCode += 2;
	return;
}

VOID VMCodeWriteFactory::InsertByteData(BYTE bData) {
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += 1;
		return;
	}

	m_dwVMCodeLen += 1;
	m_pbVMBlockCode += 1;
	return;
}

VOID VMCodeWriteFactory::InsertData(LPVOID lpData, DWORD dwSize) {
	if (m_bOnlyRetuenLen == TRUE) {
		m_dwVMCodeLen += dwSize;
		return;
	}

	m_dwVMCodeLen += dwSize;
	m_pbVMBlockCode += dwSize;
	return;
}
