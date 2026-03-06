#include "vmtmanager.h"

VMTManager::VMTManager()
{
	memset(this, 0, sizeof(VMTManager));
}

VMTManager::VMTManager(uintptr_t* InstancePointer)
{
	Initialize(InstancePointer);
}
VMTManager::~VMTManager()
{
	UnHook();
}
int VMTManager::MethodCount(uintptr_t* InstancePointer)
{

	size_t i = 0;

	while (reinterpret_cast<uintptr_t*>(*InstancePointer)[i])
		i++;

	return i;
}
bool VMTManager::Initialize(uintptr_t* InstancePointer)
{
	// Store the instance pointers and such, and work out how big the table is
	Instance = InstancePointer;
	OriginalTable = (uintptr_t*)*InstancePointer;
	int VMTSize = MethodCount(InstancePointer);
	size_t TableBytes = VMTSize * 4;

	// Allocate some memory and copy the table
	CustomTable = (DWORD*)malloc(TableBytes + 8);
	if (!CustomTable) return false;
	memcpy((void*)CustomTable, (void*)OriginalTable, VMTSize * 4);

	// Change the pointer
	*InstancePointer = (DWORD)CustomTable;

	initComplete = true;
	return true;
}
bool VMTManager::Initialize(uintptr_t** InstancePointer)
{
	return Initialize(*InstancePointer);
}
DWORD VMTManager::HookMethod(DWORD NewFunction, int Index)
{
	if (initComplete)
	{
		CustomTable[Index] = NewFunction;
		return OriginalTable[Index];
	}
	else
		return NULL;
}
DWORD VMTManager::GetOriginalFunction(int Index)
{
	return OriginalTable[Index];
}
void VMTManager::UnHook()
{
	if (Instance)
	{
		Instance = OriginalTable;
	}
}