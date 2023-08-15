#include "../StubInfo_Public.h"
#include "[Packer]basic_define.h"

VOID GetConfigMessage(LPCWSTR lpKeyName, LPWSTR lpReturnedString) {
	GetPrivateProfileStringW(L"main", lpKeyName, NULL, lpReturnedString, MAX_PATH, L"D:\\LVMProtect\\LVMProtect_Config.ini");
}

BOOL WINAPI CheckSectionTableSpace(LPVOID lpBuffer, UINT uNumOfInsertSection, BOOL bFileType) {
	if (uNumOfInsertSection <= 0) {
		return FALSE;
	}
	PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)lpBuffer;
	if (bFileType == TRUE) {
#ifdef _WIN64
		PIMAGE_NT_HEADERS64 pNt = (PIMAGE_NT_HEADERS64)((DWORD64)lpBuffer + pDos->e_lfanew);
#else
		PIMAGE_NT_HEADERS64 pNt = (PIMAGE_NT_HEADERS64)((DWORD)lpBuffer + pDos->e_lfanew);
#endif
		PIMAGE_SECTION_HEADER pFirstSection = IMAGE_FIRST_SECTION64(pNt);
		DWORD dwSectionTableSize = sizeof(IMAGE_SECTION_HEADER) * (pNt->FileHeader.NumberOfSections + uNumOfInsertSection + 1);
		DWORD dwSectionTableAddr = (DWORD)((DWORD64)pFirstSection - (DWORD64)lpBuffer);
		for (int i = 0; i < pNt->FileHeader.NumberOfSections; i++) {
			if ((dwSectionTableAddr + dwSectionTableSize) >= pFirstSection[i].PointerToRawData && (pFirstSection[i].PointerToRawData != 0 && pFirstSection[i].SizeOfRawData != 0)) {
				return FALSE;
			}
		}
	}
	else {
#ifdef _WIN64
		PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD64)lpBuffer + pDos->e_lfanew);
#else
		PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD)lpBuffer + pDos->e_lfanew);
#endif
		PIMAGE_SECTION_HEADER pFirstSection = IMAGE_FIRST_SECTION32(pNt);
		DWORD dwSectionTableSize = sizeof(IMAGE_SECTION_HEADER) * (pNt->FileHeader.NumberOfSections + uNumOfInsertSection);
		DWORD dwSectionTableAddr = ((DWORD)pFirstSection - (DWORD)lpBuffer);
		for (int i = 0; i < pNt->FileHeader.NumberOfSections; i++) {
			if ((dwSectionTableAddr + dwSectionTableSize) >= pFirstSection[i].PointerToRawData && (pFirstSection[i].PointerToRawData != 0 && pFirstSection[i].SizeOfRawData != 0)) {
				return FALSE;
			}
		}
	}

	return TRUE;
}

DWORD WINAPI RVAToFOA32(PIMAGE_NT_HEADERS32 pNt, DWORD targetRVA) {
	if (targetRVA <= pNt->OptionalHeader.SizeOfHeaders) {
		return targetRVA;
	}
	PIMAGE_SECTION_HEADER pFirstSec = IMAGE_FIRST_SECTION32(pNt);
	for (int i = 0; i < pNt->FileHeader.NumberOfSections; i++) {
		if (targetRVA >= pFirstSec[i].VirtualAddress && targetRVA <= pFirstSec[i].VirtualAddress + pFirstSec[i].SizeOfRawData) {
			DWORD ret = (targetRVA - pFirstSec[i].VirtualAddress) + pFirstSec[i].PointerToRawData;
			return ret;
		}
	}
	return 0;
}

