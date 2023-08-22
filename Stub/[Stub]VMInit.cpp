#include <Windows.h>

#ifdef _WIN64
extern "C" {
	VOID WINAPI VMInit();
}
#else
VOID WINAPI VMInit();
#endif

VOID WINAPI VMBasicHandlerInit();
VOID WINAPI VMNormalHandlerInit();
VOID WINAPI VMControlHandlerInit();

DWORD JumpTable[255] = { 0 };

VOID WINAPI VMInit() {
	VMBasicHandlerInit();
	VMNormalHandlerInit();
	VMControlHandlerInit();
}