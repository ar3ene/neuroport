#pragma once
#include "FaceMeAcq02setup.h"
class  AFX_EXT_CLASS  CFaceMeAcq06Acq : public CFaceMeAcq02setup {
public:
	CFaceMeAcq06Acq();
	~CFaceMeAcq06Acq();
public:
	int acqMonitor(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView, CDialog* pDlgParent);

	int acqStart(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView, CDialog* pDlgParent);
	int acqStop();

};

