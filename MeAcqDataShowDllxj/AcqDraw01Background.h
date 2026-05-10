#pragma once
#include "AcqDraw.h"
class AFX_EXT_CLASS CAcqDraw01Background : public CAcqDraw {
public:
	CAcqDraw01Background();
	~CAcqDraw01Background();

private:
	int drawOverlayTimeLineX(CDC *pDC, CRect r);

protected:
	int drawGridLinesXTim(CDC *pDC, CRect r);
	int drawGridLinesYAmp(CDC *pDC, CRect r);


public:
	int drawGridLines(CDC *pDC, CRect r);

	int drawMarksLine(CDC *pDC, CRect r);
	int drawSelectLineTime(CDC *pDC, CRect r);
	int drawbackground(CDC *pDC, CRect r);
	int drawTrlInfo(CDC* pDC, CRect r);
	int drawScaleNote(CDC* pDC, CRect r);
};

