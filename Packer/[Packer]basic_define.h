#ifndef _LVMPROTECT_PACKER_BASIC_DEFINE
#define _LVMPROTECT_PACKER_BASIC_DEFINE

#include <Windows.h>

//通过NT头获取第一个区块头 32位
#define IMAGE_FIRST_SECTION32( ntheader ) ((PIMAGE_SECTION_HEADER)        \
    ((ULONG_PTR)(ntheader) +                                            \
     FIELD_OFFSET( IMAGE_NT_HEADERS32, OptionalHeader ) +                 \
     ((ntheader))->FileHeader.SizeOfOptionalHeader   \
    ))
//通过NT头获取第一个区块头 64位
#define IMAGE_FIRST_SECTION64( ntheader ) ((PIMAGE_SECTION_HEADER)        \
    ((ULONG_PTR)(ntheader) +                                            \
     FIELD_OFFSET( IMAGE_NT_HEADERS64, OptionalHeader ) +                 \
     ((ntheader))->FileHeader.SizeOfOptionalHeader   \
    ))

#define CONFIG_INI_FILE_PATHW L"D:\\LVMProtect\\LVMProtect_Config.ini"
//获取加壳程序的配置信息
VOID WINAPI GetConfigMessage(LPCWSTR lpKeyName, LPWSTR lpReturnedString);
//获取VM虚拟化处理方式
BOOL WINAPI GetProcessMethod(); 
//获取针对携带有数字签名的应用程序处理方式
BOOL WINAPI GetSignCertMethod(); 

//判断程序是否有合适的空间以插入新的区块项
BOOL WINAPI CheckSectionTableSpace(LPVOID lpBuffer, UINT uNumOfInsertSection, BOOL bFileType);

//获取壳程序OEP的相对地址
DWORD WINAPI GetStubOriginEntryPointOffest32(LPVOID lpBuffer, DWORD dwBufferSize);
DWORD WINAPI GetStubOriginEntryPointOffest64(LPVOID lpBuffer, DWORD dwBufferSize);

//删除壳程序的导出表信息（加壳完毕后调用）
VOID WINAPI RemoveStubExportTable32(PIMAGE_NT_HEADERS32 pNt, LPVOID lpStubBuffer);
VOID WINAPI RemoveStubExportTable64(PIMAGE_NT_HEADERS64 pNt, LPVOID lpStubBuffer);

//删除壳程序的调试表信息（加壳完毕后调用）
VOID WINAPI RemoveStubDebugTable32(PIMAGE_NT_HEADERS32 pNt, LPVOID lpStubBuffer);
VOID WINAPI RemoveStubDebugTable64(PIMAGE_NT_HEADERS64 pNt, LPVOID lpStubBuffer);

//根据NT头获取区块项
PIMAGE_SECTION_HEADER WINAPI GetSectionData32(PIMAGE_NT_HEADERS32 pNt, LPCSTR lpSectionName);
PIMAGE_SECTION_HEADER WINAPI GetSectionData64(PIMAGE_NT_HEADERS64 pNt, LPCSTR lpSectionName);

//数值对齐
DWORD WINAPI AlignSection(PIMAGE_NT_HEADERS32 pNt, DWORD Value);
DWORD WINAPI AlignFile(PIMAGE_NT_HEADERS32 pNt, DWORD Value);
DWORD WINAPI Align(DWORD dwAlignValue, DWORD Value);

//将RVA转换为FOA
DWORD WINAPI RVAToFOA32(PIMAGE_NT_HEADERS32 pNt, DWORD targetRVA);
DWORD WINAPI RVAToFOA64(PIMAGE_NT_HEADERS64 pNt, DWORD targetRVA);

//将FOA转换为RVA
DWORD WINAPI FOAToRVA32(PIMAGE_NT_HEADERS32 pNt, DWORD targetFOA);
DWORD WINAPI FOAToRVA64(PIMAGE_NT_HEADERS64 pNt, DWORD targetFOA);


//根据导出表获取对应的导出函数的地址
DWORD64 WINAPI GetExportFunctionAddress32(PIMAGE_NT_HEADERS32 pNt, LPVOID lpBuffer, LPCSTR lpTargetExportFunctionName, LPDWORD pdwOriginRVA);
DWORD64 WINAPI GetExportFunctionAddress64(PIMAGE_NT_HEADERS64 pNt, LPVOID lpBuffer, LPCSTR lpTargetExportFunctionName, LPDWORD pdwOriginRVA);

//重定位表修复
VOID WINAPI RepairReloc32(PIMAGE_NT_HEADERS32 pNt, LPVOID lpBuffer, DWORD dwOldCodeBase, DWORD dwNewImageBase, DWORD dwNewCodeBase, PIMAGE_SECTION_HEADER pSecLimit);
VOID WINAPI RepairReloc64(PIMAGE_NT_HEADERS64 pNt, LPVOID lpBuffer, DWORD dwOldCodeBase, DWORD64 dwNewImageBase, DWORD dwNewCodeBase, PIMAGE_SECTION_HEADER pSecLimit);

#endif