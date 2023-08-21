#ifndef _LVMPROTECT_PACKER_BEAENGINE_ASM
#define _LVMPROTECT_PACKER_BEAENGINE_ASM

DWORD64 WINAPI FindSDKFunctionHead(CONST DWORD64 qwLVMPBeginAddress, DWORD64 qwSectionStartAddress, DWORD dwSectionSize, BOOL bFileType);
//从区块开始定位，发现到LVMP起始标志时的最后一次发现push ebp的地址即为函数头地址

DWORD64 WINAPI FindSDKFunctionTail(CONST DWORD64 qwLVMPBeginAddress, DWORD64 qwSectionStartAddress, DWORD dwSectionSize, BOOL bFileType);
//从LVMP起始标志开始定位，发现到retn即为函数尾地址

#endif