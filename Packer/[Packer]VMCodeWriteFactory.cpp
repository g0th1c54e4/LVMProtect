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
	*(DWORD*)(m_pbVMBlockCode) = dwData;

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

	m_pbVMBlockCode += 17;
	m_dwVMCodeLen += 17;
	return;
}