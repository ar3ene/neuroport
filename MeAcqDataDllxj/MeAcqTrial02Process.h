#pragma once
#include "MeAcqTrial00SensorInfo.h"
class AFX_EXT_CLASS CMeAcqTrial02Process : public CMeAcqTrial00SensorInfo
{
public:
	CMeAcqTrial02Process();
	~CMeAcqTrial02Process();
public:
	double* getChannMEGData(int nChann = -1);
	__int64 getTotalSample(int c = -1);
	double* getChnlBkData(int c);
	__int64 getChnlBkDataSz(int c);

public:
	int applyMEGSnsrGainDir2Chnls(bool bOnce);
	int setStimTrigChannel2AbsDc(int bIncludeBk);
	int scaleWaveData(double dScale, int bIncludeBk, int nChnlType);
	int checkInitEegMeaAvrg(int bInit);
	int findChnlID4NameS(CString sName);
};

