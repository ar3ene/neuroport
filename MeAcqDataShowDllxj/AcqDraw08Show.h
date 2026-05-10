#pragma once
#include "AcqDraw07Process.h"
class AFX_EXT_CLASS CAcqDraw08Show : public CAcqDraw07Process {
public:
	CAcqDraw08Show();
	~CAcqDraw08Show();
private:
	int drawTimeDmn(CDC *pDC, CRect r, CMeAcqTrialxj*  pMDTrial, CMeAcqDataxj* pMegData);

protected:
	int acqDrawTimeBegn2Record(CDC *pDC, CRect r, CMeAcqTrialxj*  pMDTrial, CMeAcqDataxj* pMegData);
	int acqDrawTimeDraw2Record(CDC *pDC, CRect r, CMeAcqTrialxj*  pMDTrial, CMeAcqDataxj* pMegData);
	int acqDrawTimeDraw2RecordXY(CDC *pDC, CRect r, CMeAcqTrialxj*  pMDTrial, CMeAcqDataxj* pMegData);

public:
	int acqDrawTime(CDC *pDC, CRect r, CMeAcqTrialxj*  pMDTrial, CMeAcqDataxj* pMegData);
 
};

//	int drawTimeDmn_Physc(CDC* pDC, CRect r, CMeAcqDataxj* pAryMeds);

//}
//
//int CAcqDraw08Show::drawTimeDmn_Physc(CDC* pDC, CRect r, CMeAcqDataxj* pAryMeds)
//{

/*
__int64 ds = nPtRecord - m_nDrwBgnSmpXTime; ASSERT(ds >= 0);// if (ds < 0) break;//should not happen;
int yc = y0 + m_nColumnBlockH;
int xc = (x0 > m_nAcqDrawXold[nDrawColumnN]) ? x0 : m_nAcqDrawXold[nDrawColumnN];

int x = xc + ds*this->m_fTimeScaleX; ASSERT((x >= 0) && (x <= xLmt));


*/