DWORD WINAPI RVAToFOA64(PIMAGE_NT_HEADERS64 pNt, DWORD targetRVA) {
	if (targetRVA <= pNt->OptionalHeader.SizeOfHeaders) {
		return targetRVA;
	}
	PIMAGE_SECTION_HEADER pFirstSec = IMAGE_FIRST_SECTION64(pNt);
	for (int i = 0; i < pNt->FileHeader.NumberOfSections; i++) {
		if (targetRVA >= pFirstSec[i].VirtualAddress && targetRVA <= pFirstSec[i].VirtualAddress + pFirstSec[i].SizeOfRawData) {
			DWORD ret = (targetRVA - pFirstSec[i].VirtualAddress) + pFirstSec[i].PointerToRawData;
			return ret;
		}
	}
	return 0;
}

VOID WINAPI RepairReloc64(PIMAGE_NT_HEADERS64 pNt, LPVOID lpBuffer, DWORD dwOldCodeBase, DWORD64 dwNewImageBase, DWORD dwNewCodeBase, PIMAGE_SECTION_HEADER pSecLimit) {
#ifdef _WIN64
	PIMAGE_BASE_RELOCATION pReloc = (PIMAGE_BASE_RELOCATION)((DWORD64)lpBuffer + RVAToFOA64(pNt, pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress));
#else
	PIMAGE_BASE_RELOCATION pReloc = (PIMAGE_BASE_RELOCATION)((DWORD)lpBuffer + RVAToFOA64(pNt, pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress));
#endif
	if (pReloc->SizeOfBlock == 0 || pReloc->VirtualAddress == 0) {
		return;
	}
	while (pReloc->VirtualAddress != 0 && pReloc->SizeOfBlock != 0) {
		struct TypeOffset {
			WORD offset : 12;
			WORD type : 4;
		};
		TypeOffset* pTypeOffs = (TypeOffset*)(pReloc + 1);
		DWORD dwCount = (pReloc->SizeOfBlock - 8) / 2;
		for (UINT i = 0; i < dwCount; i++) {
			if (pTypeOffs[i].type != 3) {
				continue;
			}
#ifdef _WIN64
			PDWORD64 pdwRepairAddr = (PDWORD64)((DWORD64)lpBuffer + RVAToFOA64(pNt, pReloc->VirtualAddress + pTypeOffs[i].offset));
#else
			PDWORD64 pdwRepairAddr = (PDWORD64)((DWORD)lpBuffer + RVAToFOA64(pNt, pReloc->VirtualAddress + pTypeOffs[i].offset));
#endif

			if (pSecLimit->VirtualAddress <= (pReloc->VirtualAddress + pTypeOffs[i].offset) && (pSecLimit->VirtualAddress + pSecLimit->Misc.VirtualSize) >= (pReloc->VirtualAddress + pTypeOffs[i].offset)) {
				*pdwRepairAddr -= pNt->OptionalHeader.ImageBase;
				*pdwRepairAddr -= dwOldCodeBase;
				*pdwRepairAddr += dwNewImageBase;
				*pdwRepairAddr += dwNewCodeBase;
			}
		}
#ifdef _WIN64
		pReloc = (PIMAGE_BASE_RELOCATION)((DWORD64)pReloc + pReloc->SizeOfBlock);
#else
		pReloc = (PIMAGE_BASE_RELOCATION)((DWORD)pReloc + pReloc->SizeOfBlock);
#endif
	}
}
VOID WINAPI RepairReloc32(PIMAGE_NT_HEADERS32 pNt, LPVOID lpBuffer, DWORD dwOldCodeBase, DWORD dwNewImageBase, DWORD dwNewCodeBase, PIMAGE_SECTION_HEADER pSecLimit) {
#ifdef _WIN64
	PIMAGE_BASE_RELOCATION pReloc = (PIMAGE_BASE_RELOCATION)((DWORD64)lpBuffer + RVAToFOA32(pNt, pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress));
#else
	PIMAGE_BASE_RELOCATION pReloc = (PIMAGE_BASE_RELOCATION)((DWORD)lpBuffer + RVAToFOA32(pNt, pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress));
#endif
	if (pReloc->SizeOfBlock == 0 || pReloc->VirtualAddress == 0) {
		return;
	}
	while (pReloc->VirtualAddress != 0 && pReloc->SizeOfBlock != 0) {
		struct TypeOffset {
			WORD offset : 12;
			WORD type : 4;
		};
		TypeOffset* pTypeOffs = (TypeOffset*)(pReloc + 1);
		DWORD dwCount = (pReloc->SizeOfBlock - 8) / 2;
		for (UINT i = 0; i < dwCount; i++) {
			if (pTypeOffs[i].type != 3) {
				continue;
			}
#ifdef _WIN64
			PDWORD pdwRepairAddr = (PDWORD)((DWORD64)lpBuffer + RVAToFOA32(pNt, pReloc->VirtualAddress + pTypeOffs[i].offset));
#else
			PDWORD pdwRepairAddr = (PDWORD)((DWORD)lpBuffer + RVAToFOA32(pNt, pReloc->VirtualAddress + pTypeOffs[i].offset));
#endif
			if (pSecLimit->VirtualAddress <= (pReloc->VirtualAddress + pTypeOffs[i].offset) && (pSecLimit->VirtualAddress + pSecLimit->Misc.VirtualSize) >= (pReloc->VirtualAddress + pTypeOffs[i].offset)) {
				*pdwRepairAddr -= pNt->OptionalHeader.ImageBase;
				*pdwRepairAddr -= dwOldCodeBase;
				*pdwRepairAddr += dwNewImageBase;
				*pdwRepairAddr += dwNewCodeBase;
			}
		}
#ifdef _WIN64
		pReloc = (PIMAGE_BASE_RELOCATION)((DWORD64)pReloc + pReloc->SizeOfBlock);
#else
		pReloc = (PIMAGE_BASE_RELOCATION)((DWORD)pReloc + pReloc->SizeOfBlock);
#endif
	}
}

