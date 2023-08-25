#include <iostream>
#include <Windows.h>
#include <imagehlp.h>
#pragma comment(lib,"Imagehlp.lib")
#include "[Packer]basic_define.h"
#include "[Packer]VMCodeWrite.h"
#include "[Packer]VM.h"
#include "../StubInfo_Public.h"
#include "../VMInstructionSet.h"
#include "[Packer]BeaEngine_Asm.h"

using namespace std;

DWORD g_dwStubSize32 = 0;//32位壳程序的文件大小
DWORD g_dwStubSize64 = 0;//64位壳程序的文件大小
LPVOID g_lpStubBuffer32 = 0;//保存32位壳程序的内存地址
LPVOID g_lpStubBuffer64 = 0;//保存64位壳程序的内存地址
DWORD g_dwStubOriginEntryPointOffest32 = 0;//32位壳程序OEP的相对地址
DWORD g_dwStubOriginEntryPointOffest64 = 0;//64位壳程序OEP的相对地址

BOOL IsLoad32StubFile = FALSE;
BOOL IsLoad64StubFile = FALSE;

BOOL WINAPI Load32StubFile(WCHAR* szStubFilePath, HANDLE* hFile);
BOOL WINAPI Load64StubFile(WCHAR* szStubFilePath, HANDLE* hFile);
BOOL WINAPI PrePacker(LPCSTR lpFilePath);//预加壳处理
BOOL WINAPI Apply32bitPacker(HANDLE hFile, DWORD& dwFileSize, DWORD dwFileAlignValue, LPCSTR lpFilePath);
BOOL WINAPI Apply64bitPacker(HANDLE hFile, DWORD& dwFileSize, DWORD dwFileAlignValue, LPCSTR lpFilePath);

int __cdecl main() {
	cout << "*        ___________________________________        *" << endl;
	cout << "*        |                                 |        *" << endl;
	cout << "*        |      欢迎使用 LVMProtect        |        *" << endl;
	cout << "*        |      Version: [Beta  1.0.0]     |        *" << endl;
	cout << "*        |_________________________________|        *" << endl;
	cout << "* By LingMo\n* QQ:909656889\n  2023-08-10" << endl;
	cout << "* 在此特别感谢[小曾 QQ255788439]，[ChatGPT]以及[CSDN,看雪及吾爱等论坛各大VM技术文章]的帮助能够协助我编写此VM加壳器" << endl;
	//cout << "* 请注意:需要加壳的程序不能有除了LVMP标志外的其他VM标志，否则内存搜索会崩溃." << endl;
	cout << "* 目前仅可以对32位的exe文件进行VM虚拟化.(还没写重定位修复和64位程序的处理)" << endl;
	cout << "___________________________________________________________________________________________" << endl << endl;
	/* 首先进行壳程序的加载 */
	WCHAR szStub32Path[MAX_PATH] = { 0 };//32位壳程序的文件路径
	WCHAR szStub64Path[MAX_PATH] = { 0 };//64位壳程序的文件路径
	GetConfigMessage(L"bin_filepath_32", szStub32Path);
	GetConfigMessage(L"bin_filepath_64", szStub64Path);

	cout << "[#]正在加载壳程序中......" << endl;
	HANDLE hFile32 = 0, hFile64 = 0;
	IsLoad32StubFile = Load32StubFile(szStub32Path, &hFile32);
	IsLoad64StubFile = Load64StubFile(szStub64Path, &hFile64);
	cout << endl;

	cout << "[*]请输入需要加壳的程序的路径: C:\\Users\\LingMo\\Desktop\\LMStub\\LVMProtect\\tmp.exe";
	//CHAR szTargetFilePath[MAX_PATH] = { 0 };
	CHAR szTargetFilePath[MAX_PATH] = "C:\\Users\\LingMo\\Desktop\\LMStub\\LVMProtect\\tmp.exe";
	//cin >> szTargetFilePath;
	cout << hex << uppercase << endl;
	if (PrePacker(szTargetFilePath)) {
		cout << endl << "[+]程序加壳成功。" << endl;
	}
	else {
		cout << endl << "[-]程序加壳失败。" << endl;
	}
	
	HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer64);
	HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer32);
	CloseHandle(hFile64);
	CloseHandle(hFile32);

	return 0;
}

BOOL WINAPI Load32StubFile(WCHAR* szStubFilePath, HANDLE* hFile) {
	DWORD dwNumOfBytesToRead = 0;
	HANDLE hFile32 = CreateFileW(szStubFilePath, GENERIC_READ | GENERIC_WRITE, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile32 == INVALID_HANDLE_VALUE) {
		cout << "[-]无法打开32位壳程序。" << endl;
		return FALSE;
	}
	*hFile = hFile32;
	g_dwStubSize32 = GetFileSize(hFile32, NULL);
	if (g_dwStubSize32 <= 0) {
		cout << "[-]32位壳程序大小错误。" << endl;
		CloseHandle(hFile32);
		return FALSE;
	}
	g_lpStubBuffer32 = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, g_dwStubSize32);
	if (g_lpStubBuffer32 == NULL) {
		cout << "[-]无法申请内存地址以保存32位壳程序。" << endl;
		CloseHandle(hFile32);
		return FALSE;
	}
	if (!ReadFile(hFile32, g_lpStubBuffer32, g_dwStubSize32, &dwNumOfBytesToRead, NULL) || dwNumOfBytesToRead != g_dwStubSize32) {
		cout << "[-]无法读取32位壳程序。" << endl;
		HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer32);
		CloseHandle(hFile32);
		return FALSE;
	}
	cout << "[+]已成功加载32位壳程序。" << endl;
	return TRUE;
}

BOOL WINAPI Load64StubFile(WCHAR* szStubFilePath, HANDLE* hFile) {
	DWORD dwNumOfBytesToRead = 0;
	HANDLE hFile64 = CreateFileW(szStubFilePath, GENERIC_READ | GENERIC_WRITE, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile64 == INVALID_HANDLE_VALUE) {
		cout << "[-]无法打开64位壳程序。" << endl;
		return FALSE;
	}
	*hFile = hFile64;
	g_dwStubSize64 = GetFileSize(hFile64, NULL);
	if (g_dwStubSize64 <= 0) {
		cout << "[-]64位壳程序大小错误。" << endl;
		CloseHandle(hFile64);
		return FALSE;
	}
	g_lpStubBuffer64 = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, g_dwStubSize64);
	if (g_lpStubBuffer64 == NULL) {
		cout << "[-]无法申请内存地址以保存64位壳程序。" << endl;
		CloseHandle(hFile64);
		return FALSE;
	}
	if (!ReadFile(hFile64, g_lpStubBuffer64, g_dwStubSize64, &dwNumOfBytesToRead, NULL) || dwNumOfBytesToRead != g_dwStubSize64) {
		cout << "[-]无法读取64位壳程序。" << endl;
		HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer64);
		CloseHandle(hFile64);
		return FALSE;
	}
	cout << "[+]已成功加载64位壳程序。" << endl;
	return TRUE;
}

