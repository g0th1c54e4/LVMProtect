#include <iostream>
#include <Windows.h>
#include <imagehlp.h>
#pragma comment(lib,"Imagehlp.lib")
#include "[Packer]basic_define.h"
#include "[Packer]VM.h"
#include "../StubInfo_Public.h"
#include "../VMInstructionSet.h"
using namespace std;

DWORD g_dwStubSize32 = 0;//32位壳程序的文件大小
DWORD g_dwStubSize64 = 0;//64位壳程序的文件大小
LPVOID g_lpStubBuffer32 = 0;//保存32位壳程序的内存地址
LPVOID g_lpStubBuffer64 = 0;//保存64位壳程序的内存地址
DWORD g_dwStubOriginEntryPointOffest32 = 0;//32位壳程序OEP的相对地址
DWORD g_dwStubOriginEntryPointOffest64 = 0;//64位壳程序OEP的相对地址



BOOL WINAPI PrePacker(LPCSTR lpFilePath);//预加壳处理
BOOL WINAPI Apply32bitPacker(HANDLE hFile, DWORD& dwFileSize, DWORD dwFileAlignValue, LPCSTR lpFilePath);
BOOL WINAPI Apply64bitPacker(HANDLE hFile, DWORD& dwFileSize, DWORD dwFileAlignValue, LPCSTR lpFilePath);