VOID WINAPI RemoveStubExportTable32(PIMAGE_NT_HEADERS32 pNtStub, LPVOID lpStubBuffer) {
	if (pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress == 0 || pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size == 0) {
		return;
	}
#ifdef _WIN64
	PIMAGE_EXPORT_DIRECTORY pExport = (PIMAGE_EXPORT_DIRECTORY)((DWORD64)lpStubBuffer + RVAToFOA32(pNtStub, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress));
#else
	PIMAGE_EXPORT_DIRECTORY pExport = (PIMAGE_EXPORT_DIRECTORY)((DWORD)lpStubBuffer + RVAToFOA32(pNtStub, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress));
#endif

	RtlZeroMemory(pExport, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size);
}

VOID WINAPI RemoveStubExportTable64(PIMAGE_NT_HEADERS64 pNtStub, LPVOID lpStubBuffer) {
	if (pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress == 0 || pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size == 0) {
		return;
	}
#ifdef _WIN64
	PIMAGE_EXPORT_DIRECTORY pExport = (PIMAGE_EXPORT_DIRECTORY)((DWORD64)lpStubBuffer + RVAToFOA64(pNtStub, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress));
#else
	PIMAGE_EXPORT_DIRECTORY pExport = (PIMAGE_EXPORT_DIRECTORY)((DWORD)lpStubBuffer + RVAToFOA64(pNtStub, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress));
#endif
	RtlZeroMemory(pExport, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size);
}

VOID WINAPI RemoveStubDebugTable32(PIMAGE_NT_HEADERS32 pNtStub, LPVOID lpStubBuffer) {
	if (pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].VirtualAddress == 0 || pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].Size == 0) {
		return;
	}
#ifdef _WIN64
	PIMAGE_DEBUG_DIRECTORY pDebug = (PIMAGE_DEBUG_DIRECTORY)((DWORD64)lpStubBuffer + RVAToFOA32(pNtStub, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].VirtualAddress));
#else
	PIMAGE_DEBUG_DIRECTORY pDebug = (PIMAGE_DEBUG_DIRECTORY)((DWORD)lpStubBuffer + RVAToFOA32(pNtStub, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].VirtualAddress));
