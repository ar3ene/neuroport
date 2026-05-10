#pragma once
#include "AcqDraw01Background.h"
class  AFX_EXT_CLASS CAcqDraw02Overlay : public CAcqDraw01Background {
public:
	CAcqDraw02Overlay();
	~CAcqDraw02Overlay();
public:
	int drawOverlay_All_fast(CDC* pDC, CRect r, int nYline);
	int drawOverlay_All_normal(CDC* pDC, CRect r, int nYline);

public:
	// faster and huge data
	int drawOverlay_All(CDC* pDC, CRect r, int nYlin);
	int drawOverlay_AllInfo(CDC* pDC, CRect r, int nYlin);

	int drawOverlay_LeftRight(CDC* pDC, CRect r, int nYleft, int nYright);
	int drawOverlay_LeftRightInfo(CDC* pDC, CRect r, int nYleft, int nYright);

	int drawOverlay_LftRitFrtBck(CDC* pDC, CRect r, int nYlf, int nYlb, int nYrf, int nYrb);
	int drawOverlay_LftRitFrtBckInfo(CDC* pDC, CRect r, int nYlf, int nYlb, int nYrf, int nYrb);

	int drawOverlay(CDC* pDC, CRect r);
};

