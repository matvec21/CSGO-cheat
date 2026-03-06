#pragma once

#include "Interfaces.h"
#include "definitions.h"
#include "cliententity.h"
#include "hacks.h"

extern RecvProp * pProp;

// Store the original proxy functions.
RecvVarProxyFn fnSequenceProxyFn = NULL;
// Function to fix sequences for certain models.
void FixViewModelSequence(const CRecvProxyData * pDataConst, void * pStruct, void * pOut) {
	// Make the incoming data editable.
	CRecvProxyData * pData = const_cast <CRecvProxyData *> (pDataConst);
	// Confirm that we are replacing our view model and not someone elses.
	IClientEntity* pViewModel = (IClientEntity *)pStruct;
	if (pViewModel) {
		IClientEntity * pOwner = I::EntityList->GetClientEntityFromHandle(pViewModel->GetOwner());
		// Compare the owner entity of this view model to the local player entity.
		if (pOwner && pOwner->GetIndex() == I::Engine->GetLocalPlayer()) {
			// Get the filename of the current view model.
			const model_t* pModel = I::ModelInfo->GetModel(*pViewModel->GetModelIndex());
			const char * szModel = I::ModelInfo->GetModelName(pModel);
			// Store the current sequence.
			int m_nSequence = pData->m_Value.m_Int;
			if (!strcmp(szModel, "models/weapons/v_knife_butterfly.mdl")) {
				// Fix animations for the Butterfly Knife.
				switch (m_nSequence) {
				case SEQUENCE_DEFAULT_DRAW:
					m_nSequence = Math::RandomInt(SEQUENCE_BUTTERFLY_DRAW, SEQUENCE_BUTTERFLY_DRAW2); break;
				case SEQUENCE_DEFAULT_LOOKAT01:
					m_nSequence = Math::RandomInt(SEQUENCE_BUTTERFLY_LOOKAT01, SEQUENCE_BUTTERFLY_LOOKAT03); break;
				default:
					m_nSequence++;
				}
			}
			else if (!strcmp(szModel, "models/weapons/v_knife_falchion_advanced.mdl")) {
				// Fix animations for the Falchion Knife.
				switch (m_nSequence) {
				case SEQUENCE_DEFAULT_IDLE2:
					m_nSequence = SEQUENCE_FALCHION_IDLE1; break;
				case SEQUENCE_DEFAULT_HEAVY_MISS1:
					m_nSequence = Math::RandomInt(SEQUENCE_FALCHION_HEAVY_MISS1, SEQUENCE_FALCHION_HEAVY_MISS1_NOFLIP); break;
				case SEQUENCE_DEFAULT_LOOKAT01:
					m_nSequence = Math::RandomInt(SEQUENCE_FALCHION_LOOKAT01, SEQUENCE_FALCHION_LOOKAT02); break;
				case SEQUENCE_DEFAULT_DRAW:
				case SEQUENCE_DEFAULT_IDLE1:
					break;
				default:
					m_nSequence--;
				}
			}
			else if (!strcmp(szModel, "models/weapons/v_knife_push.mdl")) {
				// Fix animations for the Shadow Daggers.
				switch (m_nSequence) {
				case SEQUENCE_DEFAULT_IDLE2:
					m_nSequence = SEQUENCE_DAGGERS_IDLE1; break;
				case SEQUENCE_DEFAULT_LIGHT_MISS1:
				case SEQUENCE_DEFAULT_LIGHT_MISS2:
					m_nSequence = Math::RandomInt(SEQUENCE_DAGGERS_LIGHT_MISS1, SEQUENCE_DAGGERS_LIGHT_MISS5); break;
				case SEQUENCE_DEFAULT_HEAVY_MISS1:
					m_nSequence = Math::RandomInt(SEQUENCE_DAGGERS_HEAVY_MISS2, SEQUENCE_DAGGERS_HEAVY_MISS1); break;
				case SEQUENCE_DEFAULT_HEAVY_HIT1:
				case SEQUENCE_DEFAULT_HEAVY_BACKSTAB:
				case SEQUENCE_DEFAULT_LOOKAT01:
					m_nSequence += 3; break;
				case SEQUENCE_DEFAULT_DRAW:
				case SEQUENCE_DEFAULT_IDLE1:
					break;
				default:
					m_nSequence += 2;
				}
			}
			else if (!strcmp(szModel, "models/weapons/v_knife_survival_bowie.mdl")) {
				// Fix animations for the Bowie Knife.
				switch (m_nSequence) {
				case SEQUENCE_DEFAULT_DRAW:
				case SEQUENCE_DEFAULT_IDLE1:
					break;
				case SEQUENCE_DEFAULT_IDLE2:
					m_nSequence = SEQUENCE_BOWIE_IDLE1; break;
				default:
					m_nSequence--;
				}
			}
			else if (!strcmp(szModel, "models/weapons/v_knife_widowmaker.mdl")) {
				switch (m_nSequence) {
				case SEQUENCE_DEFAULT_LOOKAT01:
					m_nSequence = Math::RandomInt(14, 15);
				}
			}
			else if (!strcmp(szModel, "models/weapons/v_knife_survival_bowie.mdl")) {
				switch (m_nSequence) {
				case SEQUENCE_DEFAULT_LOOKAT01:
					m_nSequence = 11; break;
				case SEQUENCE_DEFAULT_HEAVY_MISS1:
					m_nSequence = 6; break;
				case SEQUENCE_DEFAULT_IDLE2:
					m_nSequence = 1; break;
				}
			}
			else if (!strcmp(szModel, "models/weapons/v_knife_ursus.mdl")) {
				switch (m_nSequence) {
				case SEQUENCE_DEFAULT_LOOKAT01:
					m_nSequence = Math::RandomInt(13, 14); break;
				case SEQUENCE_DEFAULT_HEAVY_MISS1:
					m_nSequence = 10; break;
				case SEQUENCE_DEFAULT_LIGHT_MISS1:
				case SEQUENCE_DEFAULT_LIGHT_MISS2:
					m_nSequence = 5; break;
				case SEQUENCE_DEFAULT_IDLE1:
					m_nSequence = 2; break;
				}
			}
			else if (!strcmp(szModel, "models/weapons/v_knife_skeleton.mdl")) {
				switch (m_nSequence) {
				case SEQUENCE_DEFAULT_LOOKAT01:
					m_nSequence = Math::RandomInt(13, 14); break;
				case SEQUENCE_DEFAULT_HEAVY_MISS1:
					m_nSequence = 10; break;
				case SEQUENCE_DEFAULT_LIGHT_MISS1:
				case SEQUENCE_DEFAULT_LIGHT_MISS2:
					m_nSequence = 5; break;
				case SEQUENCE_DEFAULT_IDLE1:
					m_nSequence = 2; break;
				case SEQUENCE_DEFAULT_DRAW:
					m_nSequence = Math::RandomInt(0, 1); break;
				}
			}
			else if (!strcmp(szModel, "models/weapons/v_knife_cord.mdl")) {
				switch (m_nSequence) {
				case SEQUENCE_DEFAULT_LOOKAT01:
					m_nSequence = Math::RandomInt(13, 14); break;
				case SEQUENCE_DEFAULT_HEAVY_MISS1:
					m_nSequence = 10; break;
				case SEQUENCE_DEFAULT_LIGHT_MISS1:
				case SEQUENCE_DEFAULT_LIGHT_MISS2:
					m_nSequence = 5; break;
				case SEQUENCE_DEFAULT_IDLE1:
					m_nSequence = 2; break;
				}
			}
			else if (!strcmp(szModel, "models/weapons/v_knife_canis.mdl")) {
				switch (m_nSequence) {
				case SEQUENCE_DEFAULT_LOOKAT01:
					m_nSequence = Math::RandomInt(13, 14); break;
				case SEQUENCE_DEFAULT_HEAVY_MISS1:
					m_nSequence = 10; break;
				case SEQUENCE_DEFAULT_LIGHT_MISS1:
				case SEQUENCE_DEFAULT_LIGHT_MISS2:
					m_nSequence = 5; break;
				case SEQUENCE_DEFAULT_IDLE1:
					m_nSequence = 2; break;
				}
			}
			else if (!strcmp(szModel, "models/weapons/v_knife_outdoor.mdl")) {
				switch (m_nSequence) {
				case SEQUENCE_DEFAULT_LOOKAT01:
					m_nSequence = Math::RandomInt(13, 14); break;
				case SEQUENCE_DEFAULT_HEAVY_MISS1:
					m_nSequence = 10; break;
				case SEQUENCE_DEFAULT_LIGHT_MISS1:
				case SEQUENCE_DEFAULT_LIGHT_MISS2:
					m_nSequence = 5; break;
				case SEQUENCE_DEFAULT_IDLE1:
					m_nSequence = 2; break;
				}
			}
			// Set the fixed sequence.
			pData->m_Value.m_Int = m_nSequence;
		}
	}
	// Call original function with the modified data.
	//	pProp->m_ProxyFn = fnSequenceProxyFn;
	fnSequenceProxyFn(pData, pStruct, pOut);
	//	return;
}