int __cdecl main() {
	cout << "* By LingMo\n2023-08-10" << endl;

	/* 首先进行壳程序的加载 */
	WCHAR szStub32Path[MAX_PATH] = { 0 };//32位壳程序的文件路径
	WCHAR szStub64Path[MAX_PATH] = { 0 };//64位壳程序的文件路径
	GetConfigMessage(L"bin_filepath_32", szStub32Path);
	GetConfigMessage(L"bin_filepath_64", szStub64Path);

	DWORD dwNumOfBytesToRead = 0;
	//---------------------------------------------------------
	HANDLE hFile32 = CreateFileW(szStub32Path, GENERIC_READ | GENERIC_WRITE, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile32 == INVALID_HANDLE_VALUE) {
		cout << "[-]无法打开32位壳程序。" << endl;
		return 0;
	}
	g_dwStubSize32 = GetFileSize(hFile32, NULL);
	if (g_dwStubSize32 <= 0) {
		cout << "[-]32位壳程序大小错误。" << endl;
		CloseHandle(hFile32);
		return 0;
	}
	g_lpStubBuffer32 = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, g_dwStubSize32);
	if (g_lpStubBuffer32 == NULL) {
		cout << "[-]无法申请内存地址以保存32位壳程序。" << endl;
		CloseHandle(hFile32);
		return 0;
	}
	if (!ReadFile(hFile32, g_lpStubBuffer32, g_dwStubSize32, &dwNumOfBytesToRead, NULL) || dwNumOfBytesToRead != g_dwStubSize32) {
		cout << "[-]无法读取32位壳程序。" << endl;
		HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer32);
		CloseHandle(hFile32);
		return 0;
	}
	//---------------------------------------------------------
	HANDLE hFile64 = CreateFileW(szStub64Path, GENERIC_READ | GENERIC_WRITE, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile64 == INVALID_HANDLE_VALUE) {
		cout << "[-]无法打开64位壳程序。" << endl;
		HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer32);
		CloseHandle(hFile32);
		return 0;
	}
	g_dwStubSize64 = GetFileSize(hFile64, NULL);
	if (g_dwStubSize64 <= 0) {
		cout << "[-]64位壳程序大小错误。" << endl;
		HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer32);
		CloseHandle(hFile64);
		CloseHandle(hFile32);
		return 0;
	}
	g_lpStubBuffer64 = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, g_dwStubSize64);
	if (g_lpStubBuffer64 == NULL) {
		cout << "[-]无法申请内存地址以保存64位壳程序。" << endl;
		HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer32);
		CloseHandle(hFile64);
		CloseHandle(hFile32);
		return 0;
	}
	if (!ReadFile(hFile64, g_lpStubBuffer64, g_dwStubSize64, &dwNumOfBytesToRead, NULL) || dwNumOfBytesToRead != g_dwStubSize64) {
		cout << "[-]无法读取64位壳程序。" << endl;
		HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer64);
		HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer32);
		CloseHandle(hFile64);
		CloseHandle(hFile32);
		return 0;
	}
	//---------
	
	cout << "[*]请输入需要加壳的程序的路径: ";
	//CHAR szTargetFilePath[MAX_PATH] = { 0 };
	CHAR szTargetFilePath[MAX_PATH] = "C:\\Users\\LingMo\\Desktop\\LMStub\\LVMProtect\\tmp.exe";
	//cin >> szTargetFilePath;
	cout << hex << endl;
	if (PrePacker(szTargetFilePath)) {
		cout << "[+]程序加壳成功。" << endl;
	}
	else {
		cout << "[-]程序加壳失败。" << endl;
	}
	//---------
	HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer64);
	HeapFree(GetProcessHeap(), NULL, g_lpStubBuffer32);
	CloseHandle(hFile64);
	CloseHandle(hFile32);

	cout << endl <<"[#]加壳操作完成。" << endl;
	return 0;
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
	if (dwFileSize <= 0  || dwLargeInt != 0) {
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
		GetAllVMBlockSize32((DWORD64)lpBuffer, (DWORD64)lpBuffer, (DWORD64)lpBuffer + dwFileSize, bFileType, g_dwAllVMBlockSize);
		dwFileAlignValue = pNt->OptionalHeader.FileAlignment;
		HeapFree(GetProcessHeap(), NULL, lpBuffer);
	}//------------------------------------------
	g_dwStubOriginEntryPointOffest32 = GetStubOriginEntryPointOffest32();
	g_dwStubOriginEntryPointOffest64 = GetStubOriginEntryPointOffest64();

	if (bFileType == TRUE) {
		//开始进行64位程序的加壳操作
		cout << "[+]该程序为64位程序。" << endl;
		if (Apply64bitPacker(hFile, dwFileSize, dwFileAlignValue, lpFilePath) == FALSE) {
			CloseHandle(hFile);
			return FALSE;
		}
	}
	else {
		//开始进行32位程序的加壳操作
		cout << "[+]该程序为32位程序。" << endl;
		if (Apply32bitPacker(hFile, dwFileSize, dwFileAlignValue, lpFilePath) == FALSE) {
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
	cout << "[+]壳程序中所有VMBlock的大小为: 0x" << g_dwAllVMBlockSize << " Bytes" << endl;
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
	BYTE pSecName[] = ".LVMP";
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

	
	cout << endl << "[#]开始处理VM代码。" << endl;
	//处理VMBlock (暂时无法VM加壳Dll)
	DWORD64 lpVMBlockAreaBuffer = (DWORD64)lpBuffer + pNewSec->PointerToRawData + NewSectionSize + dwFillZeroMemorySize;//VMBlock在的拓展区块的地址
	DWORD dwVMBlockAreaBufferRVA = pNewSec->VirtualAddress + NewSectionSize + dwFillZeroMemorySize;
	memset((LPVOID)lpVMBlockAreaBuffer, 0xFF, g_dwAllVMBlockSize + dwFileZeroMemorySizeForVMBlock);
	DWORD dwVMStartFuncAddr = 0;
	GetExportFunctionAddress32(pNtStub, (LPVOID)lpStubBuffer, "VMEntry", &dwVMStartFuncAddr);
	dwVMStartFuncAddr = dwVMStartFuncAddr - pSecText->VirtualAddress + pNewSec->VirtualAddress + pNt->OptionalHeader.ImageBase;

	SetVMBlock32((DWORD64)lpBuffer, (DWORD64)lpBuffer, pNt, (DWORD64)lpBuffer + (DWORD64)dwFileSize, dwVMStartFuncAddr, lpVMBlockAreaBuffer, FALSE, dwVMBlockAreaBufferRVA);
	//处理VMBlock
	cout << endl << "[#]处理VM代码完成。" << endl;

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
	PIMAGE_SECTION_HEADER pSecText = GetSectionData32(pNtStub, ".text");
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

VOID WINAPI GetAllVMBlockSize32(DWORD64 qwStartAddress, DWORD64 lpBuffer, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize) {
	cout << endl;
	BYTE* address = (BYTE*)(qwStartAddress);
	DWORD dwVMBlockSize = 0;

	DISASM conDisasm = { 0 };
	conDisasm.Archi = !bFileType;
	conDisasm.Options = MasmSyntax;
	PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)lpBuffer;
	PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD64)lpBuffer + pDos->e_lfanew);
	while (address < (BYTE*)(qwEndAddress - LVMPROTECT_BEGIN_SIGNATURE_SIZE + 1)) {
		if (memcmp(address, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
			//---------------------------------------
			dwVMBlockSize = 0;
			static int count = 0;
			count += 1;
			cout << " 发现第" << count << "块VMBlock" << endl;
			cout << "________*VM起始标志*__" << endl;
			INT len = 0, Error = 0;
			conDisasm.EIP = (DWORD64)address + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
			conDisasm.VirtualAddr = (DWORD64)address - (DWORD64)lpBuffer + (DWORD64)pNt->OptionalHeader.ImageBase + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
			while ((!Error)) {
				len = Disasm((LPDISASM)&conDisasm);
				if (len != UNKNOWN_OPCODE) {
					if (memcmp((LPVOID)conDisasm.EIP, LVMPROTECT_END_SIGNATURE, LVMPROTECT_END_SIGNATURE_SIZE) == 0) {
						//发现VM终止标志
						cout << "--------*VM终止标志*--" << endl;
						
						DWORD dwOriginBlockSize = (DWORD64)conDisasm.EIP - (DWORD64)((DWORD64)address + LVMPROTECT_BEGIN_SIGNATURE_SIZE);
						cout << "        原始代码区域的大小为: 0x" << dwOriginBlockSize << " Bytes" << endl;
						cout << "        VM虚拟化后的大小为: 0x" << dwVMBlockSize << " Bytes" << endl << endl;
						
						dwVMBlockSize = Align(dwVMBlockSize, 0x10);
						dwAllVMBlockSize += dwVMBlockSize;
						break;
					}

					dwVMBlockSize += VMOpcodeProcessor(&conDisasm, NULL, TRUE);

					cout << "|" << conDisasm.CompleteInstr << endl;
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
	cout << endl;

}

VOID WINAPI SetVMBlock32(DWORD64 qwStartAddress, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA) {
		BYTE* address = (BYTE*)(qwStartAddress);

		DWORD dwVMBlockCodeIndex = 0;//用于VMBlock Code 的索引(第1块VMBlock,第2块VMBlock...)
		DWORD dwVMBlockCodeWriteOffset = 0;//写入VMBlock Code中具体字节位置的偏移(第1块VMBlock第1个字节,第1块VMBlock第2个字节...)

		DISASM conDisasm = { 0 };
		conDisasm.Archi = !bFileType;
		conDisasm.Options = MasmSyntax;
		while (address < (BYTE*)(qwEndAddress - LVMPROTECT_BEGIN_SIGNATURE_SIZE + 1)) {
			if (memcmp(address, LVMPROTECT_BEGIN_SIGNATURE, LVMPROTECT_BEGIN_SIGNATURE_SIZE) == 0) {
				//---------------------------------------
				//此时已到达VM起始标志
				dwVMBlockCodeWriteOffset = 0;
				INT len = 0, Error = 0;
				conDisasm.EIP = (DWORD64)address + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
				conDisasm.VirtualAddr = (DWORD64)address - (DWORD64)lpBuffer + (DWORD64)pNt->OptionalHeader.ImageBase + LVMPROTECT_BEGIN_SIGNATURE_SIZE;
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
							dwVMBlockCodeIndex += dwVMBlockCodeWriteOffset;
							break;
						}
						BYTE* pbvmCode = (BYTE*)(lpVMBlockAreaBuffer + dwVMBlockCodeIndex);
						pbvmCode += dwVMBlockCodeWriteOffset;

						DWORD dwVMBlockCodeLen = VMOpcodeProcessor(&conDisasm, pbvmCode, FALSE);
						
						dwVMBlockCodeWriteOffset += dwVMBlockCodeLen;
						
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

DWORD WINAPI VMOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	DWORD dwOperandNum = GetOperandNum(pConDisasm);//获取操作数数量
	DWORD dwVMBlockCodeLen = 0;
	switch (dwOperandNum){
	case 0://无操作数
		dwVMBlockCodeLen = Opcode0OperandHandle(pConDisasm, pbVMBlockCode, onlyReturnLenght);
		break;
	case 1://单操作数
		dwVMBlockCodeLen = Opcode1OperandHandle(pConDisasm, pbVMBlockCode, onlyReturnLenght);
		break;
	case 2://双操作数
		dwVMBlockCodeLen = Opcode2OperandHandle(pConDisasm, pbVMBlockCode, onlyReturnLenght);
		break;
	}
	return dwVMBlockCodeLen;
}

DWORD WINAPI GetOperandNum(DISASM* pConDisasm) {
	DWORD dwNum = 0;
	if (pConDisasm->Operand1.OpType != NO_ARGUMENT) {
		dwNum += 1;
	}
	if (pConDisasm->Operand2.OpType != NO_ARGUMENT) {
		dwNum += 1;
	}
	return dwNum;
}

//无操作数
DWORD WINAPI Opcode0OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	if (strcmp(pConDisasm->Instruction.Mnemonic, "pushad") == 0) {
		BYTE bVMOpcode = VM_PUSHAD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "pushfd") == 0) {
		BYTE bVMOpcode = VM_PUSHFD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "popad") == 0) {
		BYTE bVMOpcode = VM_POPAD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "popfd") == 0) {
		BYTE bVMOpcode = VM_POPFD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "nop") == 0) {
		BYTE bVMOpcode = VM_NOP;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "clc") == 0) {
		BYTE bVMOpcode = VM_CLC;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}
	
	if (strcmp(pConDisasm->Instruction.Mnemonic, "stc") == 0) {
		BYTE bVMOpcode = VM_STC;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cmc") == 0) {
		BYTE bVMOpcode = VM_CMC;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cld") == 0) {
		BYTE bVMOpcode = VM_CLD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "std") == 0) {
		BYTE bVMOpcode = VM_STD;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "cli") == 0) {
		BYTE bVMOpcode = VM_CLI;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	if (strcmp(pConDisasm->Instruction.Mnemonic, "sti") == 0) {
		BYTE bVMOpcode = VM_STI;
		if (onlyReturnLenght == TRUE) { return 1; }
		*(pbVMBlockCode) = bVMOpcode;
		return 1;
	}

	return 0;
}