BOOL WINAPI PrePacker(LPCSTR lpFilePath) {
	HANDLE hFile = CreateFileA(lpFilePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE) {
		return FALSE;
	}
	cout << "[+]创建文件句柄: 0x" << hFile << endl;
	DWORD dwNumOfRead = 0;
	DWORD dwLargeInt = 0;
	DWORD dwFileSize = GetFileSize(hFile, &dwLargeInt);//即将加壳的文件的文件大小
	if (dwFileSize <= 0 || dwLargeInt != 0) {
		cout << "[-]欲加壳的程序大小错误或程序大小过大。" << endl;
		CloseHandle(hFile);
		return FALSE;
	}
	cout << "[+]文件大小: 0x" << dwFileSize << endl;
	DWORD dwFileAlignValue = 0;//即将加壳的文件的文件对齐值
	BOOL bFileType = FALSE;//默认为32位程序。FALSE代表文件为32位程序，TRUE代表文件为64位程序

	{//------------------------------------------
		LPVOID lpBuffer = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, dwFileSize);
		if (lpBuffer == NULL) {
			cout << "[-]申请用于保存文件的内存时失败。" << endl;
			CloseHandle(hFile);
			return FALSE;
		}
		if (ReadFile(hFile, lpBuffer, dwFileSize, &dwNumOfRead, NULL) == FALSE) {
			cout << "[-]读取文件失败。" << endl;
			HeapFree(GetProcessHeap(), NULL, lpBuffer);
			CloseHandle(hFile);
			return FALSE;
		}
		PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)lpBuffer;
#ifdef _WIN64
		PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD64)lpBuffer + pDos->e_lfanew);
#else
		PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD)lpBuffer + pDos->e_lfanew);
#endif
		if (pDos->e_magic != IMAGE_DOS_SIGNATURE || pNt->Signature != IMAGE_NT_SIGNATURE) {
			//判断程序是否为合法的PE程序
			cout << "[-]这不是合法的PE程序。" << endl;
			HeapFree(GetProcessHeap(), NULL, lpBuffer);
			CloseHandle(hFile);
			return FALSE;
		}
		if ((pNt->FileHeader.Characteristics & IMAGE_FILE_32BIT_MACHINE) == 0) {
			bFileType = TRUE;  //更正为64位程序
		}
		if (CheckSectionTableSpace(lpBuffer, 1, bFileType) == FALSE) {
			//判断程序是否有足够的空间以插入新的区块项
			cout << "[-]没有足够的空间插入新的区块项。" << endl;
			HeapFree(GetProcessHeap(), NULL, lpBuffer);
			CloseHandle(hFile);
			return FALSE;
		}
		//GetAllVMBlockSize32((DWORD64)lpBuffer, (DWORD64)lpBuffer, (DWORD64)lpBuffer + dwFileSize, bFileType, g_dwAllVMBlockSize);
		if (((pNt->FileHeader.Characteristics & IMAGE_FILE_DLL) == 0) && (bFileType == FALSE)) {
			cout << "[+]预处理VM代码中......" << endl;
			PIMAGE_SECTION_HEADER pFirstSection = IMAGE_FIRST_SECTION32(pNt);
			for (int i = 0; i < pNt->FileHeader.NumberOfSections; i++) {
				if ((pFirstSection[i].Characteristics & IMAGE_SCN_CNT_CODE) != 0) {
					GetAllVMBlockSize32_Function((DWORD64)lpBuffer + pFirstSection[i].PointerToRawData, pFirstSection[i].SizeOfRawData, (DWORD64)lpBuffer, pNt, (DWORD64)lpBuffer + (DWORD64)pFirstSection[i].SizeOfRawData, bFileType, g_dwAllVMBlockSize);
				}
			}
			cout << "[+]预处理VM代码完成" << endl;
		}

		dwFileAlignValue = pNt->OptionalHeader.FileAlignment;
		HeapFree(GetProcessHeap(), NULL, lpBuffer);
	}//------------------------------------------
	
	

	if (bFileType == TRUE) {
		//开始进行64位程序的加壳操作
		cout << "[+]该程序为64位程序。" << endl;
		if (IsLoad64StubFile == TRUE) {
			g_dwStubOriginEntryPointOffest64 = GetStubOriginEntryPointOffest64();
			if (Apply64bitPacker(hFile, dwFileSize, dwFileAlignValue, lpFilePath) == FALSE) {
				CloseHandle(hFile);
				return FALSE;
			}
		}
		else {
			cout << "[-]未加载64位壳程序。" << endl;
			CloseHandle(hFile);
			return FALSE;
		}
	}
	if (bFileType == FALSE) {
		//开始进行32位程序的加壳操作
		cout << "[+]该程序为32位程序。" << endl;
		if (IsLoad32StubFile == TRUE) {
			g_dwStubOriginEntryPointOffest32 = GetStubOriginEntryPointOffest32();
			if (Apply32bitPacker(hFile, dwFileSize, dwFileAlignValue, lpFilePath) == FALSE) {
				CloseHandle(hFile);
				return FALSE;
			}
		}
		else {
			cout << "[-]未加载32位壳程序。" << endl;
			CloseHandle(hFile);
			return FALSE;
		}
	}

	CloseHandle(hFile);
	return TRUE;
}

BOOL WINAPI Apply32bitPacker(HANDLE hFile, DWORD& dwFileSize, DWORD dwFileAlignValue, LPCSTR lpFilePath) {
	cout << endl << "[#]进入32位加壳处理函数。" << endl;
	LPVOID lpStubBuffer = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, g_dwStubSize32);
	if (lpStubBuffer == NULL) { return FALSE; }
	RtlCopyMemory(lpStubBuffer, g_lpStubBuffer32, g_dwStubSize32);
	PIMAGE_DOS_HEADER pDosStub = (PIMAGE_DOS_HEADER)lpStubBuffer;
#ifdef _WIN64
	PIMAGE_NT_HEADERS32 pNtStub = (PIMAGE_NT_HEADERS32)((DWORD64)lpStubBuffer + pDosStub->e_lfanew);
#else
	PIMAGE_NT_HEADERS32 pNtStub = (PIMAGE_NT_HEADERS32)((DWORD)lpStubBuffer + pDosStub->e_lfanew);
