#pragma once
#include "AcqDraw02OverlayOptimize.h"
class AFX_EXT_CLASS CAcqDraw03Culumn : public CAcqDraw02OverlayOptimize {
public:
	CAcqDraw03Culumn();
	~CAcqDraw03Culumn();
private:
	int drawColumnTime_obsolete(CDC *pDC, CRect r);

protected:
	int _calculateColumnBlockH(CDC *pDC, CRect r);

protected:
	int _drawColumnChannelBaseLine(CDC *pDC, CRect r);
	int _drawColumnChannelName(CDC *pDC, CRect r);
	int _drawColumnDataValues(CDC *pDC, CRect r);

public:
	int drawColumnTimeBegn2Record(CDC *pDC, CRect r);
	int drawColumnTimeDraw2Record(CDC *pDC, CRect r);
	int drawColumnTimeDraw2RecordXY(CDC *pDC, CRect r);

	int drawColumnTimeXDraw2RecordXY(CDC* pDC, CRect r);
};

//int yc = y0 + m_nColumnBlockH;
//__int64 ds = nPtRecord - m_nDrwBgnSmpXTime; ASSERT(ds >= 0);// if (ds < 0) break;//should not happen;
//int xc = (x0 > m_nAcqDrawXold[nDrawColumnN]) ? x0 : m_nAcqDrawXold[nDrawColumnN];
//int x = xc + ds*this->m_fTimeScaleX;
//	if (x >= xLmt) {//beyond the point
//	m_nDrwBgnSmpXTime = nPtDraw;
//	m_nAcqDrawXold[nDrawColumnN] = x0;
//}
//
//ASSERT((x >= 0) && (x <= xLmt));

//if (m_nDrwBgnSmpXTime > m_nAcqDrawPt)m_nDrwBgnSmpXTime = m_nAcqDrawPt;
//if (m_nAcqDrawPt >= m_nAcqPrcsPt) return false;
