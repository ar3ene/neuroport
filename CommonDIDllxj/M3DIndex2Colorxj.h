#pragma once

class   AFX_EXT_CLASS CM3DIndex2Colorxj
{
public:
	CM3DIndex2Colorxj(void);
	~CM3DIndex2Colorxj(void);
public:
	//jump color scale to separate high-value;;
   	double m_dJ512P[512][4];//[512];	//rgba 0-1.0;
	double m_dJ512N[512][4];//[512];	//rgba 0-1.0;

	COLORREF m_CJ512P[512];	    //rgba 0-255;   //black->red->yellow
	COLORREF m_CJ512N[512];	    //rgba 0-255;	//black->blue->cyn

	//smooth color scale
	double    m_d510P[512][4];   //rgba 0-1.0;   //black->red->yellow
	double    m_d510N[512][4];   //rgba 0-1.0;   //black->blue->cyn

	COLORREF m_C510P[512];	    //rgba 0-255;   //black->red->yellow
	COLORREF m_C510N[512];	    //rgba 0-255;	//black->blue->cyn

	int      m_nCI510;
	BOOL     m_bPositive;

};