#endif
	PIMAGE_SECTION_HEADER pSecText = GetSectionData32(pNtStub, ".text");//壳程序的代码区块头
	if (pSecText == 0) {
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return FALSE;
	}
	PIMAGE_SECTION_HEADER pSecReloc = GetSectionData32(pNtStub, ".reloc");//壳程序的重定位区块头
	DWORD NewSectionSize = pSecText->Misc.VirtualSize;//壳[代码]区块的大小
	cout << "[+]壳程序的代码区块[.text]的大小为: 0x" << NewSectionSize << endl;
	DWORD dwFillZeroMemorySize = Align(dwFileAlignValue, NewSectionSize) - NewSectionSize;
	DWORD dwFileZeroMemorySizeForVMBlock = Align(dwFileAlignValue, g_dwAllVMBlockSize) - g_dwAllVMBlockSize;

	//填充的内存大小
	LPVOID lpBuffer = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, dwFileSize + NewSectionSize + dwFillZeroMemorySize + g_dwAllVMBlockSize + dwFileZeroMemorySizeForVMBlock);

	if (lpBuffer == 0) {
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return FALSE;
	}
	DWORD dwNumOfRead = 0;
	SetFilePointer(hFile, NULL, NULL, FILE_BEGIN);
	if (ReadFile(hFile, lpBuffer, dwFileSize, &dwNumOfRead, NULL) == FALSE) {
		cout << "[-]读取文件失败。" << endl;
		HeapFree(GetProcessHeap(), NULL, lpBuffer);
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return FALSE;
	}

	//--------------------------------------------------------------------------
	PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)lpBuffer;
#ifdef _WIN64
	PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD64)lpBuffer + pDos->e_lfanew);
#else
	PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD)lpBuffer + pDos->e_lfanew);
#endif
	if (pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR].VirtualAddress != 0) {
		//判断是否为.net程序，是.net程序则不进行加壳操作
		cout << "[-]此程序为.net程序。" << endl;
		HeapFree(GetProcessHeap(), NULL, lpBuffer);
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return FALSE;
	}
	if (pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_SECURITY].VirtualAddress != 0) {
		//判断是否有数字签名
		cout << "[!]此程序携带有数字签名，已忽略并继续进行加壳处理(加壳完成后数字签名将无效)。" << endl;
		//HeapFree(GetProcessHeap(), NULL, lpBuffer);
		//HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		//return FALSE;
	}
	//关闭动态基址
	if ((pNt->OptionalHeader.DllCharacteristics & IMAGE_DLLCHARACTERISTICS_NX_COMPAT) != 0) {
		pNt->OptionalHeader.DllCharacteristics ^= IMAGE_DLLCHARACTERISTICS_NX_COMPAT;
		cout << "[+]已关闭NX保护。" << endl;
	}
	if ((pNt->OptionalHeader.DllCharacteristics & IMAGE_DLLCHARACTERISTICS_DYNAMIC_BASE) != 0) {
		pNt->OptionalHeader.DllCharacteristics ^= IMAGE_DLLCHARACTERISTICS_DYNAMIC_BASE;
		cout << "[+]已关闭动态基址。" << endl;
	}
	PIMAGE_SECTION_HEADER pSection = IMAGE_FIRST_SECTION32(pNt);
	memset(&pSection[pNt->FileHeader.NumberOfSections + 1], 0, sizeof(IMAGE_SECTION_HEADER));
	PIMAGE_SECTION_HEADER pNewSec = &pSection[pNt->FileHeader.NumberOfSections];
	PIMAGE_SECTION_HEADER pLastSec = &pSection[pNt->FileHeader.NumberOfSections - 1];

	IMAGE_SECTION_HEADER newSec = { 0 };
	//CONST BYTE pSecName[8] = SECTION_NAME_32;
	//BYTE pSecName[8] = { 0 };
	BYTE pSecName[] = ".lvmp0";
	//cout << "[*]请输入你的区块名(限定最多8个字节)(例如\".LVMP\"): .LVMP";
	//cin >> pSecName;

	cout << "[+]当前壳的区块名已设置为: " << pSecName << endl;
	RtlCopyMemory(&newSec.Name, pSecName, sizeof(pSecName));

	newSec.Characteristics = IMAGE_SCN_CNT_CODE | IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_READ | IMAGE_SCN_MEM_WRITE | IMAGE_SCN_CNT_INITIALIZED_DATA;
	cout << "[+]新区块的Characteristics: 0x" << newSec.Characteristics << endl;
	newSec.VirtualAddress = AlignSection(pNt, pLastSec->VirtualAddress + pLastSec->Misc.VirtualSize);
	cout << "[+]新区块的VirtualAddress: 0x" << newSec.VirtualAddress << endl;
	newSec.Misc.VirtualSize = NewSectionSize + dwFillZeroMemorySize + g_dwAllVMBlockSize;
	cout << "[+]新区块的Misc.VirtualSize: 0x" << newSec.Misc.VirtualSize << endl;
	newSec.PointerToRawData = AlignFile(pNt, pLastSec->PointerToRawData + pLastSec->SizeOfRawData);
	cout << "[+]新区块的PointerToRawData: 0x" << newSec.PointerToRawData << endl;
	newSec.SizeOfRawData = AlignFile(pNt, NewSectionSize + dwFillZeroMemorySize + g_dwAllVMBlockSize);
	cout << "[+]新区块的SizeOfRawData: 0x" << newSec.SizeOfRawData << endl;
	RtlCopyMemory(pNewSec, &newSec, sizeof(IMAGE_SECTION_HEADER));

	SHARE_INFO stub = { 0 };
	stub.OriginEntryPoint32 = pNt->OptionalHeader.ImageBase + pNt->OptionalHeader.AddressOfEntryPoint;
	stub.StubOriginEntryPointOffest = g_dwStubOriginEntryPointOffest32;
	RtlCopyMemory((LPVOID)GetExportFunctionAddress32(pNtStub, lpStubBuffer, SHARE_INFO_NAME, NULL), &stub, sizeof(SHARE_INFO));

	pNt->FileHeader.NumberOfSections++;
	cout << "[+]当前区块数为: 0x" << pNt->FileHeader.NumberOfSections << endl;
	pNt->OptionalHeader.SizeOfImage = pNewSec->VirtualAddress + AlignSection(pNt, pNewSec->SizeOfRawData);
	cout << "[+]SizeOfImage已修改为: 0x" << pNt->OptionalHeader.SizeOfImage << endl;
	if (pSecReloc != 0) {
		RepairReloc32(pNtStub, lpStubBuffer, pSecText->VirtualAddress, pNt->OptionalHeader.ImageBase, pNewSec->VirtualAddress, pSecText);
		cout << "[+]已完成重定位修复。" << endl;
	}

	if ((pNt->FileHeader.Characteristics & IMAGE_FILE_DLL) == 0) {
		//处理VMBlock ----------------------------------------------------------------------
		cout << endl << "###########################################" << endl;
		cout << "[+]开始处理VM代码。" << endl << endl;
		DWORD64 lpVMBlockAreaBuffer = (DWORD64)lpBuffer + pNewSec->PointerToRawData + NewSectionSize + dwFillZeroMemorySize;//VMBlock在的拓展区块的地址
		DWORD dwVMBlockAreaBufferRVA = pNewSec->VirtualAddress + NewSectionSize + dwFillZeroMemorySize;
		memset((LPVOID)lpVMBlockAreaBuffer, 0xFF, g_dwAllVMBlockSize + dwFileZeroMemorySizeForVMBlock);
		DWORD dwVMStartFuncAddr = 0;
		GetExportFunctionAddress32(pNtStub, (LPVOID)lpStubBuffer, "VMEntry", &dwVMStartFuncAddr);
		dwVMStartFuncAddr = dwVMStartFuncAddr - pSecText->VirtualAddress + pNewSec->VirtualAddress + pNt->OptionalHeader.ImageBase;
		//SetVMBlock32((DWORD64)lpBuffer, (DWORD64)lpBuffer, pNt, (DWORD64)lpBuffer + (DWORD64)dwFileSize, dwVMStartFuncAddr, lpVMBlockAreaBuffer, FALSE, dwVMBlockAreaBufferRVA);
		PIMAGE_SECTION_HEADER pFirstSection = IMAGE_FIRST_SECTION32(pNt);
		DWORD dwVMBlockNum = 0;
		for (int i = 0; i < pNt->FileHeader.NumberOfSections; i++) {
			if ((pFirstSection[i].Characteristics & IMAGE_SCN_CNT_CODE) != 0) {
				LVMProtect_Function(((DWORD64)lpBuffer + pFirstSection[i].PointerToRawData), pFirstSection[i].SizeOfRawData, (DWORD64)lpBuffer, pNt, (DWORD64)lpBuffer + (DWORD64)pFirstSection[i].SizeOfRawData, dwVMStartFuncAddr, lpVMBlockAreaBuffer, FALSE, dwVMBlockAreaBufferRVA, dwVMBlockNum);
			}
		}
		cout << "[#]总计处理了VMBlock共 " << dec << dwVMBlockNum << hex << " 块。" << endl;
		cout << "[#]所有VMBlock虚拟化后的总计大小为: 0x" << g_dwAllVMBlockSize << " Bytes" << endl;

		cout << "[+]处理VM代码完成。" << endl;
		cout << "###########################################" << endl << endl;
		//处理VMBlock ----------------------------------------------------------------------
	}
	else {
		cout << endl << "[-]暂时仅支持对32位EXE文件进行VM虚拟化。" << endl << endl;
	}
	
	RemoveStubExportTable32(pNtStub, lpStubBuffer);
	RemoveStubDebugTable32(pNtStub, lpStubBuffer);
	cout << "[+]已移除残留的导出表及调试表的信息。" << endl;