#endif
	DWORD dwDebugDataSize = pDebug->SizeOfData;
#ifdef _WIN64
	RtlZeroMemory((LPVOID)((DWORD64)lpStubBuffer + pDebug->PointerToRawData), dwDebugDataSize);
#else
	RtlZeroMemory((LPVOID)((DWORD)lpStubBuffer + pDebug->PointerToRawData), dwDebugDataSize);
#endif

	RtlZeroMemory(pDebug, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].Size);
}

VOID WINAPI RemoveStubDebugTable64(PIMAGE_NT_HEADERS64 pNtStub, LPVOID lpStubBuffer) {
	if (pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].VirtualAddress == 0 || pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].Size == 0) {
		return;
	}
#ifdef _WIN64
	PIMAGE_DEBUG_DIRECTORY pDebug = (PIMAGE_DEBUG_DIRECTORY)((DWORD64)lpStubBuffer + RVAToFOA64(pNtStub, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].VirtualAddress));
#else
	PIMAGE_DEBUG_DIRECTORY pDebug = (PIMAGE_DEBUG_DIRECTORY)((DWORD)lpStubBuffer + RVAToFOA64(pNtStub, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].VirtualAddress));
#endif
	DWORD dwDebugDataSize = pDebug->SizeOfData;
#ifdef _WIN64
	RtlZeroMemory((LPVOID)((DWORD64)lpStubBuffer + pDebug->PointerToRawData), dwDebugDataSize);
#else
	RtlZeroMemory((LPVOID)((DWORD)lpStubBuffer + pDebug->PointerToRawData), dwDebugDataSize);
#endif
	RtlZeroMemory(pDebug, pNtStub->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].Size);
}

#ifdef _WIN64
DWORD64 WINAPI GetExportFunctionAddress32(PIMAGE_NT_HEADERS32 pNt, LPVOID lpBuffer, LPCSTR lpTargetExportFunctionName, LPDWORD pdwOriginRVA) {
	PIMAGE_EXPORT_DIRECTORY pExport = (PIMAGE_EXPORT_DIRECTORY)((DWORD64)lpBuffer + RVAToFOA32(pNt, pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress));
	DWORD dwNum = pExport->NumberOfFunctions;

	PDWORD pdwName = (PDWORD)(RVAToFOA32(pNt, pExport->AddressOfNames) + (DWORD64)lpBuffer);
	PWORD pwOrder = (PWORD)(RVAToFOA32(pNt, pExport->AddressOfNameOrdinals) + (DWORD64)lpBuffer);
	PDWORD pdwFuncAddr = (PDWORD)(RVAToFOA32(pNt, pExport->AddressOfFunctions) + (DWORD64)lpBuffer);

	for (UINT i = 0; i < dwNum; i++) {
		LPCSTR lpFuncName = (LPCSTR)(RVAToFOA32(pNt, pdwName[i]) + (DWORD64)lpBuffer);
		if (strcmp(lpFuncName, lpTargetExportFunctionName) == 0) {
			WORD wOrd = pwOrder[i];
			if (pdwOriginRVA != NULL) { *pdwOriginRVA = pdwFuncAddr[wOrd]; }
			return (DWORD64)lpBuffer + RVAToFOA32(pNt, pdwFuncAddr[wOrd]);
		}
	}
	return 0;
}

