#pragma once
#include "imports.h"

class VMTManager {
public:
	uintptr_t* Instance;
	uintptr_t* OriginalTable;
	DWORD* CustomTable;
	bool initComplete;
public:
	VMTManager();
	VMTManager(uintptr_t* ppdwClassBase);
	~VMTManager();
	int MethodCount(uintptr_t* InstancePointer);
	bool Initialize(uintptr_t* InstancePointer);
	bool Initialize(uintptr_t** InstancePointer);
	DWORD HookMethod(DWORD NewFunction, int Index);
	DWORD	GetOriginalFunction(int Index);
	void VMTManager::UnHook();
};