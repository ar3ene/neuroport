#pragma once
#include "MeAcqData01Localize01Meg.h"
class AFX_EXT_CLASS CMeAcqData01Localize02Eeg : public CMeAcqData01Localize01Meg {
public:
	CMeAcqData01Localize02Eeg();
	~CMeAcqData01Localize02Eeg();
public:
	int setEegFiducialPts(CPtrArray* pEa);
	int setupFiducialPtsEeg(int nID);
	CFiducialxj* getFidWorkEeg();
};