DWORD64 WINAPI GetExportFunctionAddress64(PIMAGE_NT_HEADERS64 pNt, LPVOID lpBuffer, LPCSTR lpTargetExportFunctionName, LPDWORD pdwOriginRVA) {
	PIMAGE_EXPORT_DIRECTORY pExport = (PIMAGE_EXPORT_DIRECTORY)((DWORD64)lpBuffer + RVAToFOA64(pNt, pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress));
	DWORD dwNum = pExport->NumberOfFunctions;
	PDWORD pdwName = (PDWORD)(RVAToFOA64(pNt, pExport->AddressOfNames) + (DWORD64)lpBuffer);
	PWORD pwOrder = (PWORD)(RVAToFOA64(pNt, pExport->AddressOfNameOrdinals) + (DWORD64)lpBuffer);
	PDWORD pdwFuncAddr = (PDWORD)(RVAToFOA64(pNt, pExport->AddressOfFunctions) + (DWORD64)lpBuffer);

	for (UINT i = 0; i < dwNum; i++) {
		LPCSTR lpFuncName = (LPCSTR)(RVAToFOA64(pNt, pdwName[i]) + (DWORD64)lpBuffer);
		if (strcmp(lpFuncName, lpTargetExportFunctionName) == 0) {
			WORD wOrd = pwOrder[i];
			if (pdwOriginRVA != NULL) { *pdwOriginRVA = pdwFuncAddr[wOrd]; }
			return (DWORD64)lpBuffer + RVAToFOA64(pNt, pdwFuncAddr[wOrd]);
		}
	}
	return 0;
		}
#else
DWORD WINAPI GetExportFunctionAddress32(PIMAGE_NT_HEADERS32 pNt, LPVOID lpBuffer, LPCSTR lpTargetExportFunctionName, LPDWORD pdwOriginRVA) {
	PIMAGE_EXPORT_DIRECTORY pExport = (PIMAGE_EXPORT_DIRECTORY)((DWORD)lpBuffer + RVAToFOA32(pNt, pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress));
	DWORD dwNum = pExport->NumberOfFunctions;
	PDWORD pdwName = (PDWORD)(RVAToFOA32(pNt, pExport->AddressOfNames) + (DWORD)lpBuffer);
	PWORD pwOrder = (PWORD)(RVAToFOA32(pNt, pExport->AddressOfNameOrdinals) + (DWORD)lpBuffer);
	PDWORD pdwFuncAddr = (PDWORD)(RVAToFOA32(pNt, pExport->AddressOfFunctions) + (DWORD)lpBuffer);

	for (UINT i = 0; i < dwNum; i++) {
		LPCSTR lpFuncName = (LPCSTR)(RVAToFOA32(pNt, pdwName[i]) + (DWORD)lpBuffer);
		if (strcmp(lpFuncName, lpTargetExportFunctionName) == 0) {
			WORD wOrd = pwOrder[i];
			if (pdwOriginRVA != NULL) { *pdwOriginRVA = pdwFuncAddr[wOrd]; }
			return (DWORD)lpBuffer + RVAToFOA32(pNt, pdwFuncAddr[wOrd]);
		}
		}
	return 0;
	}

DWORD WINAPI GetExportFunctionAddress64(PIMAGE_NT_HEADERS64 pNt, LPVOID lpBuffer, LPCSTR lpTargetExportFunctionName, LPDWORD pdwOriginRVA) {

	PIMAGE_EXPORT_DIRECTORY pExport = (PIMAGE_EXPORT_DIRECTORY)((DWORD)lpBuffer + RVAToFOA64(pNt, pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress));
	DWORD dwNum = pExport->NumberOfFunctions;

	PDWORD pdwName = (PDWORD)(RVAToFOA64(pNt, pExport->AddressOfNames) + (DWORD)lpBuffer);
	PWORD pwOrder = (PWORD)(RVAToFOA64(pNt, pExport->AddressOfNameOrdinals) + (DWORD)lpBuffer);
	PDWORD pdwFuncAddr = (PDWORD)(RVAToFOA64(pNt, pExport->AddressOfFunctions) + (DWORD)lpBuffer);

	for (UINT i = 0; i < dwNum; i++) {
		LPCSTR lpFuncName = (LPCSTR)(RVAToFOA64(pNt, pdwName[i]) + (DWORD)lpBuffer);
		if (strcmp(lpFuncName, lpTargetExportFunctionName) == 0) {
			WORD wOrd = pwOrder[i];
			if (pdwOriginRVA != NULL) { *pdwOriginRVA = pdwFuncAddr[wOrd]; }
			return (DWORD)lpBuffer + RVAToFOA64(pNt, pdwFuncAddr[wOrd]);
		}
	}
	return 0;
}
#endif

