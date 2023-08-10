#include <Windows.h>
#include "[Stub]basic_define.h"

DWORD64 WINAPI GetKernelBase64() {
	DWORD64 qwKernelBase = 0;
	_TEB* pTeb = NtCurrentTeb();
	PDWORD64 pPeb = (PDWORD64) * (PDWORD64)((DWORD64)pTeb + 0x60);
	PDWORD64 pLdr = (PDWORD64) * (PDWORD64)((DWORD64)pPeb + 0x18);
	PDWORD64 pInLoadOrderModuleList = (PDWORD64)((DWORD64)pLdr + 0x10);
	PDWORD64 pModuleExe = (PDWORD64)*pInLoadOrderModuleList;
	PDWORD64 pModuleNtdll = (PDWORD64)*pModuleExe;
	PDWORD64 pModuleKernel32 = (PDWORD64)*pModuleNtdll;
	qwKernelBase = pModuleKernel32[6];
	return qwKernelBase;
}

DWORD WINAPI GetKernelBase32() {
	DWORD dwKernelBase = 0;
	_TEB* pTeb = NtCurrentTeb();
	PDWORD pPeb = (PDWORD) * (PDWORD)((DWORD)pTeb + 0x30);
	PDWORD pLdr = (PDWORD) * (PDWORD)((DWORD)pPeb + 0x0C);
	PDWORD pInLoadOrderModuleList = (PDWORD)((DWORD)pLdr + 0x14);

	PDWORD pModuleExe = (PDWORD)*pInLoadOrderModuleList;
	PDWORD pModuleNtdll = (PDWORD)*pModuleExe;
	PDWORD pModuleKernel32 = (PDWORD)*pModuleNtdll;
	dwKernelBase = *PDWORD((DWORD)pModuleKernel32 + 0x10);
	return dwKernelBase;
}

DWORD WINAPI GetExportFunctionAddress32(LPVOID lpBuffer, LPCSTR lpFunctionName) {
	PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)lpBuffer;
	PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD)lpBuffer + pDos->e_lfanew);
	PIMAGE_EXPORT_DIRECTORY pExport = (PIMAGE_EXPORT_DIRECTORY)((DWORD)lpBuffer + pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);
	DWORD dwNum = pExport->NumberOfFunctions;
	PDWORD pdwName = (PDWORD)(pExport->AddressOfNames + (DWORD)lpBuffer);
	PWORD pwOrder = (PWORD)(pExport->AddressOfNameOrdinals + (DWORD)lpBuffer);
	PDWORD pdwFuncAddr = (PDWORD)(pExport->AddressOfFunctions + (DWORD)lpBuffer);
	for (UINT i = 0; i < dwNum; i++) {
		LPCSTR lpFuncName = (LPCSTR)(pdwName[i] + (DWORD)lpBuffer);
		if (StringCmp(lpFuncName, lpFunctionName) == TRUE) {
			WORD wOrd = pwOrder[i];
			return (DWORD)lpBuffer + pdwFuncAddr[wOrd];
		}
	}
	return 0;
}

DWORD64 WINAPI GetExportFunctionAddress64(LPVOID lpBuffer, LPCSTR lpFunctionName) {
	PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)lpBuffer;
	PIMAGE_NT_HEADERS64 pNt = (PIMAGE_NT_HEADERS64)((DWORD64)lpBuffer + pDos->e_lfanew);
	PIMAGE_EXPORT_DIRECTORY pExport = (PIMAGE_EXPORT_DIRECTORY)((DWORD64)lpBuffer + pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);
	DWORD dwNum = pExport->NumberOfFunctions;
	PDWORD pdwName = (PDWORD)(pExport->AddressOfNames + (DWORD64)lpBuffer);
	PWORD pwOrder = (PWORD)(pExport->AddressOfNameOrdinals + (DWORD64)lpBuffer);
	PDWORD pdwFuncAddr = (PDWORD)(pExport->AddressOfFunctions + (DWORD64)lpBuffer);
	for (UINT i = 0; i < dwNum; i++) {
		LPCSTR lpFuncName = (LPCSTR)(pdwName[i] + (DWORD64)lpBuffer);
		if (StringCmp(lpFuncName, lpFunctionName) == TRUE) {
			WORD wOrd = pwOrder[i];
			return (DWORD64)lpBuffer + pdwFuncAddr[wOrd];
		}
	}
	return 0;
}

BOOL WINAPI StringCmp(LPCSTR lpStr1, LPCSTR lpStr2) {
	if (lpStr1 == NULL || lpStr2 == NULL) {
		return FALSE;
	}
	for (DWORD dwCount = 0; lpStr1[dwCount] != 0 && lpStr2[dwCount] != 0; dwCount++) {
		if (lpStr1[dwCount] != lpStr2[dwCount]) {
			return FALSE;
		}
	}
	return TRUE;
}

LPVOID Memset(LPVOID dst, BYTE value, size_t size) {
	if (dst == NULL || size == 0) {
		return dst;
	}
#ifdef _WIN64
	DWORD64 maxIndex = static_cast<DWORD64>(size);
#else
	DWORD maxIndex = static_cast<DWORD>(size);
#endif
	for (DWORD index = 0; index < maxIndex; index++) {
#ifdef _WIN64
		* ((BYTE*)((DWORD64)dst + index)) = value;
#else
		* ((BYTE*)((DWORD)dst + index)) = value;
#endif
	}
	return dst;
}

WCHAR* WINAPI Wcsstr(CONST WCHAR* wcs1, CONST WCHAR* wcs2) {
	if (wcs1 == NULL || wcs2 == NULL) {
		return NULL;
	}
	WCHAR* cp = (WCHAR*)wcs1;
	WCHAR* s1, * s2;
	if (!*wcs2) {
		return (WCHAR*)wcs1;
	}
	while (*cp) {
		s1 = cp;
		s2 = (WCHAR*)wcs2;
		while (*s1 && *s2 && !(*s1 - *s2)) {
			s1++, s2++;
		}
		if (!*s2) {
			return(cp);
		}
		cp++;
	}
	return(NULL);
}

LPVOID WINAPI Memcpy(LPVOID dst, CONST LPVOID src, size_t size) {
	if (dst == NULL || src == NULL || size <= 0) {
		return dst;
	}
	for (size_t i = 0; i < size; i++) {
#ifdef _WIN64
		* (BYTE*)((DWORD64)dst + i) = *(BYTE*)((DWORD64)src + i);
#else
		* (BYTE*)((DWORD)dst + i) = *(BYTE*)((DWORD)src + i);
#endif
	}
	return dst;
}