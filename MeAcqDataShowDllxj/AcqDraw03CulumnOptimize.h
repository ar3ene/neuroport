#pragma once
#include "AcqDraw03Culumn.h"
class AFX_EXT_CLASS CAcqDraw03CulumnOptimize : public CAcqDraw03Culumn {
public:
	CAcqDraw03CulumnOptimize();
	~CAcqDraw03CulumnOptimize();
public:
	int _drawColumnChannelBaseLineMain(CDC *pDC, CRect r);
	int _drawColumnChannelNameMain(CDC *pDC, CRect r);
	int drawColumnTimeMain(CDC *pDC, CRect r);
	int drawColumnTimeXMain(CDC* pDC, CRect r);

	int drawColumnTimeSlct(CDC *pDC, CRect r);
	int drawColumnTimeXSlct(CDC* pDC, CRect r);
	int _drawColumnChannelNameSlct(CDC *pDC, CRect r);
	int _drawColumnDataValuesSlct(CDC *pDC, CRect r);
};