PIMAGE_SECTION_HEADER WINAPI GetSectionData32(PIMAGE_NT_HEADERS32 pNt, LPCSTR lpSectionName) {
	PIMAGE_SECTION_HEADER pFirstSection = IMAGE_FIRST_SECTION32(pNt);
	for (int i = 0; i < pNt->FileHeader.NumberOfSections; i++) {
		if (strcmp((LPCSTR)pFirstSection[i].Name, lpSectionName) == 0) {
			return &pFirstSection[i];
		}
	}
	return 0;
}

PIMAGE_SECTION_HEADER WINAPI GetSectionData64(PIMAGE_NT_HEADERS64 pNt, LPCSTR lpSectionName) {
	PIMAGE_SECTION_HEADER pFirstSection = IMAGE_FIRST_SECTION64(pNt);
	for (int i = 0; i < pNt->FileHeader.NumberOfSections; i++) {
		if (strcmp((LPCSTR)pFirstSection[i].Name, lpSectionName) == 0) {
			return &pFirstSection[i];
		}
	}
	return 0;
}

DWORD WINAPI AlignSection(PIMAGE_NT_HEADERS32 pNt, DWORD Value) {
	if (Value / pNt->OptionalHeader.SectionAlignment * pNt->OptionalHeader.SectionAlignment == Value) {
		return Value;
	}
	return ((Value / pNt->OptionalHeader.SectionAlignment) + 1) * pNt->OptionalHeader.SectionAlignment;
}

DWORD WINAPI AlignFile(PIMAGE_NT_HEADERS32 pNt, DWORD Value) {
	if (Value / pNt->OptionalHeader.FileAlignment * pNt->OptionalHeader.FileAlignment == Value) {
		return Value;
	}
	return ((Value / pNt->OptionalHeader.FileAlignment) + 1) * pNt->OptionalHeader.FileAlignment;
}

DWORD WINAPI Align(DWORD dwAlignValue, DWORD Value) {
	if (Value / dwAlignValue * dwAlignValue == Value) {
		return Value;
	}
	return ((Value / dwAlignValue) + 1) * dwAlignValue;
}

DWORD WINAPI FOAToRVA32(PIMAGE_NT_HEADERS32 pNt, DWORD targetFOA) {
	if (targetFOA <= pNt->OptionalHeader.SizeOfHeaders) {
		return targetFOA;
	}
	PIMAGE_SECTION_HEADER pFirstSec = IMAGE_FIRST_SECTION32(pNt);
	for (int i = 0; i < pNt->FileHeader.NumberOfSections; i++) {
		if (targetFOA >= pFirstSec[i].PointerToRawData && targetFOA <= pFirstSec[i].PointerToRawData + pFirstSec[i].SizeOfRawData) {
			DWORD ret = (targetFOA - pFirstSec[i].PointerToRawData) + pFirstSec[i].VirtualAddress;
			return ret;
		}
	}
	return 0;
}

DWORD WINAPI FOAToRVA64(PIMAGE_NT_HEADERS64 pNt, DWORD targetFOA) {
	if (targetFOA <= pNt->OptionalHeader.SizeOfHeaders) {
		return targetFOA;
	}
	PIMAGE_SECTION_HEADER pFirstSec = IMAGE_FIRST_SECTION64(pNt);
	for (int i = 0; i < pNt->FileHeader.NumberOfSections; i++) {
		if (targetFOA >= pFirstSec[i].PointerToRawData && targetFOA <= pFirstSec[i].PointerToRawData + pFirstSec[i].SizeOfRawData) {
			DWORD ret = (targetFOA - pFirstSec[i].PointerToRawData) + pFirstSec[i].VirtualAddress;
			return ret;
		}
	}
	return 0;
}