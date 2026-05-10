#pragma once
#include <unordered_map>

#include "NeuromoreOpenBciCommand.h"
#include "NeuromoreDeviceTypeIDs.h"
#include "NeuromoreArray.h"


class  Vector2 {
public:
	Vector2() {}
	Vector2(float inX, float inY) { x = inX; y = inY; }
	Vector2(const Vector2& vec) { x = vec.x; y = vec.y; }

	void Set(float inX, float inY) { x = inX; y = inY; }
	void Zero() { x = 0.0; y = 0.0; }

	float SquareLength() const { return (x*x + y*y); }
	float Length() const { return sqrt(x*x + y*y); }
	float SafeLength() const { return sqrt(x*x + y*y); }
	float Dot(const Vector2& vec) const { return (x*vec.x + y*vec.y); }

	Vector2& Normalize() { const float inv = 1.0 / Length(); x *= inv; y *= inv; return *this; }
	Vector2 Normalized() const { const float inv = 1.0 / Length(); return Vector2(x*inv, y*inv); }

	bool operator==(const Vector2& vec) const { return ((x == vec.x) && (y == vec.y)); }
	bool operator!=(const Vector2& vec) const { return ((x != vec.x) || (y != vec.y)); }

	Vector2 operator-() const { return Vector2(-x, -y); }

	const Vector2& operator*=(float value) { x *= value; y *= value; return *this; }
	const Vector2& operator*=(double value) { x *= value; y *= value; return *this; }
	const Vector2& operator/=(float value) { const float inv = 1.0f / value; x *= inv; y *= inv; return *this; }
	const Vector2& operator/=(double value) { const float inv = 1.0f / value; x *= inv; y *= inv; return *this; }

	const Vector2& operator+=(const Vector2& vec) { x += vec.x; y += vec.y; return *this; }
	const Vector2& operator-=(const Vector2& vec) { x -= vec.x; y -= vec.y; return *this; }
	const Vector2& operator=(const Vector2& vec) { x = vec.x; y = vec.y; return *this; }
	const Vector2& operator*=(const Vector2& vec) { x *= vec.x; y *= vec.y; return *this; }

public:
	float x, y;
};

inline Vector2 operator+(const Vector2& v1, const Vector2& v2) { return Vector2(v1.x + v2.x, v1.y + v2.y); }
inline Vector2 operator-(const Vector2& v1, const Vector2& v2) { return Vector2(v1.x - v2.x, v1.y - v2.y); }
inline Vector2 operator*(const Vector2& v1, const Vector2& v2) { return Vector2(v1.x*v2.x, v1.y*v2.y); }
inline Vector2 operator*(const Vector2& vec, float value) { return Vector2(vec.x*value, vec.y*value); }
inline Vector2 operator*(const Vector2& vec, double value) { return Vector2(vec.x*value, vec.y*value); }
inline Vector2 operator*(float value, const Vector2& vec) { return Vector2(value*vec.x, value*vec.y); }
inline Vector2 operator*(double value, const Vector2& vec) { return Vector2(value*vec.x, value*vec.y); }

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class  Vector3 {
public:
	Vector3() {}
	Vector3(float inX, float inY, float inZ) { x = inX; y = inY; z = inZ; }
	Vector3(const Vector3& vec) { x = vec.x; y = vec.y; z = vec.z; }

	void Set(float inX, float inY, float inZ) { x = inX; y = inY; z = inZ; }
	void Zero() { x = 0.0; y = 0.0; z = 0.0; }

	float Dot(const Vector3& vec) const { return (x*vec.x + y*vec.y + z*vec.z); }
	Vector3 Cross(const Vector3& vec) const { return Vector3(y*vec.z - z*vec.y, z*vec.x - x*vec.z, x*vec.y - y*vec.x); }

	float SquareLength() const { return (x*x + y*y + z*z); }
	float Length() const { return sqrt(x*x + y*y + z*z); }
	float SafeLength() const { return sqrt(x*x + y*y + z*z); }

	Vector3& Normalize() { const float inv = 1.0f / Length();	x *= inv; y *= inv; z *= inv; return *this; }
	Vector3 Normalized() const { const float inv = 1.0f / Length(); return Vector3(x*inv, y*inv, z*inv); }
	Vector3& SafeNormalize() { const float sqrLen = SquareLength(); if (sqrLen > 0.0f) { const float invLen = 1.0 / sqrt(sqrLen); x *= invLen; y *= invLen; z *= invLen; } return *this; }
	Vector3 SafeNormalized() const { const float sqrLen = SquareLength(); if (sqrLen > 0.0f) { const float invLen = 1.0 / sqrt(sqrLen); return Vector3(x*invLen, y*invLen, z*invLen); } return Vector3(*this); }

	bool operator==(const Vector3& v) const { return ((v.x == x) && (v.y == y) && (v.z == z)); }
	bool operator!=(const Vector3& v) const { return ((v.x != x) || (v.y != y) || (v.z != z)); }

	operator float*() { return (float*)&x; }
	operator const float*() const { return (const float*)&x; }

	Vector3 operator-() const { return Vector3(-x, -y, -z); }

	const Vector3& operator*=(float value) { x *= value; y *= value; z *= value; return *this; }
	const Vector3& operator*=(double value) { x *= value; y *= value; z *= value; return *this; }
	const Vector3& operator/=(float value) { const float inv = 1.0 / value; x *= inv; y *= inv; z *= inv; return *this; }
	const Vector3& operator/=(double value) { const float inv = 1.0 / value; x *= inv; y *= inv; z *= inv; return *this; }

	const Vector3& operator+=(const Vector3& vec) { x += vec.x; y += vec.y; z += vec.z; return *this; }
	const Vector3& operator-=(const Vector3& vec) { x -= vec.x; y -= vec.y; z -= vec.z; return *this; }
	const Vector3& operator=(const Vector3& vec) { x = vec.x; y = vec.y; z = vec.z; return *this; }
	const Vector3& operator/=(const Vector3& vec) { x /= vec.x; y /= vec.y; z /= vec.z; return *this; }

public:
	float x, y, z;
};