#ifdef _WIN64
	RtlCopyMemory((LPVOID)((DWORD64)lpBuffer + pNewSec->PointerToRawData), (LPVOID)((DWORD64)lpStubBuffer + RVAToFOA32(pNtStub, (DWORD)pSecText->VirtualAddress)), NewSectionSize);
#else
	RtlCopyMemory((LPVOID)((DWORD)lpBuffer + pNewSec->PointerToRawData), (LPVOID)((DWORD)lpStubBuffer + RVAToFOA32(pNtStub, (DWORD)pSecText->VirtualAddress)), NewSectionSize);
#endif

	pNt->OptionalHeader.AddressOfEntryPoint = pNewSec->VirtualAddress + stub.StubOriginEntryPointOffest;
	cout << "[+]新的程序入口点为: 0x" << pNt->OptionalHeader.AddressOfEntryPoint << endl;

	dwFileSize = dwFileSize + NewSectionSize + dwFillZeroMemorySize + g_dwAllVMBlockSize + dwFileZeroMemorySizeForVMBlock;
	if (pNt->OptionalHeader.CheckSum != 0) {
		DWORD dwHeaderSum = 0;
		DWORD dwCheckSum = 0;
		//通过调用CheckSumMappedFile来获取新计算的CheckSum
		CheckSumMappedFile(lpBuffer, dwFileSize, &dwHeaderSum, &dwCheckSum);
		pNt->OptionalHeader.CheckSum = dwCheckSum;
		cout << "[+]已更新CheckSum: 0x" << dwCheckSum << endl;
	}
	//--------------------------------------------------------------------------

	SetFilePointer(hFile, NULL, NULL, FILE_BEGIN);
	if (WriteFile(hFile, lpBuffer, dwFileSize, &dwNumOfRead, NULL) == FALSE) {
		cout << "[-]程序写入失败。" << endl;
		HeapFree(GetProcessHeap(), NULL, lpBuffer);
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return FALSE;
	}
	HeapFree(GetProcessHeap(), NULL, lpBuffer);
	HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
	return TRUE;
}

BOOL WINAPI Apply64bitPacker(HANDLE hFile, DWORD& dwFileSize, DWORD dwFileAlignValue, LPCSTR lpFilePath) {
	cout << endl << "[#]进入64位加壳处理函数。" << endl;
	LPVOID lpStubBuffer = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, g_dwStubSize64);
	if (lpStubBuffer == NULL) { return FALSE; }
	RtlCopyMemory(lpStubBuffer, g_lpStubBuffer64, g_dwStubSize64);
	PIMAGE_DOS_HEADER pDosStub = (PIMAGE_DOS_HEADER)lpStubBuffer;
#ifdef _WIN64
	PIMAGE_NT_HEADERS64 pNtStub = (PIMAGE_NT_HEADERS64)((DWORD64)lpStubBuffer + pDosStub->e_lfanew);
#else
	PIMAGE_NT_HEADERS64 pNtStub = (PIMAGE_NT_HEADERS64)((DWORD)lpStubBuffer + pDosStub->e_lfanew);
#endif
	PIMAGE_SECTION_HEADER pSecText = GetSectionData64(pNtStub, ".text");//壳程序的代码区块头
	if (pSecText == 0) {
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return FALSE;
	}
	PIMAGE_SECTION_HEADER pSecReloc = GetSectionData64(pNtStub, ".reloc");//壳程序的重定位区块头
	DWORD NewSectionSize = pSecText->Misc.VirtualSize;//壳[代码]区块的大小
	cout << "[+]壳程序的代码区块[.text]的大小为: 0x" << NewSectionSize << endl;
	DWORD dwFillZeroMemorySize = Align(dwFileAlignValue, NewSectionSize) - NewSectionSize;
	//填充的内存大小
	LPVOID lpBuffer = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, dwFileSize + NewSectionSize + dwFillZeroMemorySize);
	if (lpBuffer == 0) {
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return FALSE;
	}
	DWORD dwNumOfRead = 0;
	SetFilePointer(hFile, NULL, NULL, FILE_BEGIN);
	if (ReadFile(hFile, lpBuffer, dwFileSize, &dwNumOfRead, NULL) == FALSE) {
		cout << "[-]读取文件失败。" << endl;
		HeapFree(GetProcessHeap(), NULL, lpBuffer);
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return FALSE;
	}

	//--------------------------------------------------------------------------
	PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)lpBuffer;