//单操作数
DWORD WINAPI Opcode1OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	//BeaEngine BUG:push的操作数保存到了Operand2而不是Operand1
	if (strcmp(pConDisasm->Instruction.Mnemonic, "push") == 0) {
		if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
			BYTE bVMOpcode = VM_PUSH;
			if (onlyReturnLenght == TRUE) { return 3; }

			*(pbVMBlockCode) = vPushReg32;
			*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

			*(pbVMBlockCode + 2) = bVMOpcode;
			//VM_PUSH要做的工作:从VM栈中取出第一个数据，通过ebp寄存器压栈真实栈
			return 3;
		}
		if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
			BYTE bVMOpcode = VM_PUSH;
			if (onlyReturnLenght == TRUE) { return 13; }

			*(pbVMBlockCode) = vPushMem32;
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Operand2.Memory.Displacement;
			*(pbVMBlockCode + 5) = (BYTE)GprGetRegOffset(pConDisasm->Operand2.Memory.BaseRegister);
			*(pbVMBlockCode + 6) = (BYTE)GprGetRegOffset(pConDisasm->Operand2.Memory.IndexRegister);
			*(DWORD*)(pbVMBlockCode + 7) = (DWORD)pConDisasm->Operand2.Memory.Scale;
			*(pbVMBlockCode + 11) = (BYTE)pConDisasm->Operand2.SegmentReg;

			*(pbVMBlockCode + 12) = bVMOpcode;
			//VM_PUSH要做的工作:从VM栈中取出第一个数据，通过ebp寄存器压栈真实栈
			return 13;
		}
		if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
			BYTE bVMOpcode = VM_PUSH;
			if (onlyReturnLenght == TRUE) { return 6; }

			*(pbVMBlockCode) = vPushImm32;
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

			*(pbVMBlockCode + 5) = bVMOpcode;
			//VM_PUSH要做的工作:从VM栈中取出第一个数据，通过ebp寄存器压栈真实栈
			return 6;
		}
	}


	if (strcmp(pConDisasm->Instruction.Mnemonic, "pop") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			BYTE bVMOpcode = VM_POP_REG32;
			if (onlyReturnLenght == TRUE) { return 6; }

			*(pbVMBlockCode) = vPushImm32;
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
			//VM_POP_REG32要做的工作：(此时VM栈的第一个数据是reg_offset)
			//先通过ebp寄存器取出数据
			//结合esi寄存器和reg_offset来获取要pop的真实寄存器，把数据写进去
			*(pbVMBlockCode + 5) = bVMOpcode;
			return 6;
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			BYTE bVMOpcode = VM_POP_MEM32;
			if (onlyReturnLenght == TRUE) { return 22; }
			
			*(pbVMBlockCode) = vPushImm32;
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
			*(pbVMBlockCode + 5) = vPushImm32;
			*(DWORD*)(pbVMBlockCode + 6) = (DWORD)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
			*(pbVMBlockCode + 10) = vPushImm32;
			*(DWORD*)(pbVMBlockCode + 11) = (DWORD)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
			*(pbVMBlockCode + 15) = vPushImm32;
			*(DWORD*)(pbVMBlockCode + 16) = (DWORD)pConDisasm->Operand1.Memory.Scale;

			*(pbVMBlockCode + 20) = (BYTE)pConDisasm->Operand1.SegmentReg;
			*(pbVMBlockCode + 21) = bVMOpcode;
			//VM_POP_MEM32要做的工作：
			//先通过ebp寄存器取出数据
			//结合传入的内存信息来计算要pop的内存地址，把数据写进去
			return 22;
		}
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "inc") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			BYTE bVMOpcode = VM_INC;
			if (onlyReturnLenght == TRUE) { return 10; }

			*(pbVMBlockCode) = vPushReg32;
			*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			*(pbVMBlockCode + 2) = vPushImm32;
			*(DWORD*)(pbVMBlockCode + 3) = (DWORD)1;

			*(pbVMBlockCode + 7) = bVMOpcode;

			*(pbVMBlockCode + 8) = vPopReg32;
			*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
			//VM_INC要做的工作：
			//取出VM栈的前两个数据并将数据相加，相加结果保存到VM栈里第一个数据
			return 10;
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			BYTE bVMOpcode = VM_INC;
			if (onlyReturnLenght == TRUE) { return 30; }

			*(pbVMBlockCode) = vPushMem32;
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
			*(pbVMBlockCode + 5) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
			*(pbVMBlockCode + 6) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
			*(DWORD*)(pbVMBlockCode + 7) = (DWORD)pConDisasm->Operand1.Memory.Scale;
			*(pbVMBlockCode + 11) = (BYTE)pConDisasm->Operand1.SegmentReg;

			*(pbVMBlockCode + 12) = vPushImm32;
			*(DWORD*)(pbVMBlockCode + 13) = (DWORD)1;

			*(pbVMBlockCode + 17) = bVMOpcode;

			*(pbVMBlockCode + 18) = vPopMem32;
			*(DWORD*)(pbVMBlockCode + 19) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
			*(pbVMBlockCode + 23) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
			*(pbVMBlockCode + 24) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
			*(DWORD*)(pbVMBlockCode + 25) = (DWORD)pConDisasm->Operand1.Memory.Scale;
			*(pbVMBlockCode + 29) = (BYTE)pConDisasm->Operand1.SegmentReg;
			//VM_INC要做的工作：
			//取出VM栈的前两个数据并将数据相加，相加结果保存到VM栈里第一个数据
			return 30;
		}
	}
	if (strcmp(pConDisasm->Instruction.Mnemonic, "dec") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			BYTE bVMOpcode = VM_DEC;
			if (onlyReturnLenght == TRUE) { return 10; }
			*(pbVMBlockCode) = vPushReg32;
			*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

			*(pbVMBlockCode + 2) = vPushImm32;
			*(DWORD*)(pbVMBlockCode + 3) = (DWORD)1;

			*(pbVMBlockCode + 7) = bVMOpcode;

			*(pbVMBlockCode + 8) = vPopReg32;
			*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
			//VM_DEC要做的工作：
			//取出VM栈的前两个数据并将数据相减，相减结果保存到VM栈里第一个数据
			return 10;
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			BYTE bVMOpcode = VM_DEC;
			if (onlyReturnLenght == TRUE) { return 30; }

			*(pbVMBlockCode) = vPushMem32;
			*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
			*(pbVMBlockCode + 5) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
			*(pbVMBlockCode + 6) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
			*(DWORD*)(pbVMBlockCode + 7) = (DWORD)pConDisasm->Operand1.Memory.Scale;
			*(pbVMBlockCode + 11) = (BYTE)pConDisasm->Operand1.SegmentReg;

			*(pbVMBlockCode + 12) = vPushImm32;
			*(DWORD*)(pbVMBlockCode + 13) = (DWORD)1;

			*(pbVMBlockCode + 17) = bVMOpcode;

			*(pbVMBlockCode + 18) = vPopMem32;
			*(DWORD*)(pbVMBlockCode + 19) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
			*(pbVMBlockCode + 23) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
			*(pbVMBlockCode + 24) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
			*(DWORD*)(pbVMBlockCode + 25) = (DWORD)pConDisasm->Operand1.Memory.Scale;
			*(pbVMBlockCode + 29) = (BYTE)pConDisasm->Operand1.SegmentReg;
			//VM_DEC要做的工作：
			//取出VM栈的前两个数据并将数据相减，相减结果保存到VM栈里第一个数据
			return 30;
		}
	}

	return 0;
}

