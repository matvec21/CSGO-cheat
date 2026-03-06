/*
#pragma once

#include "eventlistener.h"
#include "Interfaces.h"
#include "hacks.h"

class CGameEventListener : public _IGameEventListener2 {
private:
	std::string szEventName;
public:
	CGameEventListener() : szEventName("") {}
	CGameEventListener(const std::string& szGameEventName) : szEventName(szGameEventName)
	{
		//Register game event listener

		this->RegListener();
		//	ExitError("CGameEventListener::RegListener() failed");
	}

	virtual void HandleGameEvent(IGameEvent *pEvent)
	{
		if (pEvent) {
			const char* eventname = pEvent->GetName();
			if (strcmp(eventname, "bullet_impact") == 0) {
				hacks::bullettracers(pEvent);
			}
			else if (strcmp(eventname, "player_hurt") == 0) {
				int dmg_e = pEvent->GetInt("dmg_health");
				std::cout << dmg_e << " dmg\n";
				return;
				int id = pEvent->GetInt("userid");
				Vector3 pos = I::EntityList->GetClientEntity(id)->GetVecOrigin();
				char dmg[10];
				sprintf(dmg, "%i", dmg_e);
				std::cout << dmg_e << "\n";
				I::DebugOverlay->AddTextOverlay(pos, 5.f, dmg);
			}
		}
	}

	virtual int IndicateEventHandling(void)
	{
		//Indicate whether 'HandleGameEvent()' shall get called or not

		return CEL_PROCEED_EVENT_HANDLING;
	}

	bool RegListener(void)
	{
		//Register game event listener

		if (!I::GameEvents)
			return false;

		if (!this->szEventName.length())
			return false;

		return I::GameEvents->AddListener(this, this->szEventName.c_str(), false);
	}
};*/