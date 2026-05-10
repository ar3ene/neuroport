#pragma once
#include "CUsbComPhFastRak.h"

class AFX_EXT_CLASS CUsbComPhFastRak02DataRecord : public CUsbComPhFastRak
{
public:
	CUsbComPhFastRak02DataRecord();
	virtual ~CUsbComPhFastRak02DataRecord();
public:
	int _01initDigitBuff(void);
	int setRecordDataset(CDigitDataxj* pDigitDataxj);

	//int readNewPt(CString& sMsg);
	//int readLastPt(CString& sMsg);
	//int sendNewPt(CLxyzRxyz* pData, CPhRxxFloatSet* pRawDataSet);

	int xCheckFiducialData4NewDigit(void);
	int xCheckSensorData4NewDigit(void);
	int xCheckShapeData4NewDigit(void);
	int xCheckTrackData4NewDigit(void);

};


