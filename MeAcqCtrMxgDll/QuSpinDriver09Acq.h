#pragma once
#include "QuSpinDriver06Record.h"
class   AFX_EXT_CLASS CQuSpinDriver09Acq : public CQuSpinDriver06Record {
public:
	CQuSpinDriver09Acq();
	~CQuSpinDriver09Acq();
public:
	CNeuromoreArray<CAcqChnlGeomxj*>* getHdwrAcg();
	int setupAcg(CWnd* pView, CDialog* pDlgParent);
	int manageAcqInitInfo(int nKeep);

public:
	int _01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData);
	int _02connectCom2Device(CHdwrConfigxj* pHdwrCnfg, CMegSerialPortxj* pCom, CMeAcqDataxj* pMegData);
	int _03makeAcgSns();//CHdwrConfigxj* pHdwrCnfg
	int _09CheckInitTrlChn(CMeAcqDataxj* pMegData, BOOL bRecord);
	int AcqMonit(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView);
	int AcqStart(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView);
	int AcqStop();

};

