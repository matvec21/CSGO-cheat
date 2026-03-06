#pragma once

#include "imports.h"
#include "vector3.h"


class CUserCmd
{
public:
	virtual ~CUserCmd() {};
	//void*     CheckSum;
	int       command_number;     // 0x04
	int       tick_count;         // 0x08
	Vector3   viewangles;         // 0x0C
	Vector3   aimdirection;       // 0x18
	float     forwardmove;        // 0x24
	float     sidemove;           // 0x28
	float     upmove;             // 0x2C
	int       buttons;            // 0x30
	BYTE      impulse;            // 0x34
	int       weaponselect;       // 0x38
	int       weaponsubtype;      // 0x3C
	int       random_seed;        // 0x40
	short     mousedx;            // 0x44
	short     mousedy;            // 0x46
	bool      hasbeenpredicted;   // 0x48
	char      pad_0x4C[0x18];     // 0x4C
};

class CInput
{
public:
	char _pad0[0xAC];
	bool m_fCameraInterceptingMouse;
	bool m_fCameraInThirdPerson;
	bool m_fCameraMovingWithMouse;
	Vector3 m_vecCameraOffset;
	bool m_fCameraDistanceMove;
	int m_nCameraOldX;
	int m_nCameraOldY;
	int m_nCameraX;
	int m_nCameraY;
	bool m_CameraIsOrthographic;
	CUserCmd* m_pCommands;
	void* m_pVerifiedCommands;

	CUserCmd* GetUserCmd(int sequence_number)
	{
		return &m_pCommands[sequence_number % 150];
	}
}; //Size=0x00F4