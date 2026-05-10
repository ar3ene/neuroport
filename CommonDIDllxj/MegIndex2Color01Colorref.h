#pragma once
#include "megindex2color.h"
class AFX_EXT_CLASS CMegIndex2Color01Colorref : public CMegIndex2Color
{
public:
	CMegIndex2Color01Colorref(void);
	~CMegIndex2Color01Colorref(void);
public:
	static COLORREF indexRange255Gray(const int iColor);
	static COLORREF indexRange765(const int iColor);
	static COLORREF indexRange1020(const int iColor);
	int initCtfColor30(void);
	int init512NP(void);
	
	COLORREF m_ci255[255];
	COLORREF m_ci765[765];
	COLORREF m_ci1020[1020];
	COLORREF m_ci30[30]; //ctf colors for color mapp
	COLORREF m_ci3[3];  //ctf colors for black, gray and white

	COLORREF m_i2c512[512];//= NULL;
	COLORREF m_i2c512N[512];// = NULL;

	COLORREF m_i2gL3[3];//30,60,90;
	COLORREF m_i2gH3[3];//130,160,190;//200,

};

