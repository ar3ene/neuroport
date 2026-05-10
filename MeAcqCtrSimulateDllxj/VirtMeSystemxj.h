#pragma once
#include "VirtMeSystem03Device.h"

class AFX_EXT_CLASS CDriverVirtualxj : public CDriverVirtual03Operate {
public:
	CDriverVirtualxj();
	~CDriverVirtualxj();

public:
	CDialog* m_pDlgSimulSignlSet;

 public:
	 int AcqMonit(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView);
	 int AcqRecord(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView);
	int AcqStop();
public:
	int setupSimulSgnl(CWnd* pView);
};

