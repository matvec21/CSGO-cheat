#pragma once
#include "imports.h"
#include "vector3.h"

#define FLOW_OUTGOING	0
#define FLOW_INCOMING	1
#define MAX_FLOWS		2

typedef struct InputContextHandle_t__ *InputContextHandle_t;
struct client_textmessage_t;
struct model_t;
class SurfInfo;
class IMaterial;
class CSentence;
class CAudioSource;
class AudioState_t;
class ISpatialQuery;
class IMaterialSystem;
class CPhysCollide;
class IAchievementMgr;

class INetChannelInfo
{
public:
	enum {
		GENERIC = 0,    // must be first and is default group
		LOCALPLAYER,    // bytes for local player entity update
		OTHERPLAYERS,   // bytes for other players update
		ENTITIES,       // all other entity bytes
		SOUNDS,         // game sounds
		EVENTS,         // event messages
		USERMESSAGES,   // user messages
		ENTMESSAGES,    // entity messages
		VOICE,          // voice data
		STRINGTABLE,    // a stringtable update
		MOVE,           // client move cmds
		STRINGCMD,      // string command
		SIGNON,         // various signondata
		TOTAL,          // must be last and is not a real group
	};

	virtual const char  *GetName(void) const = 0;	            // get channel name
	virtual const char  *GetAddress(void) const = 0;            // get channel IP address as string
	virtual float       GetTime(void) const = 0;	            // current net time
	virtual float       GetTimeConnected(void) const = 0;	    // get connection time in seconds
	virtual int         GetBufferSize(void) const = 0;	        // netchannel packet history size
	virtual int         GetDataRate(void) const = 0;            // send data rate in byte/sec

	virtual bool        IsLoopback(void) const = 0;             // true if loopback channel
	virtual bool        IsTimingOut(void) const = 0;            // true if timing out
	virtual bool        IsPlayback(void) const = 0;             // true if demo playback

	virtual float       GetLatency(int flow) const = 0;         // current latency (RTT), more accurate but jittering
	virtual float		GetAvgLatency(int flow) const = 0;      // average packet latency in seconds
	virtual float       GetAvgLoss(int flow) const = 0;         // avg packet loss[0..1]
	virtual float       GetAvgChoke(int flow) const = 0;        // avg packet choke[0..1]
	virtual float       GetAvgData(int flow) const = 0;         // data flow in bytes/sec
	virtual float       GetAvgPackets(int flow) const = 0;      // avg packets/sec
	virtual int         GetTotalData(int flow) const = 0;       // total flow in/out in bytes
	virtual int         GetSequenceNr(int flow) const = 0;      // last send seq number
	virtual bool        IsValidPacket(int flow, int frame_number) const = 0;                // true if packet was not lost/dropped/chocked/flushed
	virtual float       GetPacketTime(int flow, int frame_number) const = 0;                // time when packet was send
	virtual int         GetPacketBytes(int flow, int frame_number, int group) const = 0;    // group size of this packet
	virtual bool        GetStreamProgress(int flow, int *received, int *total) const = 0;   // TCP progress if transmitting
	virtual float       GetTimeSinceLastReceived(void) const = 0;// get time since last recieved packet in seconds
	virtual	float       GetCommandInterpolationAmount(int flow, int frame_number) const = 0;
	virtual void		GetPacketResponseLatency(int flow, int frame_number, int *pnLatencyMsecs, int *pnChoke) const = 0;
	virtual void		GetRemoteFramerate(float *pflFrameTime, float *pflFrameTimeStdDeviation) const = 0;

	virtual float		GetTimeoutSeconds() const = 0;
};

class ISPSharedMemory;
class CGamestatsData;
class CSteamAPIContext;
struct Frustum_t;

typedef struct player_info_s
{
	int64_t __pad0;
	union {
		int64_t xuid;
		struct {
			int xuidlow;
			int xuidhigh;
		};
	};
	char name[128];
	int userid;
	char guid[33];
	unsigned int friendsid;
	char friendsname[128];
	bool fakeplayer;
	bool ishltv;
	unsigned int customfiles[4];
	unsigned char filesdownloaded;
}player_info_t;

