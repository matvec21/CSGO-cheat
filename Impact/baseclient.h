#pragma once
#include "definitions.h"

class RecvTable;
struct CRecvProxyData;

typedef void(*RecvVarProxyFn) (const CRecvProxyData*, void*, void*);

enum SendPropType : int {
	DPT_Int = 0,
	DPT_Float,
	DPT_Vector,
	DPT_VectorXY,
	DPT_String,
	DPT_Array,
	DPT_DataTable,
	DPT_Int64,
	DPT_NUMSendPropTypes
};

class RecvProp {
public:
	char* m_pVarName;
	SendPropType m_RecvType;
	int m_Flags;
	int m_StringBufferSize;
	bool m_bInsideArray;
	const void* m_pExtraData;
	RecvProp* m_pArrayProp;
	void* m_ArrayLengthProxy;
	void* m_ProxyFn;
	void* m_DataTableProxyFn;
	RecvTable* m_pDataTable;
	int m_Offset;
	int m_ElementStride;
	int m_nElements;
	const char* m_pParentArrayPropName;
};

class RecvTable {
public:
	RecvProp* m_pProps;
	int m_nProps;
	void* m_pDecoder;
	char* m_pNetTableName;
	bool m_bInitialized;
	bool m_bInMainList;
};

struct DVariant {
	union {
		float m_Float;
		long m_Int;
		char* m_pString;
		void* m_pData;
		float m_Vector[3];
		int64_t m_Int64;
	};

	int	m_Type;
};

struct CRecvProxyData {
	const RecvProp* m_pRecvProp;
	DVariant m_Value;
	int m_iElement;
	int m_ObjectID;
};

class IClientNetworkable;

typedef IClientNetworkable* (*CreateClientClassFn)(int entnum, int serialNum);
typedef IClientNetworkable* (*CreateEventFn)();

class ClientClass
{
public:
	CreateClientClassFn      m_pCreateFn;
	CreateEventFn            m_pCreateEventFn;
	char*                    m_pNetworkName;
	RecvTable*               m_pRecvTable;
	ClientClass*             m_pNext;
	ClassId                  m_ClassID;
};
class CGlobalVarsBase;
class CreateInterfaceFn1;

class IBaseClientDLL
{
public:
	virtual int             Connect(CreateInterfaceFn1 appSystemFactory, CGlobalVarsBase *pGlobals) = 0;
	virtual int             Disconnect(void) = 0;
	virtual int             Init(CreateInterfaceFn1 appSystemFactory, CGlobalVarsBase *pGlobals) = 0;
	virtual void            PostInit() = 0;
	virtual void            Shutdown(void) = 0;
	virtual void            LevelInitPreEntity(char const* pMapName) = 0;
	virtual void            LevelInitPostEntity() = 0;
	virtual void            LevelShutdown(void) = 0;
	virtual ClientClass*    GetAllClasses(void) = 0;
	virtual int				HudVidInit(void) = 0;
	virtual void			HudProcessInput(bool bActive) = 0;
	virtual void			HudUpdate(bool bActive) = 0;
	virtual void			HudReset(void) = 0;
	virtual void			HudText(const char * message) = 0;
	virtual bool			ShouldDrawDropdownConsole() = 0;
	virtual void			IN_ActivateMouse(void) = 0;
	virtual void			IN_DeactivateMouse(void) = 0;
	virtual void			IN_Accumulate(void) = 0;
	virtual void			IN_ClearStates(void) = 0;
	virtual bool			IN_IsKeyDown(const char *name, bool& isdown) = 0;
	virtual void			CreateMove(int sequence_number, float input_sample_frametime, bool active) = 0;
	virtual int				GetSpriteSize(void) const = 0;
	virtual int				PlayerAudible(int) = 0;
	virtual void			InstallStringTableCallback(char const *tableName) = 0;
	virtual void			WriteSaveGameScreenshot(const char *pFilename) = 0;
	virtual void			EmitSentenceCloseCaption(char const *tokenstream) = 0;
	virtual void			EmitCloseCaption(char const *captionname, float duration) = 0;
	virtual bool			CanRecordDemo(char *errorMsg, int length) const = 0;
	virtual void			OnDemoRecordStart(char const* pDemoBaseName) = 0;
	virtual void			OnDemoRecordStop() = 0;
	virtual void			OnDemoPlaybackStart(char const* pDemoBaseName) = 0;
	virtual void			OnDemoPlaybackRestart(void) = 0;
	virtual void			OnDemoPlaybackStop() = 0;
	virtual void			SetDemoPlaybackHighlightXuid(unsigned long long, bool) = 0;
	virtual void			ShowHighlightSkippingMessage(bool, int, int, int) = 0;
	virtual void			RecordDemoPolishUserInput(int) = 0;
	virtual void			CacheReplayRagdolls(char const*, int) = 0;
	virtual void			GetReplayFactory(void) = 0;
	virtual void			ClearLocalPlayerReplayPtr(void) = 0;
	virtual int				GetScreenWidth() = 0;
	virtual int				GetScreenHeight() = 0;
	virtual void			WriteSaveGameScreenshotOfSize(const char *pFilename, int width, int height, bool bCreatePowerOf2Padded = false, bool bWriteVTF = false) = 0;
	virtual void			UpdateReplayScreenshotCache(void) = 0;
	virtual bool			GetPlayerView(Vector3 &playerView) = 0;
};