#include "hacks.h"
#include "Interfaces.h"

namespace Math {
	int RandomInt(int nMin, int nMax) {
		return (std::rand() % (nMax - nMin + 1) + nMin);
	}

	void NormalizeAngles(Vector3& angle)
	{
		while (angle.x > 89.0f)
			angle.x -= 180.f;

		while (angle.x < -89.0f)
			angle.x += 180.f;

		while (angle.y > 180.f)
			angle.y -= 360.f;

		while (angle.y < -180.f)
			angle.y += 360.f;

		angle.z = 0;
	}

	void ClampAngles(Vector3& angle)
	{
		if (angle.y > 180.0f)
			angle.y = 180.0f;
		else if (angle.y < -180.0f)
			angle.y = -180.0f;

		if (angle.x > 89.0f)
			angle.x = 89.0f;
		else if (angle.x < -89.0f)
			angle.x = -89.0f;

		angle.z = 0;
	}

	void CorrectMovement(Vector3 vOldAngles, CUserCmd* pCmd, float fOldForward, float fOldSidemove)
	{
		// side/forward move correction
		float deltaView;
		float f1;
		float f2;

		if (vOldAngles.y < 0.f)
			f1 = 360.0f + vOldAngles.y;
		else
			f1 = vOldAngles.y;

		if (pCmd->viewangles.y < 0.0f)
			f2 = 360.0f + pCmd->viewangles.y;
		else
			f2 = pCmd->viewangles.y;

		if (f2 < f1)
			deltaView = abs(f2 - f1);
		else
			deltaView = 360.0f - abs(f1 - f2);

		deltaView = 360.0f - deltaView;

		pCmd->forwardmove = cos(DEG2RAD(deltaView)) * fOldForward + cos(DEG2RAD(deltaView + 90.f)) * fOldSidemove;
		pCmd->sidemove = sin(DEG2RAD(deltaView)) * fOldForward + sin(DEG2RAD(deltaView + 90.f)) * fOldSidemove;
	}

	float GetFov(Vector3& viewAngle, Vector3& aimAngle)
	{
		Vector3 delta = aimAngle - viewAngle;
		NormalizeAngles(delta);

		return sqrtf(powf(delta.x, 2.0f) + powf(delta.y, 2.0f));
	}

	void VectorAngles(const Vector3& forward, Vector3 &angles)
	{
		float	tmp, yaw, pitch;

		if (forward[1] == 0 && forward[0] == 0)
		{
			yaw = 0;
			if (forward[2] > 0)
				pitch = 270;
			else
				pitch = 90;
		}
		else
		{
			yaw = (atan2(forward[1], forward[0]) * 180 / M_PI);
			if (yaw < 0)
				yaw += 360;

			tmp = sqrt(forward[0] * forward[0] + forward[1] * forward[1]);
			pitch = (atan2(-forward[2], tmp) * 180 / M_PI);
			if (pitch < 0)
				pitch += 360;
		}

		angles[0] = pitch;
		angles[1] = yaw;
		angles[2] = 0;
	}

	void SinCos(float radians, float * sine, float * cosine)
	{
		*sine = (float)sin(radians);
		*cosine = (float)cos(radians);
	}

	void AngleVectors(const Vector3& angles, Vector3& forward, Vector3& right, Vector3& up)
	{
		float sr, sp, sy, cr, cp, cy;

		SinCos(DEG2RAD(angles[1]), &sy, &cy);
		SinCos(DEG2RAD(angles[0]), &sp, &cp);
		SinCos(DEG2RAD(angles[2]), &sr, &cr);

		forward.x = cp * cy;
		forward.y = cp * sy;
		forward.z = -sp;

		right.x = (-1 * sr * sp * cy + -1 * cr * -sy);
		right.y = (-1 * sr * sp * sy + -1 * cr * cy);
		right.z = -1 * sr * cp;

		up.x = (cr * sp * cy + -sr * -sy);
		up.y = (cr * sp * sy + -sr * cy);
		up.z = cr * cp;
	}

	void AngleVectors(const Vector3 &angles, Vector3& forward)
	{
		float sp, sy, cp, cy;

		SinCos(DEG2RAD(angles[1]), &sy, &cy); // YAW = 1 (y)
		SinCos(DEG2RAD(angles[0]), &sp, &cp); // PITCH = 0 (x)

		forward.x = cp * cy;
		forward.y = cp * sy;
		forward.z = -sp;
	}

	float DistanceToRay(const Vector3 &pos, const Vector3 &ray_start, const Vector3 &ray_end)
	{
		Vector3 to = pos - ray_start;
		Vector3 dir = ray_end - ray_start;
		float length = sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);

		float rangeAlong = (dir.x * to.x + dir.y * to.y + dir.z * to.z);

		float range;

		if (rangeAlong < 0.0f)
			range = -(pos - ray_start).Length();
		else if (rangeAlong > length)
			range = -(pos - ray_end).Length();
		else
		{
			Vector3 onRay = ray_start + dir * rangeAlong;
			range = (pos - onRay).Length();
		}

		return range;
	}

	Vector3 CalcAngle(Vector3 src, Vector3 dst)
	{
		Vector3 angles;
		Vector3 delta = src - dst;

		VectorAngles(delta, angles);

		NormalizeAngles(delta);

		return angles;
	}

	Vector3 CalculateAngle(Vector3 src, Vector3 dst)
	{
		Vector3 angles;
		Vector3 delta = src - dst;

		Math::VectorAngles(delta, angles);

		Math::NormalizeAngles(angles);

		return angles;
	}

	Vector3 VelocityExtrapolate(IClientEntity* player, Vector3 aimPos)
	{
		return aimPos + (player->GetVelocity() * I::Globals->interval_per_tick);
	}
}