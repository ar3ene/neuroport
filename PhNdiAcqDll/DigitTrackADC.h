#pragma once
#include  "..\PhDigitalDataDll\DigitDataxj.h"
#include  "../SerialPortxjDll/SerialPortxjPolhemus.h"
#include  "../SerialPortxjDll/ommandHandlxj.h"
//#include "../PhDigitalAcqDll/CFacePolhemusAcqxj.h"

class   AFX_EXT_CLASS CDigitTrackADC
{
public:
	CDigitTrackADC(void);
	~CDigitTrackADC(void);
public:
	CDigitDataxj* m_pDigitDataxj;		//pohemus

	CDigTrkCommandHandlxj *m_pDtc4Nd;	//north digital;
	CSerialPortxjx* m_pCom4Polhemus;
	//CFacePolhemusAcqxj* m_pFacePhmAcq;

 	CString m_sPortName;
	unsigned int m_uDigiTrackSystem;
	CDialog* m_pDlgAcqParent;
private:
	int checkInitCom4Polhemus(int bDeleteOld);
	//int checkInitUsbCom4Polhemus(int bDeleteOld);
	int checkInitCom4ND(int bDeleteOld);
protected:
	int cleanPortND();
	int cleanPortPohemus();
	//int cleanUsbComPohemus();

public:
	int setRecordDataset(CDigitData9File* pDigitDataxj);
	int checkInit();
	int clean();
};
	//friend class CDigitTrackFacexj;
