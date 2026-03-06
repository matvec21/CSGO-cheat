#pragma once

#include "hacks.h"
#include "Interfaces.h"

void hacks::bullettracers(IGameEvent* event) {
	auto index = I::Engine->GetPlayerForUserID(event->GetInt("userid"));
	auto pEntity = static_cast<IClientEntity*>(I::EntityList->GetClientEntity(index));
	if (!pEntity)
		return;

	Vector3 position(event->GetFloat("x"), event->GetFloat("y"), event->GetFloat("z"));

	Ray_t ray;
	ray.Init(pEntity->GetBonePosition(8), position);
	CTraceFilter filter;
	filter.pSkip = pEntity;
	CGameTrace tr;
	I::EngineTrace->TraceRay(ray, MASK_SHOT, &filter, &tr);

	Color color = (tr.hit_entity && tr.hit_entity->GetClientClass()->m_ClassID == ClassId::CCSPlayer) ? Color(255, 0, 0, 220) : Color(100, 100, 100, 220);

	I::DebugOverlay->AddLineOverlay(pEntity->GetBonePosition(8), position, color.r, color.g, color.b, true, 5.f);
	I::DebugOverlay->AddBoxOverlay(position, Vector3(-2, -2, -2), Vector3(2, 2, 2), Vector3(0, 0, 0), 255, 0, 0, 127, 5.f);
}