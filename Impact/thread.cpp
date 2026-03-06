#include "imports.h"
#include "hooks.h"
#include "Interfaces.h"

DWORD WINAPI Thread(HMODULE hModule)
{
	AllocConsole();
	freopen("CONOUT$", "w", stdout);
	std::cout << "------------------------- Impact -------------------------\n";

	hooks::Apply();

	while (1) {
		Sleep(100);
		if (GetAsyncKeyState(VK_INSERT) & 1) {
			std::cout << "INJECTED!" << "\n";
		}
		if (GetAsyncKeyState(VK_END) & 1) { break; }
	}

	std::cout << "Rejected!\n";
	hooks::Reject();
	FreeConsole();
	FreeLibraryAndExitThread(hModule, 0);
	return TRUE;
}