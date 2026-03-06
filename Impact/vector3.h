#pragma once

#include <cmath>
#include <iostream>

#define M_PI		3.14159265358979323846
#define M_PI_F		((float)(M_PI))
#define DEG2RAD( x  )  ( (float)(x) * (float)(M_PI_F / 180.f) )
#define DECL_ALIGN(x) __declspec(align(x))
#define ALIGN16 DECL_ALIGN(16)
#define ALIGN16_POST DECL_ALIGN(16)

struct VMatrix {
	float m[4][4];

	inline float* operator[](int i) {
		return m[i];
	}

	inline const float* operator[](int i) const {
		return m[i];
	}

};

class Vector3
{
public:
	Vector3(void)
	{
		Invalidate();
	}
	Vector3(float X, float Y, float Z)
	{
		x = X;
		y = Y;
		z = Z;
	}
	Vector3(const float* clr)
	{
		x = clr[0];
		y = clr[1];
		z = clr[2];
	}

	void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f)
	{
		x = ix; y = iy; z = iz;
	}
	bool IsValid() const
	{
		return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
	}
	void Invalidate()
	{
		x = y = z = std::numeric_limits<float>::infinity();
	}

	float& operator[](int i)
	{
		return ((float*)this)[i];
	}
	float operator[](int i) const
	{
		return ((float*)this)[i];
	}

	void Zero()
	{
		x = y = z = 0.0f;
	}

	bool operator==(const Vector3& src) const
	{
		return (src.x == x) && (src.y == y) && (src.z == z);
	}
	bool operator!=(const Vector3& src) const
	{
		return (src.x != x) || (src.y != y) || (src.z != z);
	}

	Vector3& operator+=(const Vector3& v)
	{
		x += v.x; y += v.y; z += v.z;
		return *this;
	}
	Vector3& operator-=(const Vector3& v)
	{
		x -= v.x; y -= v.y; z -= v.z;
		return *this;
	}
	Vector3& operator*=(float fl)
	{
		x *= fl;
		y *= fl;
		z *= fl;
		return *this;
	}
	Vector3& operator*=(const Vector3& v)
	{
		x *= v.x;
		y *= v.y;
		z *= v.z;
		return *this;
	}
	Vector3& operator/=(const Vector3& v)
	{
		x /= v.x;
		y /= v.y;
		z /= v.z;
		return *this;
	}
	Vector3& operator+=(float fl)
	{
		x += fl;
		y += fl;
		z += fl;
		return *this;
	}
	Vector3& operator/=(float fl)
	{
		x /= fl;
		y /= fl;
		z /= fl;
		return *this;
	}
	Vector3& operator-=(float fl)
	{
		x -= fl;
		y -= fl;
		z -= fl;
		return *this;
	}

	void NormalizeInPlace()
	{
		*this = Normalized();
	}
	Vector3 Normalized() const
	{
		Vector3 res = *this;
		float l = res.Length();
		if (l != 0.0f) {
			res /= l;
		}
		else {
			res.x = res.y = res.z = 0.0f;
		}
		return res;
	}
	float DistTo(const Vector3& vOther) const
	{
		Vector3 delta;

		delta.x = x - vOther.x;
		delta.y = y - vOther.y;
		delta.z = z - vOther.z;

		return delta.Length();
	}
	float DistToSqr(const Vector3& vOther) const
	{
		Vector3 delta;

		delta.x = x - vOther.x;
		delta.y = y - vOther.y;
		delta.z = z - vOther.z;

		return delta.LengthSqr();
	}
	float Dot(const Vector3& vOther) const
	{
		return (x * vOther.x + y * vOther.y + z * vOther.z);
	}
	void vector_transform(const VMatrix& matrix)
	{
		this->x = this->Dot(Vector3(matrix[0][0], matrix[0][1], matrix[0][2])) + matrix[0][3];
		this->y = this->Dot(Vector3(matrix[1][0], matrix[1][1], matrix[1][2])) + matrix[1][3];
		this->z = this->Dot(Vector3(matrix[2][0], matrix[2][1], matrix[2][2])) + matrix[2][3];
	}
	float Length() const
	{
		return sqrt(x * x + y * y + z * z);
	}
	float LengthSqr(void) const
	{
		return (x * x + y * y + z * z);
	}
	float Length2D() const
	{
		return sqrt(x * x + y * y);
	}

	Vector3& operator=(const Vector3& vOther)
	{
		x = vOther.x; y = vOther.y; z = vOther.z;
		return *this;
	}

	Vector3 operator-(void) const
	{
		return Vector3(-x, -y, -z);
	}
	Vector3 operator+(const Vector3& v) const
	{
		return Vector3(x + v.x, y + v.y, z + v.z);
	}
	Vector3 operator-(const Vector3& v) const
	{
		return Vector3(x - v.x, y - v.y, z - v.z);
	}
	Vector3 operator*(float fl) const
	{
		return Vector3(x * fl, y * fl, z * fl);
	}
	Vector3 operator*(const Vector3& v) const
	{
		return Vector3(x * v.x, y * v.y, z * v.z);
	}
	Vector3 operator/(float fl) const
	{
		return Vector3(x / fl, y / fl, z / fl);
	}
	Vector3 operator/(const Vector3& v) const
	{
		return Vector3(x / v.x, y / v.y, z / v.z);
	}
	Vector3 Forward()
	{
		float radiancex = (float)DEG2RAD(x);
		float sp = sin(radiancex);
		float cp = cos(radiancex);
		float radiancey = (float)DEG2RAD(y);
		float sy = sin(radiancey);
		float cy = cos(radiancey);

		return Vector3(cp*cy, cp*sy, -sp);
	}
	void Rotate2D(const float &f)
	{
		float _x, _y;

		float s, c;

		float r = (float)DEG2RAD(f);
		s = sin(r);
		c = cos(r);

		_x = x;
		_y = y;

		x = (_x * c) - (_y * s);
		y = (_x * s) + (_y * c);
	}

	float x, y, z;
};

inline Vector3 operator*(float lhs, const Vector3& rhs)
{
	return rhs * lhs;
}
inline Vector3 operator/(float lhs, const Vector3& rhs)
{
	return rhs / lhs;
}

class ALIGN16 VectorAligned : public Vector3
{
public:
	inline VectorAligned(void) {};

	inline VectorAligned(Vector3 X, Vector3 Y, Vector3 Z)
	{
		//Init(X, Y, Z);
	}

	explicit VectorAligned(const Vector3& vOther)
	{
		Init(vOther.x, vOther.y, vOther.z);
	}

	VectorAligned& operator=(const Vector3& vOther)
	{
		Init(vOther.x, vOther.y, vOther.z);
		return *this;
	}

	float w;	// this space is used anyway
} ALIGN16_POST;