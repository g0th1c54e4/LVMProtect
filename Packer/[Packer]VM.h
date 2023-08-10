#ifndef _LVMPROTECT_PACKER_VM
#define _LVMPROTECT_PACKER_VM

#include <Windows.h>
#include "../VMInstructionSet.h"


#define LVMPROTECT_BEGIN_SIGNATURE "\xEB\x11\x4C\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x42\x65\x67\x69\x6E\x00"
#define LVMPROTECT_BEGIN_SIGNATURE_SIZE 0x13
#define LVMPROTECT_END_SIGNATURE "\xEB\x0F\x4C\x56\x4D\x50\x72\x6F\x74\x65\x63\x74\x20\x45\x6E\x64\x00"
#define LVMPROTECT_END_SIGNATURE_SIZE 0x11

VOID WINAPI GetAllVMBlockSize32(DWORD64 qwStartAddress, DWORD64 lpBuffer, DWORD64 qwEndAddress, BOOL bFileType, DWORD& dwAllVMBlockSize);
VOID WINAPI SetVMBlock32(DWORD64 qwStartAddress, DWORD64 lpBuffer, PIMAGE_NT_HEADERS32 pNt, DWORD64 qwEndAddress, DWORD dwVMEntryAddress, DWORD64 lpVMBlockAreaBuffer, BOOL bFileType, DWORD dwVMBlockAreaBufferRVA);

DWORD g_dwAllVMBlockSize = 0;//所有VMBlock的大小总和



#endif