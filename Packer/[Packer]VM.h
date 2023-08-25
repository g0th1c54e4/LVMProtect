#ifndef _LVMPROTECT_PACKER_VM
#define _LVMPROTECT_PACKER_VM
#include <Windows.h>
#include "[Packer]VMCodeWrite.h"

//VOID WINAPI GetAllVMBlockSize32(DWORD64 qwStartAddress, DWORD64 lpBuffer, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize);
//VOID WINAPI SetVMBlock32(DWORD64 qwStartAddress, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA);

VOID WINAPI GetAllVMBlockSize32_Function(DWORD64 qwSectionStartAddress,DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize);
VOID WINAPI LVMProtect_Function(DWORD64 qwSectionStartAddress, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD& dwEchoVMBlockNum);

extern DWORD WINAPI VMOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);
DWORD g_dwAllVMBlockSize = 0;//所有VMBlock的大小总和

#endif