//双操作数
DWORD WINAPI Opcode2OperandHandle(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght) {
	if (strcmp(pConDisasm->Instruction.Mnemonic, "mov") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				//BYTE bVMOpcode = VM_MOV;
				if (onlyReturnLenght == TRUE) { return 4; }

				*(pbVMBlockCode) = vPushReg32;
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = vPopReg32;
				*(pbVMBlockCode + 3) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 4;
			}
			if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
				//BYTE bVMOpcode = VM_MOV;
				if (onlyReturnLenght == TRUE) { return 14; }

				*(pbVMBlockCode) = vPushMem32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Operand2.Memory.Displacement;
				*(pbVMBlockCode + 5) = (BYTE)GprGetRegOffset(pConDisasm->Operand2.Memory.BaseRegister);
				*(pbVMBlockCode + 6) = (BYTE)GprGetRegOffset(pConDisasm->Operand2.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 7) = (DWORD)pConDisasm->Operand2.Memory.Scale;
				*(pbVMBlockCode + 11) = (BYTE)pConDisasm->Operand2.SegmentReg;

				*(pbVMBlockCode + 12) = vPopReg32;
				*(pbVMBlockCode + 13) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 14;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				//BYTE bVMOpcode = VM_MOV;
				if (onlyReturnLenght == TRUE) { return 7; }

				*(pbVMBlockCode) = vPushImm32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;
				
				*(pbVMBlockCode + 5) = vPopReg32;
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
				return 7;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				//BYTE bVMOpcode = VM_MOV;
				if (onlyReturnLenght == TRUE) { return 14; }

				*(pbVMBlockCode) = vPushReg32;
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = vPopMem32;
				*(DWORD*)(pbVMBlockCode + 3) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
				*(pbVMBlockCode + 7) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
				*(pbVMBlockCode + 8) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 9) = (DWORD)pConDisasm->Operand1.Memory.Scale;
				*(pbVMBlockCode + 13) = (BYTE)pConDisasm->Operand1.SegmentReg;
				
				return 14;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				//BYTE bVMOpcode = VM_MOV;
				if (onlyReturnLenght == TRUE) { return 17; }

				*(pbVMBlockCode) = vPushImm32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

				*(pbVMBlockCode + 5) = vPopMem32;
				*(DWORD*)(pbVMBlockCode + 6) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
				*(pbVMBlockCode + 10) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
				*(pbVMBlockCode + 11) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 12) = (DWORD)pConDisasm->Operand1.Memory.Scale;
				*(pbVMBlockCode + 16) = (BYTE)pConDisasm->Operand1.SegmentReg;

				return 17;
			}
		}
	}
	// ----------------------
	if (strcmp(pConDisasm->Instruction.Mnemonic, "add") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				BYTE bVMOpcode = VM_ADD;
				if (onlyReturnLenght == TRUE) { return 8; }

				*(pbVMBlockCode) = vPushReg32;
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 3) = vPushReg32;
				*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);
				
				*(pbVMBlockCode + 5) = bVMOpcode;

				*(pbVMBlockCode + 6) = vPopReg32;
				*(pbVMBlockCode + 7) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 8;
			}
			if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
				BYTE bVMOpcode = VM_ADD;
				if (onlyReturnLenght == TRUE) { return 17; }

				*(pbVMBlockCode) = vPushMem32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Operand2.Memory.Displacement;
				*(pbVMBlockCode + 5) = (BYTE)GprGetRegOffset(pConDisasm->Operand2.Memory.BaseRegister);
				*(pbVMBlockCode + 6) = (BYTE)GprGetRegOffset(pConDisasm->Operand2.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 7) = (DWORD)pConDisasm->Operand2.Memory.Scale;
				*(pbVMBlockCode + 11) = (BYTE)pConDisasm->Operand2.SegmentReg;

				*(pbVMBlockCode + 12) = vPushReg32;
				*(pbVMBlockCode + 13) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				*(pbVMBlockCode + 14) = bVMOpcode;

				*(pbVMBlockCode + 15) = vPopReg32;
				*(pbVMBlockCode + 16) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 17;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				BYTE bVMOpcode = VM_ADD;
				if (onlyReturnLenght == TRUE) { return 10; }

				*(pbVMBlockCode) = vPushImm32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

				*(pbVMBlockCode + 5) = vPushReg32;
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				*(pbVMBlockCode + 7) = bVMOpcode;

				*(pbVMBlockCode + 8) = vPopReg32;
				*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 10;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				BYTE bVMOpcode = VM_ADD;
				if (onlyReturnLenght == TRUE) { return 27; }

				*(pbVMBlockCode) = vPushReg32;
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = vPushMem32;
				*(DWORD*)(pbVMBlockCode + 3) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
				*(pbVMBlockCode + 7) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
				*(pbVMBlockCode + 8) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 9) = (DWORD)pConDisasm->Operand1.Memory.Scale;
				*(pbVMBlockCode + 13) = (BYTE)pConDisasm->Operand1.SegmentReg;

				*(pbVMBlockCode + 14) = VM_ADD;

				*(pbVMBlockCode + 15) = vPopMem32;
				*(DWORD*)(pbVMBlockCode + 16) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
				*(pbVMBlockCode + 20) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
				*(pbVMBlockCode + 21) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 22) = (DWORD)pConDisasm->Operand1.Memory.Scale;
				*(pbVMBlockCode + 26) = (BYTE)pConDisasm->Operand1.SegmentReg;

				return 27;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				BYTE bVMOpcode = VM_ADD;
				if (onlyReturnLenght == TRUE) { return 30; }

				*(pbVMBlockCode) = vPushImm32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

				*(pbVMBlockCode + 5) = vPushMem32;
				*(DWORD*)(pbVMBlockCode + 6) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
				*(pbVMBlockCode + 10) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
				*(pbVMBlockCode + 11) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 12) = (DWORD)pConDisasm->Operand1.Memory.Scale;
				*(pbVMBlockCode + 16) = (BYTE)pConDisasm->Operand1.SegmentReg;

				*(pbVMBlockCode + 17) = VM_ADD;

				*(pbVMBlockCode + 18) = vPopMem32;
				*(DWORD*)(pbVMBlockCode + 19) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
				*(pbVMBlockCode + 23) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
				*(pbVMBlockCode + 24) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 25) = (DWORD)pConDisasm->Operand1.Memory.Scale;
				*(pbVMBlockCode + 29) = (BYTE)pConDisasm->Operand1.SegmentReg;
				return 30;
			}
		}
	}
	// ----------------------
	if (strcmp(pConDisasm->Instruction.Mnemonic, "sub") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				BYTE bVMOpcode = VM_SUB;
				if (onlyReturnLenght == TRUE) { return 8; }

				*(pbVMBlockCode) = vPushReg32;
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 3) = vPushReg32;
				*(pbVMBlockCode + 4) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				*(pbVMBlockCode + 5) = bVMOpcode;

				*(pbVMBlockCode + 6) = vPopReg32;
				*(pbVMBlockCode + 7) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 8;
			}
			if (pConDisasm->Operand2.OpType == MEMORY_TYPE) {
				BYTE bVMOpcode = VM_SUB;
				if (onlyReturnLenght == TRUE) { return 17; }
				
				*(pbVMBlockCode) = vPushMem32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Operand2.Memory.Displacement;
				*(pbVMBlockCode + 5) = (BYTE)GprGetRegOffset(pConDisasm->Operand2.Memory.BaseRegister);
				*(pbVMBlockCode + 6) = (BYTE)GprGetRegOffset(pConDisasm->Operand2.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 7) = (DWORD)pConDisasm->Operand2.Memory.Scale;
				*(pbVMBlockCode + 11) = (BYTE)pConDisasm->Operand2.SegmentReg;

				*(pbVMBlockCode + 12) = vPushReg32;
				*(pbVMBlockCode + 13) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				*(pbVMBlockCode + 14) = bVMOpcode;

				*(pbVMBlockCode + 15) = vPopReg32;
				*(pbVMBlockCode + 16) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 17;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				BYTE bVMOpcode = VM_SUB;
				if (onlyReturnLenght == TRUE) { return 10; }

				*(pbVMBlockCode) = vPushImm32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

				*(pbVMBlockCode + 5) = vPushReg32;
				*(pbVMBlockCode + 6) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				*(pbVMBlockCode + 7) = bVMOpcode;

				*(pbVMBlockCode + 8) = vPopReg32;
				*(pbVMBlockCode + 9) = GprGetRegOffset(pConDisasm->Operand1.Registers.gpr);

				return 10;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				BYTE bVMOpcode = VM_SUB;
				if (onlyReturnLenght == TRUE) { return 27; }

				*(pbVMBlockCode) = vPushReg32;
				*(pbVMBlockCode + 1) = GprGetRegOffset(pConDisasm->Operand2.Registers.gpr);

				*(pbVMBlockCode + 2) = vPushMem32;
				*(DWORD*)(pbVMBlockCode + 3) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
				*(pbVMBlockCode + 7) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
				*(pbVMBlockCode + 8) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 9) = (DWORD)pConDisasm->Operand1.Memory.Scale;
				*(pbVMBlockCode + 13) = (BYTE)pConDisasm->Operand1.SegmentReg;

				*(pbVMBlockCode + 14) = VM_ADD;

				*(pbVMBlockCode + 15) = vPopMem32;
				*(DWORD*)(pbVMBlockCode + 16) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
				*(pbVMBlockCode + 20) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
				*(pbVMBlockCode + 21) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 22) = (DWORD)pConDisasm->Operand1.Memory.Scale;
				*(pbVMBlockCode + 26) = (BYTE)pConDisasm->Operand1.SegmentReg;

				return 27;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				BYTE bVMOpcode = VM_SUB;
				if (onlyReturnLenght == TRUE) { return 30; }

				*(pbVMBlockCode) = vPushImm32;
				*(DWORD*)(pbVMBlockCode + 1) = (DWORD)pConDisasm->Instruction.Immediat;

				*(pbVMBlockCode + 5) = vPushMem32;
				*(DWORD*)(pbVMBlockCode + 6) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
				*(pbVMBlockCode + 10) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
				*(pbVMBlockCode + 11) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 12) = (DWORD)pConDisasm->Operand1.Memory.Scale;
				*(pbVMBlockCode + 16) = (BYTE)pConDisasm->Operand1.SegmentReg;

				*(pbVMBlockCode + 17) = VM_ADD;

				*(pbVMBlockCode + 18) = vPopMem32;
				*(DWORD*)(pbVMBlockCode + 19) = (DWORD)pConDisasm->Operand1.Memory.Displacement;
				*(pbVMBlockCode + 23) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.BaseRegister);
				*(pbVMBlockCode + 24) = (BYTE)GprGetRegOffset(pConDisasm->Operand1.Memory.IndexRegister);
				*(DWORD*)(pbVMBlockCode + 25) = (DWORD)pConDisasm->Operand1.Memory.Scale;
				*(pbVMBlockCode + 29) = (BYTE)pConDisasm->Operand1.SegmentReg;
				return 30;
			}
		}
	}
	// ----------------------
	if (strcmp(pConDisasm->Instruction.Mnemonic, "test") == 0) {
		if (pConDisasm->Operand1.OpType == REGISTER_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				BYTE bVMOpcode = VM_TEST;

				return 0x3;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				BYTE bVMOpcode = VM_TEST;
				
				return 0x6;
			}
		}
		if (pConDisasm->Operand1.OpType == MEMORY_TYPE) {
			if (pConDisasm->Operand2.OpType == REGISTER_TYPE) {
				BYTE bVMOpcode = VM_TEST;
				
				return 0xC;
			}
			if (pConDisasm->Operand2.OpType == ABSOLUTE_ + CONSTANT_TYPE) {
				BYTE bVMOpcode = VM_TEST;
				
				return 0xF;
			}
		}
	}
	return 0;
}

