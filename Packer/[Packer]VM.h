#ifndef _LVMPROTECT_PACKER_VM
#define _LVMPROTECT_PACKER_VM
#include <Windows.h>
#include "[Packer]VMCodeWrite.h"

//VOID WINAPI GetAllVMBlockSize32(DWORD64 qwStartAddress, DWORD64 lpBuffer, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize);
//VOID WINAPI SetVMBlock32(DWORD64 qwStartAddress, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA);

VOID WINAPI LVMProtect_PreAnalysis_SDKFunction(DWORD64 qwSectionStartAddress, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize, DWORD& dwVMBlockNum, DWORD* dwVCSeh3FuncSize);
VOID WINAPI LVMProtect_WriteVMCode_SDKFunction(DWORD64 qwSectionStartAddress, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD& dwEchoVMBlockNum, DWORD64 lpVCSeh3VMBlockAreaBuffer);

VOID WINAPI LVMProtect_PreAnalysis_AllFunction(DWORD64 qwSectionStartAddress, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize, DWORD& dwVMBlockNum, DWORD* dwVCSeh3FuncSize);
VOID WINAPI LVMProtect_WriteVMCode_AllFunction(DWORD64 qwSectionStartAddress, DWORD dwSectionSize, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA, DWORD& dwEchoVMBlockNum, DWORD64 lpVCSeh3VMBlockAreaBuffer);


extern DWORD WINAPI VMOpcodeProcessor(DISASM* pConDisasm, BYTE* pbVMBlockCode, BOOL onlyReturnLenght);


#endif