#pragma once
#include "FaceBoardShim08Operation.h"

class  AFX_EXT_CLASS CFaceBoardShim09Acq : public CFaceBoardShim08Operation
{
public:
	CFaceBoardShim09Acq();
	~CFaceBoardShim09Acq();
public:
	CNeuromoreArray<CAcqChnlGeomxj*>* getHdwrAcg();
	int setupAcg(CWnd* pView, CDialog* pDlgParent);
	int manageAcqInitInfo(bool bKeep);
public:
	int _01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData, CExgDriverBciOpenxj* pExgDriver);
	int _02prepare2connectWifishield(CHdwrConfigxj* pHdwrCnfg, CMegSerialPortxj* pCom, CMeAcqDataxj* pMegData, CExgDriverBciOpenxj* pExgDriver);
	int _03makeAcgSns();
	int _09CheckInitTrlChn(CMeAcqDataxj* pMegData, bool bRecord);

public:
	int AcqMonit(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView);
	int AcqRecord(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView);
	int AcqStop();

};

