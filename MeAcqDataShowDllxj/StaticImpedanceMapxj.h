#pragma once

#include "StaticImpedanceMap02Electrodes.h"

class CStaticImpedanceMapxj : public CStaticImpedanceMap02Electrodes
{
	DECLARE_DYNAMIC(CStaticImpedanceMapxj)

public:
	CStaticImpedanceMapxj();
	virtual ~CStaticImpedanceMapxj();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();


public:
	int _prepareDrawMemoContourMap(CDC *pDC);
	int _cleanMemoDraw();
	int setupCmFont(void);

	int updateMap4SelectNewData(void);
	int drawHeadShape(CDC* pDC);
	int drawSelectLatencyPoint(CDC* pDC);
	int setUpSensorNameFont(void);
	int drawFieldColorScale(CDC* pDC);

};