DWORD WINAPI FillMemParam(OPTYPE* pOpType, BYTE* pbVMBlockCode) {
	BYTE bBaseRegOffset = (BYTE)GprGetRegOffset(pOpType->Memory.BaseRegister);
	BYTE bIndexRegOffset = (BYTE)GprGetRegOffset(pOpType->Memory.IndexRegister);
	DWORD dwScale = (DWORD)pOpType->Memory.Scale;
	DWORD dwDisplacement = (DWORD)pOpType->Memory.Displacement;
	BYTE bSegReg = (BYTE)pOpType->SegmentReg;
	if (bBaseRegOffset == 0) {
		bBaseRegOffset = -1;
	}
	if (bIndexRegOffset == 0) {
		bIndexRegOffset = -1;
	}
	if (dwScale == 0) {
		dwScale = 1;
	}
	*(pbVMBlockCode) = bBaseRegOffset;
	*(pbVMBlockCode + 1) = bIndexRegOffset;
	*(DWORD*)(pbVMBlockCode + 2) = dwScale;
	*(DWORD*)(pbVMBlockCode + 6) = dwDisplacement;
	*(pbVMBlockCode + 10) = bSegReg;

	return 11;
}

BYTE WINAPI GprGetRegOffset(Int64 gprValue) {
	BYTE RegOffset = 0;
	switch (gprValue){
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

