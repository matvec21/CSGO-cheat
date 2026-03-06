#pragma once
#include "getvfunc.h"

class IVPanel
{
public:
	const char *GetName(unsigned int vguiPanel)
	{
		typedef const char* (__thiscall* ooGetName)(void*, unsigned int);
		return getvfunc<ooGetName>(this, 36)(this, vguiPanel);
	}
};