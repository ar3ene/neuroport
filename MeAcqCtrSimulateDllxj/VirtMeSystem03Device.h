#pragma once
#include "VirtMeSystem.h"
class  AFX_EXT_CLASS CDriverVirtual03Operate : public CDriverVirtual {
public:
	CDriverVirtual03Operate();
	~CDriverVirtual03Operate();
public:
	CNeuromoreArray<CAcqChnlGeomxj*>* getHdwrAcg();

	int manageAcqInitInfo(int nKeep);
	int cleanDevice();
	int setupAcg(CWnd* pView, CDialog* pDlgParent);

public:
	int _01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData); //CFaceMegSerialPortxj* pFaceComs,
	int _02connectCom2Device(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData);//CMegSerialPortxj* pCom, 
	int _02getHdwrParam();
	int _03makeAcgSns();//CHdwrConfigxj* pHdwrCnfg
	int _09CheckInitTrlChn(CMeAcqDataxj* pMegData, BOOL bRecord);
};

