#pragma once

#include "StaticImpedanceMap.h"

class CStaticImpedanceMap02Electrodes : public CStaticImpedanceMap
{
	DECLARE_DYNAMIC(CStaticImpedanceMap02Electrodes)

public:
	CStaticImpedanceMap02Electrodes();
	virtual ~CStaticImpedanceMap02Electrodes();

protected:
	DECLARE_MESSAGE_MAP()

public:
	int drawContourMapWaveform(CDC* pDC, int sX, int sY, int nW, int nH, bool borntRadiology);

	int drawSelectChnlName(CDC* pDC);
	int drawSensors(CDC* pDC, bool bOrntRadiology);
	int checkSensorName(CPoint point, bool bOrntRadiology, BOOL bSwitchSnsSelect, BOOL bSwitchSnsShow);
	int drawSensorsName(CDC* pDC, bool bOrntRadiology);

};