#ifdef _WIN64
	PIMAGE_NT_HEADERS64 pNt = (PIMAGE_NT_HEADERS64)((DWORD64)lpBuffer + pDos->e_lfanew);
#else
	PIMAGE_NT_HEADERS64 pNt = (PIMAGE_NT_HEADERS64)((DWORD)lpBuffer + pDos->e_lfanew);
#endif
	if (pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR].VirtualAddress != 0) {
		//判断是否为.net程序
		cout << "[-]此程序为.net程序。" << endl;
		HeapFree(GetProcessHeap(), NULL, lpBuffer);
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return FALSE;
	}
	if (pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_SECURITY].VirtualAddress != 0) {
		//判断是否有数字签名
		cout << "[!]此程序携带有数字签名，已忽略并继续进行加壳处理(加壳完成后数字签名将无效)。" << endl;
		//HeapFree(GetProcessHeap(), NULL, lpBuffer);
		//HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		//return FALSE;
	}
	//关闭动态基址
	if ((pNt->OptionalHeader.DllCharacteristics & IMAGE_DLLCHARACTERISTICS_NX_COMPAT) != 0) {
		pNt->OptionalHeader.DllCharacteristics ^= IMAGE_DLLCHARACTERISTICS_NX_COMPAT;
		cout << "[+]已关闭NX保护。" << endl;
	}
	if ((pNt->OptionalHeader.DllCharacteristics & IMAGE_DLLCHARACTERISTICS_DYNAMIC_BASE) != 0) {
		pNt->OptionalHeader.DllCharacteristics ^= IMAGE_DLLCHARACTERISTICS_DYNAMIC_BASE;
		cout << "[+]已关闭动态基址。" << endl;
	}
	PIMAGE_SECTION_HEADER pSection = IMAGE_FIRST_SECTION64(pNt);
	memset(&pSection[pNt->FileHeader.NumberOfSections + 1], 0, sizeof(IMAGE_SECTION_HEADER));
	PIMAGE_SECTION_HEADER pNewSec = &pSection[pNt->FileHeader.NumberOfSections];
	PIMAGE_SECTION_HEADER pLastSec = &pSection[pNt->FileHeader.NumberOfSections - 1];

	IMAGE_SECTION_HEADER newSec = { 0 };
	//CONST BYTE pSecName[8] = SECTION_NAME_64;
	BYTE pSecName[8] = { 0 };
	cout << "[*]请输入你的区块名(限定最多8个字节)(例如\".LMStub\"): ";
	cin >> pSecName;

	cout << "[+]当前壳的区块名已设置为: " << pSecName << endl;
	RtlCopyMemory(&newSec.Name, pSecName, sizeof(pSecName));

	newSec.Characteristics = IMAGE_SCN_CNT_CODE | IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_READ | IMAGE_SCN_MEM_WRITE | IMAGE_SCN_CNT_INITIALIZED_DATA;
	cout << "[+]新区块的Characteristics: 0x" << newSec.Characteristics << endl;
	newSec.VirtualAddress = AlignSection((PIMAGE_NT_HEADERS32)pNt, pLastSec->VirtualAddress + pLastSec->Misc.VirtualSize);
	cout << "[+]新区块的VirtualAddress: 0x" << newSec.VirtualAddress << endl;
	newSec.Misc.VirtualSize = NewSectionSize;
	cout << "[+]新区块的Misc.VirtualSize: 0x" << newSec.Misc.VirtualSize << endl;
	newSec.PointerToRawData = AlignFile((PIMAGE_NT_HEADERS32)pNt, pLastSec->PointerToRawData + pLastSec->SizeOfRawData);
	cout << "[+]新区块的PointerToRawData: 0x" << newSec.PointerToRawData << endl;
	newSec.SizeOfRawData = AlignFile((PIMAGE_NT_HEADERS32)pNt, NewSectionSize);
	cout << "[+]新区块的SizeOfRawData: 0x" << newSec.SizeOfRawData << endl;
	RtlCopyMemory(pNewSec, &newSec, sizeof(IMAGE_SECTION_HEADER));

	SHARE_INFO stub = { 0 };
	memset(&stub, 0, sizeof(SHARE_INFO));
	stub.OriginEntryPoint64 = pNt->OptionalHeader.ImageBase + pNt->OptionalHeader.AddressOfEntryPoint;
	stub.StubOriginEntryPointOffest = g_dwStubOriginEntryPointOffest64;
	RtlCopyMemory((LPVOID)GetExportFunctionAddress64(pNtStub, lpStubBuffer, SHARE_INFO_NAME, NULL), &stub, sizeof(SHARE_INFO));

	pNt->FileHeader.NumberOfSections++;
	cout << "[+]当前区块数为: 0x" << pNt->FileHeader.NumberOfSections << endl;
	pNt->OptionalHeader.SizeOfImage = pNewSec->VirtualAddress + AlignSection((PIMAGE_NT_HEADERS32)pNt, pNewSec->SizeOfRawData);
	cout << "[+]SizeOfImage已修改为: 0x" << pNt->OptionalHeader.SizeOfImage << endl;
	if (pSecReloc != 0) {
		RepairReloc64(pNtStub, lpStubBuffer, pSecText->VirtualAddress, pNt->OptionalHeader.ImageBase, pNewSec->VirtualAddress, pSecText);
		cout << "[+]已完成重定位修复。" << endl;
	}
	RemoveStubExportTable64(pNtStub, lpStubBuffer);//移除壳程序的导出表
	RemoveStubDebugTable64(pNtStub, lpStubBuffer);//移除壳程序的调试表
	cout << "[+]已移除残留的导出表及调试表的信息。" << endl;
#ifdef _WIN64
	RtlCopyMemory((LPVOID)((DWORD64)lpBuffer + pNewSec->PointerToRawData), (LPVOID)((DWORD64)lpStubBuffer + RVAToFOA64(pNtStub, (DWORD)pSecText->VirtualAddress)), NewSectionSize);
#else
	RtlCopyMemory((LPVOID)((DWORD)lpBuffer + pNewSec->PointerToRawData), (LPVOID)((DWORD)lpStubBuffer + RVAToFOA64(pNtStub, (DWORD)pSecText->VirtualAddress)), NewSectionSize);
