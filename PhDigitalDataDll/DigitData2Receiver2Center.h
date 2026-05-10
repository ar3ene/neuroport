#pragma once
#include <math.h> 
#include "DigitData1BrainCenter.h"

class AFX_EXT_CLASS CDigitData2Receiver2Center : public CDigitData1BrainCenter  
{
public:
	CDigitData2Receiver2Center();
	virtual ~CDigitData2Receiver2Center();

public:
	int setPohemusTransform(void);
	int getFiducialCenter4FirstTwo(double fc[3]);

protected:
	//int _b01interpretPolhemusData(CString& strRX, CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet);
	int _b02processRawDataset(CLxyzRxyz& rawData);
	int _b03rotateDataset(CLxyzRxyz& dataset, double xa, double ya, double za);
	int _b04EulerAngleToDirection(CPhRxxFloatSet& rxxFloatSet, CLxyzRxyz& fVector);

protected:
public:
	int set4DHeadshapTransform(void);
};
 