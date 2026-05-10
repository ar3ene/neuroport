#pragma once
#include "AcqDraw02Overlay.h"
class AFX_EXT_CLASS CAcqDraw02OverlayOptimize : public CAcqDraw02Overlay {
public:
	CAcqDraw02OverlayOptimize();
	~CAcqDraw02OverlayOptimize();
private:
	int drawOverlaySlct_All_fast(CDC* pDC, CRect r);
	int drawOverlaySlct_All_normal(CDC* pDC, CRect r);

protected:
	// faster and huge data
	//int drawOverlayMain_All(CDC* pDC, CRect r);
	int drawOverlayMain_All_fast(CDC* pDC, CRect r);

	int drawOverlayMain_All_normal(CDC* pDC, CRect r);

	int drawOverlaySlct_AllInfo(CDC* pDC, CRect r);

protected:

	int drawOverlayMain_LeftRight(CDC* pDC, CRect r);
	int drawOverlaySlct_LeftRightInfo(CDC* pDC, CRect r);//, __int64 nYleft,__int64 nYright);

	int drawOverlayMain_LftRitFrtBck(CDC* pDC, CRect r);
	int drawOverlaySlct_LftRitFrtBckInfo(CDC* pDC, CRect r);//, __int64 nYlf,__int64 nYlb,__int64 nYrf,__int64 nYrb);

public:
	int drawOverlayMain(CDC* pDC, CRect r);
	int drawOverlaySlct(CDC* pDC, CRect r);
};

