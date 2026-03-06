#include "imports.h"

extern DWORD WINAPI Thread(HMODULE hModule);

BOOL WINAPI DllMain(HMODULE hModule, DWORD dwReason, LPVOID lpReserved)
{
	if (dwReason == DLL_PROCESS_ATTACH) {
		if (hModule) {
			DisableThreadLibraryCalls(hModule);
		}
		CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Thread, hModule, 0, NULL);
	}
	return TRUE;
}
