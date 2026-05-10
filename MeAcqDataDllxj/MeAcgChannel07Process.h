#pragma once
#include "MeAcgChannel02Acq.h"

class AFX_EXT_CLASS CMeAcgChannel07Process : public CMeAcgChannel02Acq
{
public:
	CMeAcgChannel07Process();
	~CMeAcgChannel07Process();
public:
	static	int expandDataPoints(__int64 nOrigin, int* pnOrigin, __int64 nExpand, int* pnExpand);
	static int eegType2ChnlType(int nE);
	static int chnlType2eegType(int nC);

public:
	int isAxialGrad(void);
	int hasSyntheticGradiometer(void);
	double getCoilBaseLine(void);
	int computeDataRange(void);
	int stimTrgChnl_Dc(int bIncludeBk);
	int stimTrigChnl_AbsDc(int bDc, int bIncludeBk);
	int stimTrigChnl_AbsDcM(int bDc, int bIncludeBk);
	int scaleWaveData(double dScale, int bIncludeBkdata);
	double getBitValue();
	double getOffset();

	int stdDeviat(__int64 nB, __int64 nE);
	int checkValidity4StdDeviat();
};