inline Vector3 operator*(const Vector3& v1, const Vector3& v2) { return Vector3(v1.x*v2.x, v1.y*v2.y, v1.z*v2.z); }
inline Vector3 operator+(const Vector3& v1, const Vector3& v2) { return Vector3(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z); }
inline Vector3 operator-(const Vector3& v1, const Vector3& v2) { return Vector3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z); }
inline Vector3 operator*(const Vector3& vec, float value) { return Vector3(vec.x*value, vec.y*value, vec.z*value); }
inline Vector3 operator*(float value, const Vector3& vec) { return Vector3(value*vec.x, value*vec.y, value*vec.z); }
inline Vector3 operator*(const Vector3& vec, double value) { return Vector3(vec.x*value, vec.y*value, vec.z*value); }
inline Vector3 operator*(double value, const Vector3& vec) { return Vector3(value*vec.x, value*vec.y, value*vec.z); }
inline Vector3 operator/(const Vector3& v1, const Vector3& v2) { return Vector3(v1.x / v2.x, v1.y / v2.y, v1.z / v2.z); }
inline Vector3 operator/(const Vector3& vec, float value) { float inv = 1.0 / value; return Vector3(vec.x*inv, vec.y*inv, vec.z*inv); }
inline Vector3 operator/(float value, const Vector3& vec) { return Vector3(value / vec.x, value / vec.y, value / vec.z); }
inline Vector3 operator/(const Vector3& vec, double value) { float inv = 1.0 / value; return Vector3(vec.x*inv, vec.y*inv, vec.z*inv); }
inline Vector3 operator/(double value, const Vector3& vec) { return Vector3(value / vec.x, value / vec.y, value / vec.z); }

struct StringHasher {
	size_t operator()(const CString& key) const
	{
		uint32 result = 0;
		const uint32 length = key.GetLength();
		for (uint32 i = 0; i<length; ++i) {
			result = (result << 4) + key[i];
			const uint32 g = result & 0xf0000000L;
			if (g != 0)
				result ^= g >> 24;
			result &= ~g;
		}

		return result;
	}
};

class CNeuromoreElectrodes {
public:
	class  NeuroElectrode {
	public:
		// constructor & destructor
		NeuroElectrode();
		NeuroElectrode(const char* name, double theta, double phi);

		inline double GetTheta() const { return mTheta; }
		inline double GetPhi() const { return mPhi; }

		const CString GetName() const;
		const CString& GetNameString() const;

		bool operator==(const NeuroElectrode &other) const { return (mName == other.mName); }

	private:
		CString mName;
		double mTheta;
		double mPhi;
	};

public:
	CNeuromoreElectrodes();
	~CNeuromoreElectrodes();

public:

	CNeuromoreArray<NeuroElectrode>	                        mElectrodes;
	std::unordered_map<CString, NeuroElectrode, StringHasher> mElectrodesHashmap;

public:
	inline uint32 GetNumElectrodes() const { return mElectrodes.Size(); }
	inline const NeuroElectrode& GetElectrode(uint32 index) const { return mElectrodes[index]; }

	bool IsValidElectrodeID(const CString& electrodeID) const;

	NeuroElectrode GetElectrodeByID(const CString& electrodeID) const;

	 Vector2 Get2DPosition(const NeuroElectrode& electrode) const;
	 Vector3 Get3DPosition(const double radius, const NeuroElectrode& electrode) const;

private:
	void Init();

	double GetRadiusFrom3DProjection(double phi) const;

};

