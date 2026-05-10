#pragma once
#include "AcqDraw04Movie.h"
class AFX_EXT_CLASS CAcqDraw07Process : public CAcqDraw04Movie {
public:
	CAcqDraw07Process();
	~CAcqDraw07Process();
public:
	int autoFitView(CRect r, CMeAcqDataxj* pAryMeds, bool bX = true, bool bY = true);
	int setViewPositionX(int nShowPpType);

	int isSelectLine(__int64 nPt, CRect r);
	__int64 setMarkPt4Mouse(__int64 nMsPt, CRect r);
	__int64 getSampleID4Mouse(CDC *pDC, CPoint ptMouse, CRect r, int& nMode);
	__int64 setShowLatencyX(double fLatency);
};