class IEngineClient
{
public:
	virtual int                   GetIntersectingSurfaces(const model_t *model, const Vector3 &vCenter, const float radius, const bool bOnlyVisibleSurfaces, SurfInfo *pInfos, const int nMaxInfos) = 0;
	virtual Vector3                GetLightForPoint(const Vector3 &pos, bool bClamp) = 0;
	virtual IMaterial*            TraceLineMaterialAndLighting(const Vector3 &start, const Vector3 &end, Vector3 &diffuseLightColor, Vector3& baseColor) = 0;
	virtual const char*           ParseFile(const char *data, char *token, int maxlen) = 0;
	virtual bool                  CopyFile(const char *source, const char *destination) = 0;
	virtual void                  GetScreenSize(int& width, int& height) = 0;
	virtual void                  ServerCmd(const char *szCmdString, bool bReliable = true) = 0;
	virtual void                  ClientCmd(const char *szCmdString) = 0;
	virtual bool                  GetPlayerInfo(int ent_num, player_info_t *pinfo) = 0;
	virtual int                   GetPlayerForUserID(int userID) = 0;
	virtual client_textmessage_t* TextMessageGet(const char *pName) = 0; // 10
	virtual bool                  Con_IsVisible(void) = 0;
	virtual int                   GetLocalPlayer(void) = 0;
	virtual const model_t*        LoadModel(const char *pName, bool bProp = false) = 0;
	virtual float                 GetLastTimeStamp(void) = 0;
	virtual CSentence*            GetSentence(CAudioSource *pAudioSource) = 0; // 15
	virtual float                 GetSentenceLength(CAudioSource *pAudioSource) = 0;
	virtual bool                  IsStreaming(CAudioSource *pAudioSource) const = 0;
	virtual void                  GetViewAngles(Vector3& va) = 0;
	virtual void                  SetViewAngles(Vector3& va) = 0;
	virtual int                   GetMaxClients(void) = 0; // 20
	virtual   const char*         Key_LookupBinding(const char *pBinding) = 0;
	virtual const char*           Key_BindingForKey(int &code) = 0;
	virtual void                  Key_SetBinding(int, char const*) = 0;
	virtual void                  StartKeyTrapMode(void) = 0;
	virtual bool                  CheckDoneKeyTrapping(int &code) = 0;
	virtual bool                  IsInGame(void) = 0;
	virtual bool                  IsConnected(void) = 0;
	virtual bool                  IsDrawingLoadingImage(void) = 0;
	virtual void                  HideLoadingPlaque(void) = 0;
	virtual void                  Con_NPrintf(int pos, const char *fmt, ...) = 0; // 30
	virtual void                  Con_NXPrintf(const struct con_nprint_s *info, const char *fmt, ...) = 0;
	virtual int                   IsBoxVisible(const Vector3& mins, const Vector3& maxs) = 0;
	virtual int                   IsBoxInViewCluster(const Vector3& mins, const Vector3& maxs) = 0;
	virtual bool                  CullBox(const Vector3& mins, const Vector3& maxs) = 0;
	virtual void                  Sound_ExtraUpdate(void) = 0;
	virtual const char*           GetGameDirectory(void) = 0;
	virtual const VMatrix&        WorldToScreenMatrix() = 0;
	virtual const VMatrix&        WorldToViewMatrix() = 0;
	virtual int                   GameLumpVersion(int lumpId) const = 0;
	virtual int                   GameLumpSize(int lumpId) const = 0; // 40
	virtual bool                  LoadGameLump(int lumpId, void* pBuffer, int size) = 0;
	virtual int                   LevelLeafCount() const = 0;
	virtual ISpatialQuery*        GetBSPTreeQuery() = 0;
	virtual void                  LinearToGamma(float* linear, float* gamma) = 0;
	virtual float                 LightStyleValue(int style) = 0; // 45
	virtual void                  ComputeDynamicLighting(const Vector3& pt, const Vector3* pNormal, Vector3& color) = 0;
	virtual void                  GetAmbientLightColor(Vector3& color) = 0;
	virtual int                   GetDXSupportLevel() = 0;
	virtual bool                  SupportsHDR() = 0;
	virtual void                  Mat_Stub(IMaterialSystem *pMatSys) = 0; // 50
	virtual void                  GetChapterName(char *pchBuff, int iMaxLength) = 0;
	virtual char const*           GetLevelName(void) = 0;
	virtual char const*           GetLevelNameShort(void) = 0;
	virtual char const*           GetMapGroupName(void) = 0;
	virtual struct IVoiceTweak_s* GetVoiceTweakAPI(void) = 0;
	virtual void                  SetVoiceCasterID(unsigned int someint) = 0; // 56
	virtual void                  EngineStats_BeginFrame(void) = 0;
	virtual void                  EngineStats_EndFrame(void) = 0;
	virtual void                  FireEvents() = 0;
	virtual int                   GetLeavesArea(unsigned short *pLeaves, int nLeaves) = 0;
	virtual bool                  DoesBoxTouchAreaFrustum(const Vector3 &mins, const Vector3 &maxs, int iArea) = 0; // 60
	virtual int                   GetFrustumList(Frustum_t **pList, int listMax) = 0;
	virtual bool                  ShouldUseAreaFrustum(int i) = 0;
	virtual void                  SetAudioState(const AudioState_t& state) = 0;
	virtual int                   SentenceGroupPick(int groupIndex, char *name, int nameBufLen) = 0;
	virtual int                   SentenceGroupPickSequential(int groupIndex, char *name, int nameBufLen, int sentenceIndex, int reset) = 0;
	virtual int                   SentenceIndexFromName(const char *pSentenceName) = 0;
	virtual const char*           SentenceNameFromIndex(int sentenceIndex) = 0;
	virtual int                   SentenceGroupIndexFromName(const char *pGroupName) = 0;
	virtual const char*           SentenceGroupNameFromIndex(int groupIndex) = 0;
	virtual float                 SentenceLength(int sentenceIndex) = 0;
	virtual void                  ComputeLighting(const Vector3& pt, const Vector3* pNormal, bool bClamp, Vector3& color, Vector3 *pBoxColors = NULL) = 0;
	virtual void                  ActivateOccluder(int nOccluderIndex, bool bActive) = 0;
	virtual bool                  IsOccluded(const Vector3 &vecAbsMins, const Vector3 &vecAbsMaxs) = 0; // 74
	virtual int                   GetOcclusionViewId(void) = 0;
	virtual void*                 SaveAllocMemory(size_t num, size_t size) = 0;
	virtual void                  SaveFreeMemory(void *pSaveMem) = 0;
	virtual INetChannelInfo*      GetNetChannelInfo(void) = 0;
};