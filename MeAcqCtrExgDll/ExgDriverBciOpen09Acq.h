#pragma once
#include "ExgDriverBciOpen07Impedance.h"
class   AFX_EXT_CLASS   CExgDriverBciOpen09Acq : public CExgDriverBciOpen07Impedance {
public:
	CExgDriverBciOpen09Acq();
	~CExgDriverBciOpen09Acq();
public:
	CNeuromoreArray<CAcqChnlGeomxj*>* getHdwrAcg();
	int setupAcg(CWnd* pView, CDialog* pDlgParent);
	int manageAcqInitInfo(int nKeep);

public:
	int _01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData);
	int _02connectCom2Device(CHdwrConfigxj* pHdwrCnfg, CMegSerialPortxj* pCom, CMeAcqDataxj* pMegData);
	int _03makeAcgSns();//CHdwrConfigxj* pHdwrCnfg
	int _09CheckInitTrlChn(CMeAcqDataxj* pMegData, BOOL bRecord);

public:
	int AcqMonit(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView);
	int AcqRecord(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView);
	int AcqStop();
};