#endif

	pNt->OptionalHeader.AddressOfEntryPoint = pNewSec->VirtualAddress + stub.StubOriginEntryPointOffest;
	cout << "[+]新的程序入口点为: 0x" << pNt->OptionalHeader.AddressOfEntryPoint << endl;

	dwFileSize = dwFileSize + NewSectionSize + dwFillZeroMemorySize;
	if (pNt->OptionalHeader.CheckSum != 0) {
		DWORD dwHeaderSum = 0;
		DWORD dwCheckSum = 0;
		//通过调用CheckSumMappedFile来获取新计算的CheckSum
		CheckSumMappedFile(lpBuffer, dwFileSize, &dwHeaderSum, &dwCheckSum);
		pNt->OptionalHeader.CheckSum = dwCheckSum;
		cout << "[+]已更新CheckSum: 0x" << dwCheckSum << endl;
	}
	//--------------------------------------------------------------------------

	SetFilePointer(hFile, NULL, NULL, FILE_BEGIN);
	if (WriteFile(hFile, lpBuffer, dwFileSize, &dwNumOfRead, NULL) == FALSE) {
		cout << "[-]程序写入失败。" << endl;
		HeapFree(GetProcessHeap(), NULL, lpBuffer);
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return FALSE;
	}
	HeapFree(GetProcessHeap(), NULL, lpBuffer);
	HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
	return TRUE;
}

DWORD WINAPI GetStubOriginEntryPointOffest32() {
	DWORD dwOffest = 0;
	LPVOID lpStubBuffer = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, g_dwStubSize32);

	if (lpStubBuffer == NULL) { return 0; }
	RtlCopyMemory(lpStubBuffer, g_lpStubBuffer32, g_dwStubSize32);
	PIMAGE_DOS_HEADER pDosStub = (PIMAGE_DOS_HEADER)lpStubBuffer;
#ifdef _WIN64
	PIMAGE_NT_HEADERS32 pNtStub = (PIMAGE_NT_HEADERS32)((DWORD64)lpStubBuffer + pDosStub->e_lfanew);
#else
	PIMAGE_NT_HEADERS32 pNtStub = (PIMAGE_NT_HEADERS32)((DWORD)lpStubBuffer + pDosStub->e_lfanew);
#endif
	PIMAGE_SECTION_HEADER pSecText = GetSectionData32(pNtStub, ".text"); //ERROR
	if (pSecText == 0) {
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return 0;
	}

	dwOffest = pNtStub->OptionalHeader.AddressOfEntryPoint - pSecText->VirtualAddress;
	HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
	return dwOffest;
}

DWORD WINAPI GetStubOriginEntryPointOffest64() {
	DWORD dwOffest = 0;
	LPVOID lpStubBuffer = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, g_dwStubSize64);
	if (lpStubBuffer == NULL) { return 0; }
	RtlCopyMemory(lpStubBuffer, g_lpStubBuffer64, g_dwStubSize64);
	PIMAGE_DOS_HEADER pDosStub = (PIMAGE_DOS_HEADER)lpStubBuffer;
#ifdef _WIN64
	PIMAGE_NT_HEADERS64 pNtStub = (PIMAGE_NT_HEADERS64)((DWORD64)lpStubBuffer + pDosStub->e_lfanew);
#else
	PIMAGE_NT_HEADERS64 pNtStub = (PIMAGE_NT_HEADERS64)((DWORD)lpStubBuffer + pDosStub->e_lfanew);
