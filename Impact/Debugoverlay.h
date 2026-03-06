#pragma once
#include "vector3.h"
#include "getvfunc.h"

class CDebugOverlay
{
public:/*
	   void AddEntityTextOverlay(int ent_index, int line_offset, float flDuration, int r, int g, int b, int a, const char *text);
	   void AddBoxOverlay(const Vector3& origin, const Vector3& mins, const Vector3& max, const Vector3& angles, int r, int g, int b, int a, float flDuration);
	   void AddSphereOverlay(const Vector3& vOrigin, float flRadius, int nTheta, int nPhi, int r, int g, int b, int a, float flDuration);
	   void AddSweptBoxOverlay(const Vector3& start, const Vector3& end, const Vector3& mins, const Vector3& max, const Vector3& angles, int r, int g, int b, int a, float flDuration);
	   void AddGridOverlay(const Vector3& vPos);
	   void AddLineOverlay(const Vector3& origin, const Vector3& dest, int r, int g, int b, int a, bool noDepthTest, float flDuration);
	   void AddTriangleOverlay(const Vector3& p1, const Vector3& p2, const Vector3 &p3, int r, int g, int b, int a, bool noDepthTest, float flDuration);
	   void AddTextOverlay(const Vector3& origin, float flDuration, const char *text);
	   void AddTextOverlay(const Vector3& origin, int line_offset, float flDuration, const char *text);
	   void AddTextOverlay(const Vector3& origin, int line_offset, float flDuration, float alpha, const char *text);
	   void AddTextOverlay(const Vector3& origin, int line_offset, float flDuration, float r, float g, float b, float alpha, const char *text);
	   void AddScreenTextOverlay(float flXPos, float flYPos, float flDuration, int r, int g, int b, int a, const char *text);
	   void AddTextOverlay(const Vector3& textPos, float duration, float alpha, const char *text);
	   void Draw3DOverlays(void);*/
	void AddLineOverlay(const Vector3& origin, const Vector3& dest, int r, int g, int b, bool noDepthTest, float duration)
	{
		typedef void(__thiscall* AddLineOverlay_t)(void*, const Vector3&, const Vector3&, int, int, int, bool, float);
		return getvfunc< AddLineOverlay_t >(this, 5)(this, origin, dest, r, g, b, noDepthTest, duration);
	}
	void AddBoxOverlay(const Vector3& origin, const Vector3& mins, const Vector3& max, const Vector3& angles, int r, int g, int b, int a, float flDuration)
	{
		typedef void(__thiscall* AddLineOverlay_t)(void*, const Vector3&, const Vector3&, const Vector3&, const Vector3&, int, int, int, int, float);
		return getvfunc< AddLineOverlay_t >(this, 1)(this, origin, mins, max, angles, r, g, b, a, flDuration);
	}
	void AddTextOverlay(const Vector3& origin, float flDuration, const char *text)
	{
		typedef void(__thiscall* AddLineOverlay_t)(void*, const Vector3&, float, const char*);
		return getvfunc< AddLineOverlay_t >(this, 7)(this, origin, flDuration, text);
	}
};