#pragma once
#include "MeCommonStdIntDefine.h"

class      AFX_EXT_CLASS  CMeColor {
public:
	CMeColor();
	CMeColor(float value);
	CMeColor(float inR, float inG, float inB, float inA = 1.0);
	CMeColor(const CMeColor& color);
	CMeColor(uint32 color);
	~CMeColor();
public:
	float r;
	float g;
	float b;
	float a;

public:
	// mutators
	void Set(float inR, float inG, float inB, float inA = 1.0);
	void Set(const CMeColor& color);
	void Set(uint32 color);
	void Zero();
	CMeColor& Clamp();

	// helpers
	COLORREF toColorRef() const;
	uint32 ToDWORD() const;
	CMeColor& FromHSV(float H, float S, float V);
	CMeColor& FromHexString(const CString& hexString);
	CString ToHexString() const;

	CMeColor& SetUniqueColor(uint32 index);
	COLORREF getUniqueColor(uint32 index);

	// operators
	bool operator==(const CMeColor& color) const;
	bool operator!=(const CMeColor& color) const;
	const CMeColor& operator*=(const CMeColor& color);
	const CMeColor& operator+=(const CMeColor& color);
	const CMeColor& operator-=(const CMeColor& color);
	const CMeColor& operator*=(float value);
	const CMeColor& operator*=(double value);
	const CMeColor& operator/=(float value);
	const CMeColor& operator/=(double value);
	const CMeColor& operator= (const CMeColor& color);
	const CMeColor& operator= (float colororValue);

};

// operators
CMeColor operator*(const CMeColor& x, float value);
CMeColor operator*(const CMeColor& x, double value);
CMeColor operator/(const CMeColor& x, float value);
CMeColor operator/(const CMeColor& x, double value);
CMeColor operator*(float value, const CMeColor& y);
CMeColor operator*(double value, const CMeColor& y);
CMeColor operator*(const CMeColor& x, const CMeColor& y);
CMeColor operator+(const CMeColor& x, const CMeColor& y);
CMeColor operator-(const CMeColor& x, const CMeColor& y);

// color component extraction
uint8 ExtractRed(uint32 color);
uint8 ExtractGreen(uint32 color);
uint8 ExtractBlue(uint32 color);
uint8 ExtractAlpha(uint32 color);

// 32-bit color construction
uint32 RGBA(uint8 r, uint8 g, uint8 b, uint8 a = 255);
