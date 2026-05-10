#pragma once
#include "..\PhDigitalDataDll\DigitTrackFacexj.h"
#include "DigitTrackADCxj.h"

class AFX_EXT_CLASS CFaceNdiPhAcq
{
public:
	CFaceNdiPhAcq();
	virtual ~CFaceNdiPhAcq();
protected:
	static CDigitTrackADCxj* m_pDigitalTrackADCxj;
	CDigitTrackFacexj* m_pDtf;
public:
};


