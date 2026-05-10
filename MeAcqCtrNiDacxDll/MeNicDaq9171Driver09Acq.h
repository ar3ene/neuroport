#pragma once
#include "MeNicDaq9171Driver06Record.h"
class   AFX_EXT_CLASS CMeNicDaq9171Driver09Acq : public CMeNicDaq9171Driver06Record
{
public:
	CMeNicDaq9171Driver09Acq();
	~CMeNicDaq9171Driver09Acq();
public:
	CMeDeviceNI9205xj*  getDevice(int bInit);

	CNeuromoreArray<CAcqChnlGeomxj*>* getHdwrAcg();
	int manageAcqInitInfo(int nKeep);

	int _01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData);
	int _02connectCom2Device(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData);
	int _03makeAcgSns();//CHdwrConfigxj* pHdwrCnfg
	int _09CheckInitTrlChn(CMeAcqDataxj* pMegData, BOOL bRecord);
	
	int AcqMonit(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView);
	int AcqStart(CStimTrigxj* pStimTrig, CMeAcqDataxj* pMeAcqData, CMeAcqTrialxj* pTrial, CWnd* pView);
	int AcqStop();

};

