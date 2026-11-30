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
#include "[Packer]main.h"
using namespace std;

std::vector<PreAnalysis_FuncInfo> preAnalysisInfo;

int __cdecl main() {
	//                         请在x64环境下编译
	cout << "*        ___________________________________        *" << endl;
	cout << "*        |                                 |        *" << endl;
	cout << "*        |      欢迎使用 LVMProtect        |        *" << endl;
	cout << "*        |      Version:    [1.0.0]        |        *" << endl;
	cout << "*        |_________________________________|        *" << endl;
	cout << "* By LingMo\n* QQ:909656889\n  2023-08-10" << endl;
	cout << "* 在此特别感谢[小曾 QQ255788439]，[ChatGPT]以及[CSDN,看雪及吾爱等论坛各大VM技术文章]的帮助能够协助我编写此VM加壳器" << endl;
	cout << "* 目前仅可以对32位的exe文件进行VM虚拟化.(还没写重定位修复和64位程序的处理)" << endl;
	cout << "___________________________________________________________________________________________" << endl << endl;
	/* 首先进行壳程序的加载 */
	WCHAR szStub32Path[MAX_PATH] = { 0 };//32位壳程序的文件路径
	WCHAR szStub64Path[MAX_PATH] = { 0 };//64位壳程序的文件路径
	GetConfigMessage(L"bin_filepath_32", szStub32Path);
	GetConfigMessage(L"bin_filepath_64", szStub64Path);

	VMProcessMethodSwitch = GetProcessMethod();
	if (VMProcessMethodSwitch == TRUE) {
		cout << "[#][VM虚拟化处理模式]用户选择: All模式" << endl;
	}
	else {
		cout << "[#][VM虚拟化处理模式]用户选择: Sdk模式" << endl;
	}

	SignCertMethodSwitch = GetSignCertMethod();
	if (SignCertMethodSwitch == TRUE) {
		cout << "[#][是否忽略携带有数字签名的应用程序]用户选择: 是" << endl;
	}
	else {
		cout << "[#][是否忽略携带有数字签名的应用程序]用户选择: 否" << endl;
	}

	cout << "[#]正在加载壳程序中......" << endl;
	HANDLE hFile32 = 0, hFile64 = 0;
	IsLoad32StubFile = Load32StubFile(szStub32Path, &hFile32);
	IsLoad64StubFile = Load64StubFile(szStub64Path, &hFile64);
	cout << endl;
	if (IsLoad32StubFile == FALSE) {
		cout << "[!!!]因未能成功加载32位壳程序,该程序将无法处理32位程序。" << endl;
	}
	if (IsLoad64StubFile == FALSE) {
		cout << "[!!!]因未能成功加载64位壳程序,该程序将无法处理64位程序。" << endl;
	}

	cout << "[*]请输入需要加壳的程序的路径: ";
	//cout << "[*]请输入需要加壳的程序的路径: C:\\Users\\90965\\Desktop\\Old\\LMStub\\LVMProtect\\tmp.exe";
	CHAR szTargetFilePath[MAX_PATH] = { 0 };
	//CHAR szTargetFilePath[MAX_PATH] = "C:\\Users\\90965\\Desktop\\Old\\LMStub\\LVMProtect\\tmp.exe";
	cin.getline(szTargetFilePath, sizeof(szTargetFilePath));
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

	cout << "[#]请自行退出程序......" << endl;
	//while (1);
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
		PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD64)lpBuffer + pDos->e_lfanew);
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
			cout << "[+]预处理VM代码中......" << endl << endl;
			PIMAGE_SECTION_HEADER pFirstSection = IMAGE_FIRST_SECTION32(pNt);
			DWORD dwVMBlockNum = 0;
			for (int i = 0; i < pNt->FileHeader.NumberOfSections; i++) {
				if ((pFirstSection[i].Characteristics & IMAGE_SCN_CNT_CODE) != 0) {
					if (VMProcessMethodSwitch == TRUE) {
						LVMProtect_PreAnalysis_ALL((DWORD64)lpBuffer + pFirstSection[i].PointerToRawData, pFirstSection[i].PointerToRawData, pFirstSection[i].SizeOfRawData, (DWORD64)lpBuffer, pNt, (DWORD64)lpBuffer + (DWORD64)pFirstSection[i].PointerToRawData + (DWORD64)pFirstSection[i].SizeOfRawData, bFileType, g_dwAllVMBlockSize, dwVMBlockNum, &g_dwAllVCSehVMBlockSize, &preAnalysisInfo);
					}
					else {
						LVMProtect_PreAnalysis_SDK((DWORD64)lpBuffer + pFirstSection[i].PointerToRawData, pFirstSection[i].PointerToRawData, pFirstSection[i].SizeOfRawData, (DWORD64)lpBuffer, pNt, (DWORD64)lpBuffer + (DWORD64)pFirstSection[i].PointerToRawData + (DWORD64)pFirstSection[i].SizeOfRawData, bFileType, g_dwAllVMBlockSize, dwVMBlockNum, &g_dwAllVCSehVMBlockSize, &preAnalysisInfo);
					}
				}
			}
			g_dwAllVMBlockSize += DWALLVMBLOCKSIZE_TMPSIZE;
			g_dwAllVCSehVMBlockSize += DWALLVMBLOCKSIZE_TMPSIZE;
			cout << "[+]预处理VM代码完成" << endl;
			cout << "[#]即将进行VM虚拟化的VMBlock共有 " << dec << dwVMBlockNum << hex << " 个" << endl;
		}

		dwFileAlignValue = pNt->OptionalHeader.FileAlignment;
		HeapFree(GetProcessHeap(), NULL, lpBuffer);
	}//------------------------------------------

	cout << "[#]加壳操作即将开始......" << endl;
	//Sleep(1500);//延时1.5秒给用户看下信息

	if (bFileType == TRUE) {
		//开始进行64位程序的加壳操作
		cout << "[+]该程序为64位程序。" << endl;
		if (IsLoad64StubFile == TRUE) {
			g_dwStubOriginEntryPointOffest64 = GetStubOriginEntryPointOffest64(g_lpStubBuffer64, g_dwStubSize64);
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
			g_dwStubOriginEntryPointOffest32 = GetStubOriginEntryPointOffest32(g_lpStubBuffer32, g_dwStubSize32);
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
	PIMAGE_NT_HEADERS32 pNtStub = (PIMAGE_NT_HEADERS32)((DWORD64)lpStubBuffer + pDosStub->e_lfanew);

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
	DWORD dwFileZeroMemorySizeForVCSeh = Align(dwFileAlignValue, g_dwAllVCSehVMBlockSize) - g_dwAllVCSehVMBlockSize;

	
	//填充的内存大小
	LPVOID lpBuffer = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, dwFileSize + NewSectionSize + dwFillZeroMemorySize + g_dwAllVMBlockSize + dwFileZeroMemorySizeForVMBlock + g_dwAllVCSehVMBlockSize + dwFileZeroMemorySizeForVCSeh);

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
	PIMAGE_NT_HEADERS32 pNt = (PIMAGE_NT_HEADERS32)((DWORD64)lpBuffer + pDos->e_lfanew);

	if (pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR].VirtualAddress != 0) {
		//判断是否为.net程序，是.net程序则不进行加壳操作
		cout << "[-]此程序为.net程序。" << endl;
		HeapFree(GetProcessHeap(), NULL, lpBuffer);
		HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
		return FALSE;
	}
	if (pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_SECURITY].VirtualAddress != 0) {
		//判断是否有数字签名
		if (SignCertMethodSwitch == FALSE) {
			HeapFree(GetProcessHeap(), NULL, lpBuffer);
			HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
			return FALSE;
		}
	}
	if (pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG].VirtualAddress != 0) {
		//通过清零加载配置表以关闭SafeSEH功能
		LPVOID lpLoadConfigMem = (LPVOID)((DWORD64)lpBuffer + RVAToFOA32(pNt, pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG].VirtualAddress));
		
		IMAGE_LOAD_CONFIG_DIRECTORY32* load_config_dir = (IMAGE_LOAD_CONFIG_DIRECTORY32*)lpLoadConfigMem;

		memset(lpLoadConfigMem, 0, pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG].Size);
		pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG].VirtualAddress = 0;
		pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG].Size = 0;
		cout << "[+]已关闭SafeSEH保护。" << endl;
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
	IMAGE_SECTION_HEADER newSec_VMEngine = { 0 };
	BYTE pVMEngineSecName[8] = ".lvmp0";
	if (AddNewSection32(pNt, lpBuffer, FALSE, pVMEngineSecName, NewSectionSize + dwFillZeroMemorySize + g_dwAllVMBlockSize + dwFileZeroMemorySizeForVMBlock + g_dwAllVCSehVMBlockSize, &newSec_VMEngine) == FALSE) {
		return FALSE;
	}
	//IMAGE_SECTION_HEADER newSec_VMOpcode = { 0 };
	//BYTE pVMOpcodeSecName[8] = ".lvmp1";
	//if (AddNewSection32(pNt, lpBuffer, FALSE, pVMOpcodeSecName, g_dwAllVMBlockSize, &newSec_VMOpcode) == FALSE) {
	//	return FALSE;
	//}

	SHARE_INFO stub = { 0 };
	stub.OriginEntryPoint32 = pNt->OptionalHeader.ImageBase + pNt->OptionalHeader.AddressOfEntryPoint;
	stub.StubOriginEntryPointOffest = g_dwStubOriginEntryPointOffest32;
	stub.dwVMOpcodeAreaVA = pNt->OptionalHeader.ImageBase + newSec_VMEngine.VirtualAddress + NewSectionSize + dwFillZeroMemorySize;
	stub.dwVMOpcodeAreaSize = g_dwAllVMBlockSize + dwFileZeroMemorySizeForVMBlock;
	stub.dwVMEngineCodeAreaVA = pNt->OptionalHeader.ImageBase + newSec_VMEngine.VirtualAddress;
	stub.dwVMEngineCodeAreaSize = NewSectionSize + dwFillZeroMemorySize;
	RtlCopyMemory((LPVOID)GetExportFunctionAddress32(pNtStub, lpStubBuffer, SHARE_INFO_NAME, NULL), &stub, sizeof(SHARE_INFO));

	pNt->OptionalHeader.SizeOfImage = newSec_VMEngine.VirtualAddress + AlignSection(pNt, newSec_VMEngine.SizeOfRawData);
	cout << "[+]SizeOfImage已修改为: 0x" << pNt->OptionalHeader.SizeOfImage << endl;
	if (pSecReloc != 0) {
		RepairReloc32(pNtStub, lpStubBuffer, pSecText->VirtualAddress, pNt->OptionalHeader.ImageBase, newSec_VMEngine.VirtualAddress, pSecText);
		cout << "[+]已完成重定位修复。" << endl;
	}

	if ((pNt->FileHeader.Characteristics & IMAGE_FILE_DLL) == 0) {
		//处理VMBlock ----------------------------------------------------------------------
		cout << endl << "###########################################" << endl;
		cout << "[+]开始处理VM代码。" << endl << endl;
		DWORD64 lpVMBlockAreaBuffer = (DWORD64)lpBuffer + newSec_VMEngine.PointerToRawData + NewSectionSize + dwFillZeroMemorySize;//VMBlock在的拓展区块的地址
		DWORD64 lpVcSehVMBlockAreaBuffer = (DWORD64)lpBuffer + newSec_VMEngine.PointerToRawData + NewSectionSize + dwFillZeroMemorySize + g_dwAllVMBlockSize + dwFileZeroMemorySizeForVMBlock;
		DWORD dwVMBlockAreaBufferRVA = newSec_VMEngine.VirtualAddress + NewSectionSize + dwFillZeroMemorySize;
		memset((LPVOID)lpVMBlockAreaBuffer, 0xFF, g_dwAllVMBlockSize + dwFileZeroMemorySizeForVMBlock);
		DWORD dwVMStartFuncAddr = 0;
		GetExportFunctionAddress32(pNtStub, (LPVOID)lpStubBuffer, "VMEntry", &dwVMStartFuncAddr);
		dwVMStartFuncAddr = dwVMStartFuncAddr - pSecText->VirtualAddress + newSec_VMEngine.VirtualAddress + pNt->OptionalHeader.ImageBase;
		PIMAGE_SECTION_HEADER pFirstSection = IMAGE_FIRST_SECTION32(pNt);
		DWORD dwVMBlockNum = 0;

		LVMProtect_WriteVMCode((DWORD64)lpBuffer, pNt, dwVMStartFuncAddr, lpVMBlockAreaBuffer, FALSE, dwVMBlockAreaBufferRVA, dwVMBlockNum, lpVcSehVMBlockAreaBuffer, &preAnalysisInfo);
		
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
	RtlCopyMemory((LPVOID)((DWORD64)lpBuffer + newSec_VMEngine.PointerToRawData), (LPVOID)((DWORD64)lpStubBuffer + RVAToFOA32(pNtStub, (DWORD)pSecText->VirtualAddress)), NewSectionSize);

	pNt->OptionalHeader.AddressOfEntryPoint = newSec_VMEngine.VirtualAddress + stub.StubOriginEntryPointOffest;
	cout << "[+]新的程序入口点为: 0x" << pNt->OptionalHeader.AddressOfEntryPoint << endl;

	dwFileSize = dwFileSize + NewSectionSize + dwFillZeroMemorySize + g_dwAllVMBlockSize + dwFileZeroMemorySizeForVMBlock + g_dwAllVCSehVMBlockSize + dwFileZeroMemorySizeForVCSeh;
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
	PIMAGE_NT_HEADERS64 pNtStub = (PIMAGE_NT_HEADERS64)((DWORD64)lpStubBuffer + pDosStub->e_lfanew);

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
	PIMAGE_NT_HEADERS64 pNt = (PIMAGE_NT_HEADERS64)((DWORD64)lpBuffer + pDos->e_lfanew);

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
		if (SignCertMethodSwitch == FALSE) {
			HeapFree(GetProcessHeap(), NULL, lpBuffer);
			HeapFree(GetProcessHeap(), NULL, lpStubBuffer);
			return FALSE;
		}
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
	RtlCopyMemory((LPVOID)((DWORD64)lpBuffer + pNewSec->PointerToRawData), (LPVOID)((DWORD64)lpStubBuffer + RVAToFOA64(pNtStub, (DWORD)pSecText->VirtualAddress)), NewSectionSize);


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

BOOL WINAPI AddNewSection32(PIMAGE_NT_HEADERS32 pNt, LPVOID lpBuffer, BOOL bFileType, BYTE* pSecName, DWORD dwSecSize, PIMAGE_SECTION_HEADER pSecRetn) {
	cout << "[+]添加新区块: [" << pSecName << "]" << endl;
	if (CheckSectionTableSpace(lpBuffer, 1, bFileType) == FALSE){
		return FALSE;
	}
	PIMAGE_SECTION_HEADER pSection = IMAGE_FIRST_SECTION32(pNt);
	memset(&pSection[pNt->FileHeader.NumberOfSections + 1], 0, sizeof(IMAGE_SECTION_HEADER));
	PIMAGE_SECTION_HEADER pNewSec = &pSection[pNt->FileHeader.NumberOfSections];
	PIMAGE_SECTION_HEADER pLastSec = &pSection[pNt->FileHeader.NumberOfSections - 1];

	IMAGE_SECTION_HEADER newSec = { 0 };
	RtlCopyMemory(&newSec.Name, pSecName, sizeof(pSecName));
	newSec.Characteristics = IMAGE_SCN_CNT_CODE | IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_READ | IMAGE_SCN_MEM_WRITE | IMAGE_SCN_CNT_INITIALIZED_DATA;
	cout << "[+]区块 [" << pSecName << "] Characteristics: 0x" << newSec.Characteristics << endl;
	newSec.VirtualAddress = AlignSection(pNt, pLastSec->VirtualAddress + pLastSec->Misc.VirtualSize);
	cout << "[+]区块 [" << pSecName << "] VirtualAddress: 0x" << newSec.VirtualAddress << endl;
	newSec.Misc.VirtualSize = dwSecSize;
	cout << "[+]区块 [" << pSecName << "] VirtualSize: 0x" << newSec.Misc.VirtualSize << endl;
	newSec.PointerToRawData = AlignFile(pNt, pLastSec->PointerToRawData + pLastSec->SizeOfRawData);
	cout << "[+]区块 [" << pSecName << "] PointerToRawData: 0x" << newSec.PointerToRawData << endl;
	newSec.SizeOfRawData = AlignFile(pNt, dwSecSize);
	cout << "[+]区块 [" << pSecName << "] SizeOfRawData: 0x" << newSec.SizeOfRawData << endl;
	RtlCopyMemory(pNewSec, &newSec, sizeof(IMAGE_SECTION_HEADER));
	pNt->FileHeader.NumberOfSections++;
	cout << "[+]区块 [" << pSecName << "] 添加完毕! 当前区块数有 " << dec << pNt->FileHeader.NumberOfSections << " 个。" << hex << endl;
	
	RtlCopyMemory(pSecRetn, &newSec, sizeof(IMAGE_SECTION_HEADER));

	return TRUE;
}