#endif
	PIMAGE_SECTION_HEADER pSecText = GetSectionData64(pNtStub, ".text");
	if (pSecText == 0) {
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return 0;
	}

	dwOffest = pNtStub->OptionalHeader.AddressOfEntryPoint - pSecText->VirtualAddress;
	HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
	return dwOffest;
}
/*
VOID WINAPI GetAllVMBlockSize32(DWORD64 qwStartAddress, DWORD64 lpBuffer, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize) {
	cout << endl;
	BYTE* address = (BYTE*)(qwStartAddress);
	DWORD dwVMBlockSize = 0;

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)lpBuffer;
	PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD64)lpBuffer + pDos->e_lfanew);
	while (address < (BYTE*)(qwEndAddress - LVMPROTECT_BEGIN_SIGNATURE_SIZE + 1)) {
		if (memcmp(address, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
			//---------------------------------------
			dwVMBlockSize = 0;
			static int count = 0;
			count += 1;
			cout << " 发现第" << count << "块VMBlock!" << endl;
			cout << "_____________________________________" << endl;
			INT len = 0, Error = 0;
			conDisasm.EIP = (DWORD64)address + LVMPROTECT_BEGIN_SIGNATURE_SIZE;

			conDisasm.VirtualAddr = (DWORD64)FOAToRVA32(pNt, (DWORD)((DWORD64)address - (DWORD64)lpBuffer) + LVMPROTECT_BEGIN_SIGNATURE_SIZE) + (DWORD64)pNt->OptionalHeader.ImageBase;
			while ((!Error)) {
				len = Disasm((LPDISASM)&conDisasm);
				if (len != UNKNOWN_OPCODE) {
					if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
						//发现VM终止标志
						cout << "_____________________________________" << endl;

						DWORD dwOriginBlockSize = (DWORD64)conDisasm.EIP - (DWORD64)((DWORD64)address + LVMPROTECT_BEGIN_SIGNATURE_SIZE);
						cout << "        原始代码区域的大小为: 0x" << dwOriginBlockSize << " Bytes" << endl;
						cout << "        VM虚拟化后的大小为: 0x" << dwVMBlockSize << " Bytes" << endl << endl << endl;

						dwVMBlockSize = Align(dwVMBlockSize, 0x10);
						dwAllVMBlockSize += dwVMBlockSize;
						break;
					}

					DWORD dwVMOpcodeLen = VMOpcodeProcessor(&conDisasm, NULL, TRUE);//指令虚拟化后的长度
					DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, NULL, NULL, len, NULL, NULL, NULL, NULL, TRUE);//特殊指令所构建的代码占用的字节数
					DWORD dwVMUnknownOpcodeLen = 0;
					if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
						dwVMUnknownOpcodeLen = VMUnknownOpcodeProcessor(&conDisasm, NULL, NULL, NULL, len, TRUE);
					}

					dwVMBlockSize += dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen;


					cout << "|0x" << conDisasm.VirtualAddr << " | " << conDisasm.CompleteInstr << "              VirtualSize: 0x" << dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen << " Bytes" << endl;
					conDisasm.EIP = conDisasm.EIP + len;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
				}
				else {
					Error = 1;
				}
			}
			//---------------------------------------
			address += LVMPROTECT_BEGIN_SIGNATURE_SIZE;
		}
		else {
			address++;
		}
	}
	cout << endl;

}
*/
/*
VOID WINAPI SetVMBlock32(DWORD64 qwStartAddress, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA) {
	BYTE* address = (BYTE*)(qwStartAddress);

	DWORD dwVMBlockCodeIndex = 0;//用于VMBlock Code 的索引(第1块VMBlock,第2块VMBlock...)
	DWORD dwVMBlockCodeWriteOffset = 0;//写入VMBlock Code中具体字节位置的偏移(第1块VMBlock第1个字节,第1块VMBlock第2个字节...)

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	while (address < (BYTE*)(qwEndAddress - LVMPROTECT_BEGIN_SIGNATURE_SIZE + 1)) {
		if (memcmp(address, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
			//---------------------------------------
			//此时已到达VM起始标志
			dwVMBlockCodeWriteOffset = 0;
			INT len = 0, Error = 0;
			conDisasm.EIP = (DWORD64)address + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
			conDisasm.VirtualAddr = (DWORD64)FOAToRVA32(pNt, (DWORD)((DWORD64)address - (DWORD64)lpBuffer) + LVMPROTECT_BEGIN_SIGNATURE_SIZE) + (DWORD64)pNt->OptionalHeader.ImageBase;
			while ((!Error)) {
				len = Disasm((LPDISASM)&conDisasm);
				if (len != UNKNOWN_OPCODE) {
					if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
						//此时已到达VM终止标志
						DWORD dwOriginBlockSize = (DWORD64)conDisasm.EIP - (DWORD64)((DWORD64)address + LVMPROTECT_BEGIN_SIGNATURE_SIZE);

						//1.清除原始VM区域的数据[包括起始及终止标志](数据全部设为0x90)
						memset(address, 0x90, LVMPROTECT_BEGIN_SIGNATURE_SIZE + dwOriginBlockSize + LVMPROTECT_END_SIGNATURE_SIZE);

						//2.构建VMStart引导代码并写入
						//		push 字节码起始位置
						//		push VMEntry
						//		retn
						BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
						*(DWORD*)(code_VMEntryStub + 0x1) = pNt->OptionalHeader.ImageBase + dwVMBlockAreaBufferRVA + dwVMBlockCodeIndex; //字节码起始位置
						*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddress; //VMEntry入口地址
						RtlCopyMemory(address, code_VMEntryStub, sizeof(code_VMEntryStub));
						//----------------------------------------------
						dwVMBlockCodeWriteOffset = Align(dwVMBlockCodeWriteOffset, 0x10);
						dwVMBlockCodeIndex += dwVMBlockCodeWriteOffset;
						break;
					}
					BYTE* pbvmCode = (BYTE*)(lpVMBlockAreaBuffer + dwVMBlockCodeIndex);
					pbvmCode += dwVMBlockCodeWriteOffset;

					DWORD dwVMOpcodeLen = VMOpcodeProcessor(&conDisasm, pbvmCode, FALSE); //指令虚拟化后的长度
					DWORD dwVMBlockCodeVirtualAddr = FOAToRVA32(pNt, (DWORD)((DWORD64)pbvmCode - lpBuffer)) + pNt->OptionalHeader.ImageBase; //字节码指针的VA
					DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, pbvmCode, dwVMBlockCodeVirtualAddr, len, lpVMBlockAreaBuffer, dwVMEntryAddress, NULL, NULL, FALSE);//特殊指令所构建的代码占用的字节数(包括VMOpcode)

					DWORD dwVMUnknownOpcodeLen = 0;
					if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
						dwVMUnknownOpcodeLen = VMUnknownOpcodeProcessor(&conDisasm, pbvmCode, dwVMEntryAddress, dwVMBlockCodeVirtualAddr, len, FALSE);
					}

					dwVMBlockCodeWriteOffset += dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen;

					conDisasm.EIP = conDisasm.EIP + len;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
				}
				else {
					Error = 1;
				}
			};
			//---------------------------------------
			address += LVMPROTECT_BEGIN_SIGNATURE_SIZE;
		}
		else {
			address++;
		}
	}
}
*/

