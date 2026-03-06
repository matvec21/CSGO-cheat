#include "hacks.h"
#include "Interfaces.h"
#include "gameevents.h"

float Expire() { return I::Globals->curtime + 2.f; }

void GameEventListener::HookEvents()
{
	RegisterEvent("item_pickup");
	RegisterEvent("player_footstep");
	RegisterEvent("player_falldamage");
	RegisterEvent("door_moving");
	RegisterEvent("silencer_on");
	RegisterEvent("silencer_off");
	RegisterEvent("weapon_zoom");
	RegisterEvent("weapon_reload");
	RegisterEvent("weapon_fire");
	RegisterEvent("bullet_impact");
	RegisterEvent("bomb_begindefuse");
	//RegisterEvent("bomb_abortdefuse");
	RegisterEvent("bomb_beginplant");
	//RegisterEvent("bomb_abortplant");
	//RegisterEvent("bomb_dropped");
	//RegisterEvent("bomb_planted");
	RegisterEvent("player_hurt");

	//RegisterEvent("client_disconnect");
}

void GameEventListener::UnHook()
{
	I::GameEvents->RemoveListener(this);
}

void GameEventListener::RegisterEvent(const char * name)
{
	I::GameEvents->AddListener(this, name, false);
}

IClientEntity* EntFromEvent(IGameEvent* event)
{
	return I::EntityList->GetClientEntity(I::Engine->GetPlayerForUserID(event->GetInt("userid")));
}
IClientEntity* AttackerFromEvent(IGameEvent* event)
{
	return I::EntityList->GetClientEntity(I::Engine->GetPlayerForUserID(event->GetInt("attacker")));
}

void GameEventListener::FireGameEvent(IGameEvent* event)
{
	if (!event)
		return;

	const char* name = event->GetName();
	auto pEntity = EntFromEvent(event);

	//std::cout << name << "\n";
	if (strstr(name, "bullet_impact"))
		hacks::bullettracers(event);
	else if (strstr(name, "player_footstep"))
		Sounds.push_back({ pEntity, Expire(), "footstep", pEntity->GetVecOrigin() });
	else if (strstr(name, "item_pickup"))
		Sounds.push_back({ pEntity, Expire(), "item_pickup", pEntity->GetVecOrigin() });
	else if (strstr(name, "player_falldamage"))
		Sounds.push_back({ pEntity, Expire(), "         | falldamage", pEntity->GetVecOrigin() });
	else if (strstr(name, "door_moving"))
		Sounds.push_back({ pEntity, Expire(), "door_moving", pEntity->GetBonePosition(8) });
	else if (strstr(name, "silencer_on"))
		Sounds.push_back({ pEntity, Expire(), "silencer_on", pEntity->GetBonePosition(8) });
	else if (strstr(name, "silencer_off"))
		Sounds.push_back({ pEntity, Expire(), "silencer_off", pEntity->GetBonePosition(8) });
	else if (strstr(name, "weapon_zoom"))
		Sounds.push_back({ pEntity, Expire(), "zoom", pEntity->GetBonePosition(8) });
	else if (strstr(name, "weapon_fire"))
		Sounds.push_back({ pEntity, Expire(), "shoot", pEntity->GetBonePosition(8) });
	else if (strstr(name, "bomb_begindefuse"))
		Sounds.push_back({ pEntity, Expire(), "defuse", pEntity->GetBonePosition(8) });
	else if (strstr(name, "bomb_beginplant"))
		Sounds.push_back({ pEntity, Expire(), "plant", pEntity->GetBonePosition(8) });
	else if (strstr(name, "player_hurt")) {
		auto pLocal = I::EntityList->GetClientEntity(I::Engine->GetLocalPlayer());
		if (!pLocal) return;
		auto attacker = AttackerFromEvent(event);
		if (attacker != pLocal) return;

		bool headshot = 0;
		int hitgroup = event->GetInt("hitgroup");
		if (hitgroup == HITGROUP_HEAD) headshot = 1;

		Vector3 pos = pEntity->GetBonePosition(8);
		pos.x += Math::RandomInt(-50, 50);
		pos.y += Math::RandomInt(-50, 50);
		pos.z += Math::RandomInt(-50, 10);
		Hurts.push_back({ Expire(), pEntity->GetHealth() - event->GetInt("health"), pos, headshot });
	}
}

int GameEventListener::GetEventDebugID(void)
{
	return EVENT_DEBUG_ID_INIT;
}

void GameEventListener::PaintTraverse() {
	for (int i = 0; i < Sounds.size(); i++) {
		if (Sounds[i].expireTime < I::Globals->curtime) {
			Sounds.erase(Sounds.begin() + i);
			continue;
		}
		Vector3 origin = Sounds[i].origin;
		Vector3 src;
		render::world2screen(origin, src);
		I::Surface->DrawColoredCircle(src.x, src.y, 5, 255, 255, 0, 255);
		render::draw_text(Vector3(src.x + 10, src.y, 0), (char*)Sounds[i].soundName, Color(255, 255, 0, 100), 5);
	}
	for (int i = 0; i < Hurts.size(); i++) {
		if (Hurts[i].expireTime < I::Globals->curtime) {
			Hurts.erase(Hurts.begin() + i);

			continue;
		}
		char damage_str[128];
		if (!Hurts[i].head) sprintf(damage_str, "%i", Hurts[i].damage);
		else sprintf(damage_str, "HEADSHOT! %i", Hurts[i].damage);

		Vector3 origin = Hurts[i].origin;
		Vector3 src;
		render::world2screen(origin, src);
		render::draw_text(src, damage_str, Color(Hurts[i].damage * 2.55, 255 - Hurts[i].damage * 2.55, 0, 255), 26);
	}
}