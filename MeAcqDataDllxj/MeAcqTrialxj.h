#pragma once
#include "MeAcqTrial09FileB.h"

class AFX_EXT_CLASS CMeAcqTrialxj : public CMeAcqTrial09FileB
{
public:
	CMeAcqTrialxj();
	~CMeAcqTrialxj();

public:
	int allocateChannels(int nTotalChannel);
	int copyTrialInfo(const CMeAcqTrialxj* trl);

	int copyRawData(bool bMEG, bool bEEG, bool bVc, bool bOthers);
	int setEEG_electrodes(CEEGelectrodexj* pEEx);
	int setEEG_electrodesPositionPohemus(int nPin, double fX, double fY, double fZ);
	int setEEG_electrodesPositionMe(CPtrArray* pE);

	int setChnlWaveData(const int nChannel, const __int64 uSample, double* pFData);

};

