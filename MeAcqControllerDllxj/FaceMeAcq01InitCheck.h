#pragma once
#include "FaceMeAcq.h"
class AFX_EXT_CLASS  CFaceMeAcq01InitCheck : public CFaceMeAcq {
public:
	CFaceMeAcq01InitCheck();
	~CFaceMeAcq01InitCheck();
public:
	int _00checkInitHdwr(CHdwrConfigxj* pHdwrCnfg);
	int _01findConnectHdwr(CHdwrConfigxj* pHdwrCnfg, CFaceMegSerialPortxj* pFaceComs, CMeAcqDataxj* pMegData);
	int _02connectCom2Device(CHdwrConfigxj* pHdwrCnfg, CMegSerialPortxj* pCom, CMeAcqDataxj* pMegData);
	int _03makeAcqSns();//CHdwrConfigxj* pHdwrCnfg
	int _09CheckInitTrlChn(CMeAcqDataxj* pMegData, BOOL bRecord);

};