VOID WINAPI GetAllVMBlockSize32_Function(DWORD64 qwSectionStartAddress, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize) {
	cout << endl;
	BYTE* address = (BYTE*)(qwSectionStartAddress);
	DWORD dwVMBlockSize = 0;

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	while ((DWORD64)address < (qwEndAddress)) {
		if (memcmp(address, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
			DWORD64 qwFuncHeadAddr = FindSDKFunctionHead((DWORD64)address, qwSectionStartAddress, dwSectionSize, bFileType);
			DWORD64 qwFuncTailAddr = FindSDKFunctionTail((DWORD64)address, qwSectionStartAddress, dwSectionSize, bFileType);
			DWORD dwFuncHeadAddrVA = FOAToRVA32(pNt, qwFuncHeadAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
			DWORD dwFuncTailAddrVA = FOAToRVA32(pNt, qwFuncTailAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;

			dwVMBlockSize = 0;

			conDisasm.EIP = qwFuncHeadAddr;
			conDisasm.VirtualAddr = (DWORD64)FOAToRVA32(pNt, (DWORD)(qwFuncHeadAddr - (DWORD64)lpBuffer)) + (DWORD64)pNt->OptionalHeader.ImageBase;
			INT len = 0, Error = 0;
			while ((conDisasm.EIP <= qwEndAddress) && (!Error)) {
				len = Disasm((LPDISASM)&conDisasm);
				if (len != UNKNOWN_OPCODE) {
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
					
					if (conDisasm.EIP == qwFuncTailAddr) {
						dwVMBlockSize = Align(dwVMBlockSize, 0x10);
						dwAllVMBlockSize += dwVMBlockSize;
						break;
					}
					DWORD dwVMOpcodeLen = VMOpcodeProcessor(&conDisasm, NULL, TRUE);//指令虚拟化后的长度
					DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, NULL, NULL, len, NULL, NULL, dwFuncHeadAddrVA, dwFuncTailAddrVA, TRUE);//特殊指令所构建的代码占用的字节数
					DWORD dwVMUnknownOpcodeLen = 0;
					if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
						dwVMUnknownOpcodeLen = VMUnknownOpcodeProcessor(&conDisasm, NULL, NULL, NULL, len, TRUE);
					}

					dwVMBlockSize += dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen;

					conDisasm.EIP = conDisasm.EIP + len;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
				}
				else {
					Error = 1;
				}
			}
			address += LVMPROTECT_BEGIN_SIGNATURE_SIZE;
		}
		else {
			address++;
		}
	}
}

VOID WINAPI LVMProtect_Function(DWORD64 qwSectionStartAddress, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD& dwEchoVMBlockNum) {
	BYTE* address = (BYTE*)(qwSectionStartAddress);

	DWORD dwVMBlockCodeIndex = 0;//用于VMBlock Code 的索引(第1块VMBlock,第2块VMBlock...)
	DWORD dwVMBlockCodeWriteOffset = 0;//写入VMBlock Code中具体字节位置的偏移(第1块VMBlock第1个字节,第1块VMBlock第2个字节...)
	DWORD dwSubSignSize = 0; //VM标志所占用的字节，仅用于统计

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax + PrefixedNumeral + ShowSegmentRegs;
	while ((DWORD64)address < (qwEndAddress)) {
		if (memcmp(address, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
			DWORD64 qwFuncHeadAddr = FindSDKFunctionHead((DWORD64)address, qwSectionStartAddress, dwSectionSize, bFileType);
			DWORD64 qwFuncTailAddr = FindSDKFunctionTail((DWORD64)address, qwSectionStartAddress, dwSectionSize, bFileType);
			DWORD dwFuncHeadAddrVA = FOAToRVA32(pNt, qwFuncHeadAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;
			DWORD dwFuncTailAddrVA = FOAToRVA32(pNt, qwFuncTailAddr - (DWORD64)lpBuffer) + pNt->OptionalHeader.ImageBase;

			dwVMBlockCodeWriteOffset = 0;
			dwSubSignSize = 0;
			dwEchoVMBlockNum += 1;
			cout << " 发现第" << dec << dwEchoVMBlockNum << hex << "块VMBlock" << endl;
			cout << " 函数头位置: 0x" << dwFuncHeadAddrVA << "    函数尾位置: 0x" << dwFuncTailAddrVA << endl;
			cout << "_________________________________________________________________________" << endl;

			conDisasm.EIP = qwFuncHeadAddr;
			conDisasm.VirtualAddr = (DWORD64)FOAToRVA32(pNt, (DWORD)(qwFuncHeadAddr - (DWORD64)lpBuffer)) + (DWORD64)pNt->OptionalHeader.ImageBase;
			INT len = 0, Error = 0;
			while ((conDisasm.EIP <= qwEndAddress) && (!Error)) {
				len = Disasm((LPDISASM)&conDisasm);
				if (len != UNKNOWN_OPCODE) {
					if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
						dwSubSignSize += LVMPROTECT_BEGIN_SIGNATURE_SIZE;
						continue;
					}
					if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + LVMPROTECT_END_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + LVMPROTECT_END_SIGNATURE_SIZE;
						dwSubSignSize += LVMPROTECT_END_SIGNATURE_SIZE;
						continue;
					}
					
					if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_BEGIN_SIGNATURE, VMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + VMPROTECT_BEGIN_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_BEGIN_SIGNATURE_SIZE;
						dwSubSignSize += VMPROTECT_BEGIN_SIGNATURE_SIZE;
						continue;
					}
					if (memcmp((LPVOID)conDisasm.EIP, VMPROTECT_END_SIGNATURE, VMPROTECT_END_SIGNATURE_SIZE) == 0) {
						conDisasm.EIP = conDisasm.EIP + VMPROTECT_END_SIGNATURE_SIZE;
						conDisasm.VirtualAddr = conDisasm.VirtualAddr + VMPROTECT_END_SIGNATURE_SIZE;
						dwSubSignSize += VMPROTECT_END_SIGNATURE_SIZE;
						continue;
					}
					
					if (conDisasm.EIP == qwFuncTailAddr) {
						DWORD dwOriginBlockSize = qwFuncTailAddr - qwFuncHeadAddr;

						//1.清除原始VM区域的数据[包括起始及终止标志](数据全部设为0x90)
						memset((LPVOID)qwFuncHeadAddr, 0x90, dwOriginBlockSize);

						//2.构建VMStart引导代码并写入
						//		push 字节码起始位置
						//		push VMEntry
						//		retn
						BYTE code_VMEntryStub[] = "\x68\x00\x00\x00\x00\x68\x00\x00\x00\x00\xC3";
						*(DWORD*)(code_VMEntryStub + 0x1) = pNt->OptionalHeader.ImageBase + dwVMBlockAreaBufferRVA + dwVMBlockCodeIndex; //字节码起始位置
						*(DWORD*)(code_VMEntryStub + 0x6) = dwVMEntryAddress; //VMEntry入口地址
						RtlCopyMemory((LPVOID)qwFuncHeadAddr, code_VMEntryStub, sizeof(code_VMEntryStub) - 1);
						//----------------------------------------------

						cout << "|________________________________________________________________________" << endl;

						cout << "        原始代码区域的大小为: 0x" << dwOriginBlockSize - dwSubSignSize << " Bytes" << endl;
						cout << "        VM虚拟化后的大小为: 0x" << dwVMBlockCodeWriteOffset << " Bytes" << endl << endl << endl;

						dwVMBlockCodeWriteOffset = Align(dwVMBlockCodeWriteOffset, 0x10);
						dwVMBlockCodeIndex += dwVMBlockCodeWriteOffset;
						break;
					}
					BYTE* pbvmCode = (BYTE*)(lpVMBlockAreaBuffer + dwVMBlockCodeIndex);
					pbvmCode += dwVMBlockCodeWriteOffset;

					DWORD dwVMOpcodeLen = VMOpcodeProcessor(&conDisasm, pbvmCode, FALSE); //指令虚拟化后的长度
					DWORD dwVMBlockCodeVirtualAddr = FOAToRVA32(pNt, (DWORD)((DWORD64)pbvmCode - lpBuffer)) + pNt->OptionalHeader.ImageBase; //字节码指针的VA
					DWORD dwVMSpecialOpcodeLen = VMSpecialOpcodeProcessor(&conDisasm, pbvmCode, dwVMBlockCodeVirtualAddr, len, lpVMBlockAreaBuffer, dwVMEntryAddress, dwFuncHeadAddrVA, dwFuncTailAddrVA, FALSE);//特殊指令所构建的代码占用的字节数(包括VMOpcode)

					DWORD dwVMUnknownOpcodeLen = 0;
					if (dwVMOpcodeLen + dwVMSpecialOpcodeLen == 0) {
						dwVMUnknownOpcodeLen = VMUnknownOpcodeProcessor(&conDisasm, pbvmCode, dwVMEntryAddress, dwVMBlockCodeVirtualAddr, len, FALSE);
					}

					dwVMBlockCodeWriteOffset += dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen;
					cout << "| 0x" << conDisasm.VirtualAddr << " | ";
					cout << "VirtualSize: 0x" << dwVMOpcodeLen + dwVMSpecialOpcodeLen + dwVMUnknownOpcodeLen << " Bytes" << "       ";
					//cout << "字节码位置: 0x" << dwVMBlockCodeVirtualAddr << "          ";
					cout << conDisasm.CompleteInstr  << endl;;
					
					
					conDisasm.EIP = conDisasm.EIP + len;
					conDisasm.VirtualAddr = conDisasm.VirtualAddr + len;
				}
				else {
					Error = 1;
				}
			}
			address += LVMPROTECT_BEGIN_SIGNATURE_SIZE;
		}
		else {
			address++;
		}
	}
}