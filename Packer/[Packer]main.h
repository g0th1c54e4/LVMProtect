#ifndef _LVMPROTECT_PACKER_MAIN
#define _LVMPROTECT_PACKER_MAIN


#include <Windows.h>


DWORD g_dwStubSize32 = 0;//32位壳程序的文件大小
DWORD g_dwStubSize64 = 0;//64位壳程序的文件大小
LPVOID g_lpStubBuffer32 = 0;//保存32位壳程序的内存地址
LPVOID g_lpStubBuffer64 = 0;//保存64位壳程序的内存地址
DWORD g_dwStubOriginEntryPointOffest32 = 0;//32位壳程序OEP的相对地址
DWORD g_dwStubOriginEntryPointOffest64 = 0;//64位壳程序OEP的相对地址

DWORD g_dwAllVMBlockSize = 0;//所有VMBlock的大小总和
DWORD g_dwAllVCSehVMBlockSize = 0;//所有VC-SEH函数的大小总和
#define DWALLVMBLOCKSIZE_TMPSIZE 0x500 //VMBlock的缓冲大小

BOOL IsLoad32StubFile = FALSE;
BOOL IsLoad64StubFile = FALSE;

BOOL VMProcessMethodSwitch = FALSE; //FALSE表示VM虚拟化的过程采用Sdk模式。TRUE表示VM虚拟化的过程采用All模式
BOOL SignCertMethodSwitch = FALSE; //FALSE表示不处理携带有数字签名的应用程序。TRUE表示强制为携带有数字签名的应用程序进行VM虚拟化

BOOL WINAPI Load32StubFile(WCHAR* szStubFilePath, HANDLE* hFile);
BOOL WINAPI Load64StubFile(WCHAR* szStubFilePath, HANDLE* hFile);
BOOL WINAPI PrePacker(LPCSTR lpFilePath);//预加壳处理
BOOL WINAPI Apply32bitPacker(HANDLE hFile, DWORD& dwFileSize, DWORD dwFileAlignValue, LPCSTR lpFilePath);
BOOL WINAPI Apply64bitPacker(HANDLE hFile, DWORD& dwFileSize, DWORD dwFileAlignValue, LPCSTR lpFilePath);
BOOL WINAPI AddNewSection32(PIMAGE_NT_HEADERS32 pNt, LPVOID lpBuffer, BOOL bFileType, BYTE* pSecName, DWORD dwSecSize, PIMAGE_SECTION_HEADER pSecRetn);

#endif