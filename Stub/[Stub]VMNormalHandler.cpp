#include <Windows.h>
#include "../VMInstructionSet.h"

extern DWORD JumpTable[255];
extern VOID WINAPI VMNormalHandlerInit();

#ifdef _WIN64
extern "C" {

}
#else

#endif

extern VOID WINAPI VMNormalHandlerInit() {
	JumpTable[1] = 0x00401000;
	return;
}