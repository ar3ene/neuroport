#pragma once
#include "..\CommonDIDllxj\LxyzRxyz.h"
#include "..\CommonDIDllxj\PhRxxFloatSet.h"
#include "..\PhDigitalDataDll\DigitTrackFacexj.h"
#include "AdcPhComxj.h"
//#include "CAdcPhUsbComxj.h"

class    AFX_EXT_CLASS  CFacePolhemusAcq
{
public:
	CFacePolhemusAcq();
	virtual ~CFacePolhemusAcq();
public:
	CDigitTrackFacexj* m_pDtf;

	static int m_nPhUsbFstrk;
	static CAdcPhComxj* m_pDigitalTrackADCxj;
//	static CAdcPhUsbComxj* m_pPhUsb2Fstrk;

public:
	//int closePorts();
	//int reset4read();
	//int initOpen4Read();
	//int stopReading();
	//int check4Reading();
	//int isOpenReading();
	//int readOnePnoBuf(CLxyzRxyz& poq, CPhRxxFloatSet& rxxFloatSet, CString& sData);
	//int checkInitThreadRead();
	//int checkInitStylusDriveData(CDialog* pDlgParent);
};


