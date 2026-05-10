#pragma once
#include "megindex2color01colorref.h"
class AFX_EXT_CLASS CMegIndex2Color04RGBQ : public CMegIndex2Color01Colorref
{
public:
	CMegIndex2Color04RGBQ(void);
	~CMegIndex2Color04RGBQ(void);
public:
	
	RGBQUAD m_rgbq255[255];
	RGBQUAD m_rgbq765[765];
	RGBQUAD m_rgbq1020[1020];
	RGBQUAD m_rgbq30[30]; //ctf colors for color mapp
	RGBQUAD m_rgbq3[3];  //ctf colors for black, gray and white

	RGBQUAD m_rgbq512[512];//= NULL;
	RGBQUAD m_rgbq512N[512];// = NULL;

	RGBQUAD m_irgbq2gL3[3];//30,60,90;
	RGBQUAD m_rgbq2gH3[3];//130,160,190;//200,


public:
	RGBQUAD rgbq(int r, int g, int b);

public:
	static RGBQUAD indexRGBQ255Gray(const int iColor);
	static RGBQUAD indexRGBQ765(const int iColor);
	static RGBQUAD indexRGBQ1020(const int iColor);
	int initCtfColorRGBQ30(void);
	int initRGBQ512NP(void);

};

