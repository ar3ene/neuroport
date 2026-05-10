#pragma once
#include "..\PhDigitalDataDll\DigitDataxj.h"

class   AFX_EXT_CLASS CAdcPhCom
{
public:
	CAdcPhCom(void);
	~CAdcPhCom(void);
public:
	CDigitDataxj* m_pDigitDataxj;		//pohemus
	CDialog* m_pDlgPhmsCnctBsc;		 //basic polhemus connector

 	CString m_sPortName;
	unsigned int m_uDigiTrackSystem;
	CDialog* m_pDlgAcqParent;
private:
 protected:

public:
	int setRecordDataset(CDigitData9File* pDigitDataxj);
 	int checkInit(CDialog* pDlgParent);
 	int clean();
};
	//friend class CDigitTrackFacexj;
	//CDialog* m_pDlgPhmsCnctPro;		 //professional polhemus connector
	//CFacePolhemusAcqxj* m_pFacePhmAcq;
