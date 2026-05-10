#pragma once
#include "MeAcqData09File01E.h"
class  AFX_EXT_CLASS CMeAcqData09Record :  public CMeAcqData09File01E
{
public:
	CMeAcqData09Record();
	~CMeAcqData09Record();
protected:
	int setMonit2Record(CMeAcqTrialxj* pTrlAcq, __int64 nSz, __int64 nB, __int64 nE);

public:
	int checkSetMonit2Record(CMeAcqTrialxj* pTrlAcq, __int64 nSz, __int64 nB, __int64 nE);
	int setTrg2StartRecord(ACQ_TRG_RECORDX* pTrgRcd, CMeAcqTrialxj* pTrlAcq);
};

