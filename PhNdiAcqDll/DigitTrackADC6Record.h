#pragma once
#include "digittrackadc3process.h"


#define MAX_DIGITBUF 1000
/*
struct DIGITBUF{
	CString  sDigitBuf;
	bool bNewDigit;
};
*/
typedef struct ADC_NDI_BUF{
	CPhRxxFloatSet m_RxxFloatSet;//keep the raw for recalculation;
	CLxyzRxyz m_ptARaw;
	CString m_sData;
	bool bNewDigit;
}ADC_NDI_BUF;

class   AFX_EXT_CLASS CDigitTrackADC6Record :
	public CDigitTrackADC3Process
{
public:
	CDigitTrackADC6Record(void);
	~CDigitTrackADC6Record(void);
private:
	ADC_NDI_BUF m_DB[MAX_DIGITBUF];
	int m_nDigitReadID;
	int m_nDigitProcID;

public:
	int _01initDigitBuff(void);
	int readNewPt(CString& sMsg);
	int sendNewPt(CLxyzRxyz* pData, CPhRxxFloatSet* pRawDataSet);
	int processNewPt(float* postornt);

	int xCheckFiducialData4NewDigit(void);
	int xCheckSensorData4NewDigit(void);
	int xCheckShapeData4NewDigit(void);
	int xCheckTrackData4NewDigit(void);



};
