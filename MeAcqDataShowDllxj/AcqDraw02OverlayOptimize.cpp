#include "stdafx.h"
#include "AcqDraw02OverlayOptimize.h"


CAcqDraw02OverlayOptimize::CAcqDraw02OverlayOptimize()
{
}


CAcqDraw02OverlayOptimize::~CAcqDraw02OverlayOptimize()
{
}

int CAcqDraw02OverlayOptimize::drawOverlayMain(CDC* pDC, CRect r)
{

	switch (this->m_nOverlayType) {
		case SM_OVERLAY_ALLCHNLS:
			if (this->m_fTimeScaleX < 0.5) {
				this->drawOverlayMain_All_fast(pDC, r);
			} else {
				this->drawOverlayMain_All_normal(pDC, r);
			}
			break;
		case  SM_OVERLAY_LEFTRIGHT:
			return this->drawOverlayMain_LeftRight(pDC, r);
			break;
		case SM_OVERLAY_LFTRITFRNTBCK:
			return this->drawOverlayMain_LftRitFrtBck(pDC, r);
	}

	return false;


	//return this->drawOverlayMain_All(pDC,r);
}

int CAcqDraw02OverlayOptimize::drawOverlaySlct(CDC* pDC, CRect r)
{

	switch (this->m_nOverlayType) {
		case SM_OVERLAY_ALLCHNLS:
			return this->drawOverlaySlct_AllInfo(pDC, r);
			break;
		case  SM_OVERLAY_LEFTRIGHT:
			return this->drawOverlaySlct_LeftRightInfo(pDC, r);
			break;
		case SM_OVERLAY_LFTRITFRNTBCK:
			return this->drawOverlaySlct_LftRitFrtBckInfo(pDC, r);
	}

	return false;
}


// faster and huge data
int CAcqDraw02OverlayOptimize::drawOverlayMain_All_fast(CDC* pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//draw outline;
	CPen *pOldPen = pDC->SelectObject(&this->m_penXYbar);
	pDC->MoveTo(r.left, r.top);
	pDC->LineTo(r.left, r.bottom);
	pDC->MoveTo(r.left, this->m_nBaseLineY);
	pDC->LineTo(r.right, this->m_nBaseLineY);
	pDC->MoveTo(r.left, this->m_nBaseLineY);


	pOldPen = pDC->SelectObject(&this->m_penWvFmGood);

	__int64 x0 = r.left;// + this->m_nColumnOffSetX;
	__int64 y0 = this->m_nBaseLineY;
	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntPhyChnl = m_pMDTrial->getCurntChnlIndx();
	const __int64 dwSample = m_pMDTrial->getTotalSample();

	//For avoiding slow drawing, use a buffer;
	__int64 dwStep = 1.0 / this->m_fTimeScaleX;//ASSERT(dwStep >= 10);
	__int64 s0 = 0; if (this->m_nDrwBgnSmpXTime > 0) s0 = this->m_nDrwBgnSmpXTime;//in case at the end of data, 
	double dMin, dMax;

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels, no-select channels;
		double* pData = m_pMegData->getMonitTrlChnlDataWave(c, true);//showing channel only
		if (!pData) continue;
		pDC->MoveTo(x0, y0);
		__int64 ds = 0;
		__int64 dSmapleX = dwSample - dwStep;

		for (__int64 s = s0; s<dSmapleX;) {
			__int64 dwMS = s + dwStep;
			dMin = dMax = pData[s];
			for (s++; s < dwMS; s++) {
				if (pData[s] < dMin)      dMin = pData[s];
				else if (pData[s] > dMax) dMax = pData[s];
			}

			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;

			__int64 x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			__int64 y = y0 - dMin*m_pMegData->getShowZoomChnlMonit(c);
			pDC->LineTo(x, y);
			y = y0 - dMax*m_pMegData->getShowZoomChnlMonit(c);
			pDC->LineTo(x, y);
		}
	}
	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	this->m_nDrwEndSmpXTime = (r.right - x0) / m_fTimeScaleX + m_nDrwBgnSmpXTime;
	if (m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	pDC->SelectObject(pOldPen);

	return true;

}
int CAcqDraw02OverlayOptimize::drawOverlaySlct_All_fast(CDC* pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmSlct);

	__int64 x0 = r.left;// + this->m_nColumnOffSetX;
	__int64 y0 = this->m_nBaseLineY;
	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntPhyChnl = m_pMDTrial->getCurntChnlIndx();

	const __int64 dwSample = m_pMDTrial->getTotalSample();

	//For avoiding slow drawing, use a buffer;
	__int64 dwStep = 1.0 / this->m_fTimeScaleX;//ASSERT(dwStep >= 10);
	__int64 s0 = 0; if (this->m_nDrwBgnSmpXTime > 0) s0 = this->m_nDrwBgnSmpXTime;//in case at the end of data, 
	double dMin, dMax;

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		if (c != nCrntPhyChnl) continue;

		double* pData = m_pMegData->getMonitTrlChnlDataWave(c, true);//showing channel only
		if (!pData) continue;
		pDC->MoveTo(x0, y0);
		__int64 ds = 0;
		__int64 dSmapleX = dwSample - dwStep;

		for (__int64 s = s0; s<dSmapleX;) {
			__int64 dwMS = s + dwStep;
			dMin = dMax = pData[s];
			for (s++; s < dwMS; s++) {
				if (pData[s] < dMin)      dMin = pData[s];
				else if (pData[s] > dMax) dMax = pData[s];
			}

			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;

			__int64 x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			__int64 y = y0 - dMin*m_pMegData->getShowZoomChnlMonit(c);
			pDC->LineTo(x, y);
			y = y0 - dMax*m_pMegData->getShowZoomChnlMonit(c);
			pDC->LineTo(x, y);
		}
	}
	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	this->m_nDrwEndSmpXTime = (r.right - x0) / m_fTimeScaleX + m_nDrwBgnSmpXTime;
	if (m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	pDC->SelectObject(pOldPen);

	return true;

}

int CAcqDraw02OverlayOptimize::drawOverlayMain_All_normal(CDC* pDC, CRect r)
{

	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//draw outline;
	CPen *pOldPen = pDC->SelectObject(&this->m_penXYbar);
	pDC->MoveTo(r.left, r.top);
	pDC->LineTo(r.left, r.bottom);
	pDC->MoveTo(r.left, this->m_nBaseLineY);
	pDC->LineTo(r.right, this->m_nBaseLineY);
	pDC->MoveTo(r.left, this->m_nBaseLineY);

	pOldPen = pDC->SelectObject(&this->m_penWvFmGood);
	int x, y;
	int x0 = r.left;// + this->m_nColumnOffSetX;
	int y0 = this->m_nBaseLineY;

	int bn = 1 / this->m_fTimeScaleX;
	if (bn <= 0) bn = 2;
	//only draw one trial, the current one//;
	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntPhyChnl = m_pMDTrial->getCurntChnlIndx();
	const __int64 dwSample = m_pMDTrial->getTotalSample();

	//all MEG channels;
	double *pData;
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		pData = m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;
		pDC->MoveTo(x0, y0);

		__int64 ds = 0;
		for (__int64 s = m_nDrwBgnSmpXTime; s<dwSample; s++) {
			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;
			x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);
			if (y > r.bottom) y = r.bottom;
			if (y < r.top) y = r.top;
			pDC->LineTo(x, y);
		}
	}
	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	this->m_nDrwEndSmpXTime = (r.right - x0) / m_fTimeScaleX + m_nDrwBgnSmpXTime;
	if (m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	pDC->SelectObject(pOldPen);

	return true;
}

int CAcqDraw02OverlayOptimize::drawOverlaySlct_All_normal(CDC* pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmSlct);
	int x, y;
	int x0 = r.left;// + this->m_nColumnOffSetX;
	int y0 = this->m_nBaseLineY;
	int bn = 1 / this->m_fTimeScaleX;
	if (bn <= 0) bn = 2;
	//only draw one trial, the current one//;
	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntPhyChnl = m_pMDTrial->getCurntChnlIndx();
	const __int64 dwSample = m_pMDTrial->getTotalSample();

	//all MEG channels;
	double *pData;
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		if (c != nCrntPhyChnl) continue;

		pData = m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;
		pDC->MoveTo(x0, y0);

		__int64 ds = 0;
		for (__int64 s = m_nDrwBgnSmpXTime; s<dwSample; s++) {
			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;
			x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);
			if (y > r.bottom) y = r.bottom;
			if (y < r.top) y = r.top;
			pDC->LineTo(x, y);
		}
	}
	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	this->m_nDrwEndSmpXTime = (r.right - x0) / m_fTimeScaleX + m_nDrwBgnSmpXTime;
	if (m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	pDC->SelectObject(pOldPen);

	return true;
}
//
//int CAcqDraw02OverlayOptimize::drawOverlayMain_All(CDC* pDC, CRect r)
//{
//	if(!this->updateMEGData()) return false;
//
// 	if(this->m_fTimeScaleX < 0.5){
//		this->drawOverlayMain_All_fast(pDC,r);
//	}else{
//		this->drawOverlayMain_All_normal(pDC,r);
//	}
//
//	//this->drawOverlayOptmz_AllInfo(pDC,r);
//
//	return true;
//}

int CAcqDraw02OverlayOptimize::drawOverlayMain_LeftRight(CDC* pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//only draw one trial, the current one//;
	CMeAcqTrialxj *ppMDTrial = this->m_pMDTrial;
	CMeAcgChannelxj **ppMDCG = ppMDTrial->getAllChannelPt();
	const int nTotalChnl = ppMDTrial->getTotalChannel();
	const int nCrntChnl = ppMDTrial->getCurntChnlIndx();
	const __int64 dwSample = ppMDTrial->getTotalSample();

	const int nYleft = r.Height() / 4.0;
	const int nYright = r.Height()*(3.0 / 4.0);

	__int64 x0 = r.left;// + this->m_nColumnOffSetX;
	__int64 y0 = nYleft;
	__int64 bn = 1 / this->m_fTimeScaleX;
	if (bn <= 0) bn = 2;

	//all MEG channels;
	CPen *penCurrentSnsor = NULL;   //select
	//draw left;
	CPen *pOldPen = pDC->SelectObject(&this->m_penXYbar);

	//draw outline;
	pDC->MoveTo(r.left, r.top);
	pDC->LineTo(r.left, r.bottom);
	pDC->MoveTo(r.left, nYleft);
	pDC->LineTo(r.right, nYleft);
	pDC->MoveTo(r.left, nYleft);

	CPen penL; penL.CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	pOldPen = pDC->SelectObject(&penL);

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		if (!this->m_pMegData->isShowChnl4Alltrials(c)) continue;
		if (!this->m_pMegData->isGoodChnl4Alltrials(c)) continue;

		if (-1 == ppMDCG[c]->m_sNameShow.Find(_T("L"))) continue;

		double* pData = ppMDCG[c]->getDataWave();//m_pData;
		pDC->MoveTo(x0, y0);

		__int64 ds = 0;
		for (__int64 s = m_nDrwBgnSmpXTime; s<dwSample; s++) {
			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;
			__int64 x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
			if (y > r.bottom) y = r.bottom;
			if (y < r.top) y = r.top;
			pDC->LineTo(x, y);
		}
	}

	//draw right;
	pDC->SelectObject(&this->m_penXYbar);

	//draw outline;
	pDC->MoveTo(r.left, nYright);
	pDC->LineTo(r.right, nYright);
	pDC->MoveTo(r.left, nYright);

	CPen penR; penR.CreatePen(PS_SOLID, 1, RGB(0, 0, 255));
	pDC->SelectObject(&penR);

	//int x,y;
	x0 = r.left;// + this->m_nColumnOffSetX;
	y0 = nYright;

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		if (!this->m_pMegData->isShowChnl4Alltrials(c)) continue;
		if (-1 == ppMDCG[c]->m_sNameShow.Find(_T("R"))) continue;

		double* pData = ppMDCG[c]->getDataWave();//m_pData;
		pDC->MoveTo(x0, y0);

		__int64 ds = 0;
		for (__int64 s = m_nDrwBgnSmpXTime; s<dwSample; s++) {
			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;
			__int64 x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);
			if (y > r.bottom) y = r.bottom;
			if (y < r.top) y = r.top;
			pDC->LineTo(x, y);
		}
	}
	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	this->m_nDrwEndSmpXTime = (r.right - x0) / m_fTimeScaleX + m_nDrwBgnSmpXTime;
	if (m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	pDC->SelectObject(pOldPen);

	return true;
}

int CAcqDraw02OverlayOptimize::drawOverlayMain_LftRitFrtBck(CDC* pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//only draw one trial, the current one//;
	CMeAcqTrialxj *ppMDTrial = this->m_pMDTrial;
	const int nTotalChnl = this->m_pMDTrial->getTotalChannel();
	const int nCrntChnl = this->m_pMDTrial->getCurntChnlIndx();
	const __int64 dwSample = this->m_pMDTrial->getTotalSample();

	CMeAcgChannelxj **ppMDCG = ppMDTrial->m_ppMDChannelxj;

	const int nYlf = r.Height() / 8.0;
	const int nYlb = r.Height()*(3.0 / 8.0);
	const int nYrf = r.Height()*(5.0 / 8.0);
	const int nYrb = r.Height()*(7.0 / 8.0);

	//int x,y;
	__int64 x0 = r.left;// + this->m_nColumnOffSetX;
	__int64 y0 = nYlf;

	//float *pData;
	//For avoiding slow drawing, use a buffer;
	__int64 bn = 1 / this->m_fTimeScaleX;
	if (bn <= 0) bn = 2;

	//all MEG channels;
	CPen *penCurrentSnsor = NULL;   //select
	//draw left;
	CPen *pOldPen = pDC->SelectObject(&this->m_penXYbar);

	//draw outline;
	pDC->MoveTo(r.left, r.top);
	pDC->LineTo(r.left, r.bottom);
	pDC->MoveTo(r.left, nYlf);
	pDC->LineTo(r.right, nYlf);
	pDC->MoveTo(r.left, nYlf);

	CPen penLF; penLF.CreatePen(PS_SOLID, 1, RGB(125, 255, 0));
	pOldPen = pDC->SelectObject(&penLF);
	double* pData;
	__int64 x = 0, y = 0;
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		if (!this->m_pMegData->isShowChnl4Alltrials(c)) continue;
		if ((-1 == ppMDCG[c]->m_sNameShow.Find(_T("LF"))) &&
			(-1 == ppMDCG[c]->m_sNameShow.Find(_T("LC")))) {
			continue;
		}

		pData = ppMDCG[c]->getDataWave();//m_pData;
		pDC->MoveTo(x0, y0);

		__int64 ds = 0;
		for (__int64 s = m_nDrwBgnSmpXTime; s<dwSample; s++) {
			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;
			x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);
			if (y > r.bottom) y = r.bottom;
			if (y < r.top) y = r.top;
			pDC->LineTo(x, y);
		}
	}

	//Left back;
	pDC->SelectObject(&this->m_penXYbar);

	//draw outline;
	pDC->MoveTo(r.left, nYlb);
	pDC->LineTo(r.right, nYlb);
	pDC->MoveTo(r.left, nYlb);

	CPen penLB; penLB.CreatePen(PS_SOLID, 1, RGB(255, 255, 0));
	pDC->SelectObject(&penLB);

	//int x,y;
	x0 = r.left;// + this->m_nColumnOffSetX;
	y0 = nYlb;

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		if (!this->m_pMegData->isShowChnl4Alltrials(c)) continue;
		if ((-1 == ppMDCG[c]->m_sNameShow.Find(_T("LP"))) &&
			(-1 == ppMDCG[c]->m_sNameShow.Find(_T("LO")))) {
			continue;
		}

		pData = ppMDCG[c]->getDataWave();
		pDC->MoveTo(x0, y0);

		__int64 ds = 0;
		for (__int64 s = m_nDrwBgnSmpXTime; s<dwSample; s++) {
			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;
			x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);
			if (y > r.bottom) y = r.bottom;
			if (y < r.top) y = r.top;
			pDC->LineTo(x, y);
		}
	}

	//right front;
	//Left back;
	pDC->SelectObject(&this->m_penXYbar);

	//draw outline;
	pDC->MoveTo(r.left, nYrf);
	pDC->LineTo(r.right, nYrf);
	pDC->MoveTo(r.left, nYrf);

	CPen penRF; penRF.CreatePen(PS_SOLID, 1, RGB(125, 0, 255));
	pDC->SelectObject(&penRF);

	//int x,y;
	x0 = r.left;// + this->m_nColumnOffSetX;
	y0 = nYrf;

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		if (!this->m_pMegData->isShowChnl4Alltrials(c)) continue;
		if ((-1 == ppMDCG[c]->m_sNameShow.Find(_T("RF"))) &&
			(-1 == ppMDCG[c]->m_sNameShow.Find(_T("RC")))) {
			continue;
		}

		pData = ppMDCG[c]->getDataWave();
		pDC->MoveTo(x0, y0);

		__int64 ds = 0;
		for (__int64 s = m_nDrwBgnSmpXTime; s<dwSample; s++) {
			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;
			x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);
			if (y > r.bottom) y = r.bottom;
			if (y < r.top) y = r.top;
			pDC->LineTo(x, y);
		}
	}

	//
	//right front;
	//Left back;
	pDC->SelectObject(&this->m_penXYbar);

	//draw outline;
	pDC->MoveTo(r.left, nYrb);
	pDC->LineTo(r.right, nYrb);
	pDC->MoveTo(r.left, nYrb);

	CPen penRB; penRB.CreatePen(PS_SOLID, 1, RGB(255, 0, 255));
	pDC->SelectObject(&penRB);

	//int x,y;
	x0 = r.left;// + this->m_nColumnOffSetX;
	y0 = nYrb;

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		if (!this->m_pMegData->isShowChnl4Alltrials(c)) continue;
		if ((-1 == ppMDCG[c]->m_sNameShow.Find(_T("RP"))) &&
			(-1 == ppMDCG[c]->m_sNameShow.Find(_T("RO")))) {
			continue;
		}

		pData = ppMDCG[c]->getDataWave();
		pDC->MoveTo(x0, y0);
		if ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl)) {
			penCurrentSnsor = pDC->SelectObject(&m_penWvFmSlct);
		}
		__int64 ds = 0;
		for (__int64 s = m_nDrwBgnSmpXTime; s<dwSample; s++) {
			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;
			x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);
			if (y > r.bottom) y = r.bottom;
			if (y < r.top) y = r.top;
			pDC->LineTo(x, y);
		}
		if ((penCurrentSnsor) && ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl))) {
			pDC->SelectObject(penCurrentSnsor);
			penCurrentSnsor = NULL;
		}
	}

	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	this->m_nDrwEndSmpXTime = (r.right - x0) / m_fTimeScaleX + m_nDrwBgnSmpXTime;
	if (m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	pDC->SelectObject(pOldPen);

	return true;

	//this->drawOverlayOptmz_LftRitFrtBckInfo(pDC,r,nYlf,nYlb,nYrf,nYrb);

}

int CAcqDraw02OverlayOptimize::drawOverlaySlct_AllInfo(CDC* pDC, CRect r)
{
	if (!this->updateMEGData()) return false;
	//draw information;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//
	//name;
	if (this->m_bShowColumnChnlName) {
		CString s = m_pMegData->getSessionName();//m_sSesionName;
		int nLength = s.GetLength();
		if (nLength > 0) {
			CSize size;
			::GetTextExtentPoint32(pDC->m_hDC, s, s.GetLength(), &size);
			int nChar = size.cx / nLength;
			CString draws = s.Right(nChar * 2);
			pDC->TextOut(r.left - m_nColumnOffSetX, this->m_nBaseLineY - size.cy / 2, draws);
		}
	}
	if (this->m_bShowColumnValue) {
		//measurements;
		CString unit = this->m_pMegData->getSelectUnitMonit(-1);
		double dMin = 0, dMean = 0, dMax = 0, dRMS = 0;
		int nMEG = 0, nEEG = 0, nVisible = 0;
		//this->m_pMegData->getMeasurementResults(dMin,dMean,dMax,dRMS,true);
		//nMEG = this->m_pMegData->getMeasurementResults(dMin, dMean, dMax, dRMS, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG <= 0) {
		//	nEEG = this->m_pMegData->getMeasurementResults(dMin, dMean, dMax, dRMS, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG <= 0) {
		//		nVisible = this->m_pMegData->getMeasurementResults(dMin, dMean, dMax, dRMS, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}

		CString s1, s2, s3, s4;

		s1.Format(_T("Min%0.1f %s"), dMin, unit);
		s2.Format(_T("Mea%0.1f %s"), dMean, unit);
		s3.Format(_T("Max%0.1f %s"), dMax, unit);
		s4.Format(_T("RMS%0.1f %s"), dRMS, unit);

		//s1.Format(_T("Min:%0.1f fT"), dMin);
		//s2.Format(_T("Mea:%0.1f fT"),dMean);
		//s3.Format(_T("Max:%0.1f fT"),dMax);
		//s4.Format(_T("RMS:%0.1f fT"),dRMS);

		CSize size1, size2, size3, size4;
		::GetTextExtentPoint32(pDC->m_hDC, s1, s1.GetLength(), &size1);
		::GetTextExtentPoint32(pDC->m_hDC, s2, s2.GetLength(), &size2);
		::GetTextExtentPoint32(pDC->m_hDC, s3, s3.GetLength(), &size3);
		::GetTextExtentPoint32(pDC->m_hDC, s4, s4.GetLength(), &size4);
		int wmax = max(size1.cx, size2.cx);
		wmax = max(wmax, size3.cx);
		wmax = max(wmax, size4.cx);
		int h = size1.cy;
		pDC->TextOut(r.right - wmax, m_nBaseLineY - 2 * h - 1, s4, s4.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, m_nBaseLineY - h - 1, s3, s3.GetLength());
		pDC->TextOut(r.right - wmax, m_nBaseLineY, s2, s2.GetLength());
		pDC->TextOut(r.right - wmax, m_nBaseLineY + h + 1, s1, s1.GetLength());
	}

	pDC->SetTextColor(oldColor);
	pDC->SetBkColor(oldBg);
	pDC->SelectObject(pFontOld);

	return true;

	//if(this->m_bShowColumnValue){
	//	//measurements;
	//	double dMin=0,dMean=0,dMax=0;
	//	m_pMDTrial->getMeasurementResults(dMin,dMean,dMax,true);
	//	CString s1,s2,s3;
	//	s1.Format(_T("%0.1f fT"),dMin);
	//	s2.Format(_T("%0.1f fT"), dMean);
	//	s3.Format(_T("%0.1f fT"),dMax);
	//	CSize size1,size2,size3;
	//	::GetTextExtentPoint32(pDC->m_hDC,s1,s1.GetLength(), &size1);
	//	::GetTextExtentPoint32(pDC->m_hDC,s2,s2.GetLength(), &size2);
	//	::GetTextExtentPoint32(pDC->m_hDC,s3,s3.GetLength(), &size3);
	//	int wmax =  max(size1.cx,size2.cx); 
	//	wmax =  max(wmax,size3.cx);
	//	int h = size1.cy;
	//	pDC->TextOut(r.right-wmax,m_nBaseLineY-h-1,s3,s3.GetLength());//up maximum;
	//	pDC->TextOut(r.right-wmax,m_nBaseLineY,    s2,s2.GetLength());
	//	pDC->TextOut(r.right-wmax,m_nBaseLineY+h+1,s1,s1.GetLength());
	//}

}

int CAcqDraw02OverlayOptimize::drawOverlaySlct_LeftRightInfo(CDC* pDC, CRect r)//, __int64 nYleft,__int64 nYright)
{
	if (!this->updateMEGData()) return false;

	//measurements;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//

	const int nYleft = r.Height() / 4.0;
	const int nYright = r.Height()*(3.0 / 4.0);


	if (this->m_bShowColumnChnlName) {
		pDC->TextOutW(r.left - this->m_nColumnOffSetX, nYleft - 16, _T("Left"));
		pDC->TextOut(r.left - this->m_nColumnOffSetX, nYright - 16, _T("Right"));
	}

	if (this->m_bShowColumnValue) {
		CString unit = this->m_pMegData->getSelectUnitMonit(-1);
		//left values;
		int nMEG = 0, nEEG = 0, nVisible = 0;
		double dMin = 0, dMean = 0, dMax = 0, dRMS=0;
		////this->m_pMegData->getMeasurementResultsSN(_T("L"),dMin,dMean,dMax,dRMS,true);
		//nMEG = this->m_pMegData->getMeasurementResultsSN(_T("L"), dMin, dMean, dMax, dRMS, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("L"), dMin, dMean, dMax, dRMS, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("L"), dMin, dMean, dMax, dRMS, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}
		CString s1, s2, s3, s4;

		s1.Format(_T("Min%0.1f %s"), dMin, unit);
		s2.Format(_T("Mea%0.1f %s"), dMean, unit);
		s3.Format(_T("Max%0.1f %s"), dMax, unit);
		s4.Format(_T("RMS%0.1f %s"), dRMS, unit);

		//s1.Format(_T("Min:%0.1f fT"),dMin);
		//s2.Format(_T("Mea:%0.1f fT"),dMean);
		//s3.Format(_T("Max:%0.1f fT"),dMax);
		//s4.Format(_T("RMS:%0.1f fT"),dRMS);
		CSize size1, size2, size3, size4;
		::GetTextExtentPoint32(pDC->m_hDC, s1, s1.GetLength(), &size1);
		::GetTextExtentPoint32(pDC->m_hDC, s2, s2.GetLength(), &size2);
		::GetTextExtentPoint32(pDC->m_hDC, s3, s3.GetLength(), &size3);
		::GetTextExtentPoint32(pDC->m_hDC, s4, s4.GetLength(), &size4);
		int wmax = max(size1.cx, size2.cx);
		wmax = max(wmax, size3.cx);
		wmax = max(wmax, size4.cx);
		int h = size1.cy;
		pDC->TextOut(r.right - wmax, nYleft - h - h - 2, s4, s4.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYleft - h - 1, s3, s3.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYleft, s2, s2.GetLength());
		pDC->TextOut(r.right - wmax, nYleft + h + 1, s1, s1.GetLength());

		//right values;
		//this->m_pMegData->getMeasurementResultsSN(_T("R"),dMin,dMean,dMax,dRMS,true);
		//nMEG = this->m_pMegData->getMeasurementResultsSN(_T("R"), dMin, dMean, dMax, dRMS, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("R"), dMin, dMean, dMax, dRMS, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("R"), dMin, dMean, dMax, dRMS, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}

		s1.Format(_T("Min%0.1f %s"), dMin, unit);
		s2.Format(_T("Mea%0.1f %s"), dMean, unit);
		s3.Format(_T("Max%0.1f %s"), dMax, unit);
		s4.Format(_T("RMS%0.1f %s"), dRMS, unit);

		//s1.Format(_T("Min:%0.1f fT"),dMin);
		//s2.Format(_T("Mea:%0.1f fT"), dMean);
		//s3.Format(_T("Max:%0.1f fT"),dMax);
		//s4.Format(_T("RMS:%0.1f fT"),dRMS);
		::GetTextExtentPoint32(pDC->m_hDC, s1, s1.GetLength(), &size1);
		::GetTextExtentPoint32(pDC->m_hDC, s2, s2.GetLength(), &size2);
		::GetTextExtentPoint32(pDC->m_hDC, s3, s3.GetLength(), &size3);
		::GetTextExtentPoint32(pDC->m_hDC, s4, s4.GetLength(), &size4);
		wmax = max(size1.cx, size2.cx);
		wmax = max(wmax, size3.cx);
		wmax = max(wmax, size4.cx);
		h = size1.cy;
		pDC->TextOut(r.right - wmax, nYright - h - h - 2, s4, s4.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYright - h - 1, s3, s3.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYright, s2, s2.GetLength());
		pDC->TextOut(r.right - wmax, nYright + h + 1, s1, s1.GetLength());

	}

	pDC->SetTextColor(oldColor);
	pDC->SetBkColor(oldBg);
	pDC->SelectObject(pFontOld);

	return true;

	//if(this->m_bShowColumnValue){
	//	//left values;
	//	double dMin=0,dMean=0,dMax=0;
	//	m_pMDTrial->getMeasurementResultsSN(_T("L"),dMin,dMean,dMax,true);
	//	CString s1,s2,s3;
	//	s1.Format(_T("%0.1f fT"),dMin);
	//	s2.Format(_T("%0.1f fT"), dMean);
	//	s3.Format(_T("%0.1f fT"),dMax);
	//	CSize size1,size2,size3;
	//	::GetTextExtentPoint32(pDC->m_hDC,s1,s1.GetLength(), &size1);
	//	::GetTextExtentPoint32(pDC->m_hDC,s2,s2.GetLength(), &size2);
	//	::GetTextExtentPoint32(pDC->m_hDC,s3,s3.GetLength(), &size3);
	//	int wmax =  max(size1.cx,size2.cx); 
	//	wmax =  max(wmax,size3.cx);
	//	int h = size1.cy;
	//	pDC->TextOut(r.right-wmax,nYleft-h-1,s3,s3.GetLength());//up maximum;
	//	pDC->TextOut(r.right-wmax,nYleft,    s2,s2.GetLength());
	//	pDC->TextOut(r.right-wmax,nYleft+h+1,s1,s1.GetLength());

	//	//right values;
	//	m_pMDTrial->getMeasurementResultsSN(_T("R"),dMin,dMean,dMax,true);
	//	s1.Format(_T("%0.1f fT"),dMin);
	//	s2.Format(_T("%0.1f fT"), dMean);
	//	s3.Format(_T("%0.1f fT"),dMax);
	//	::GetTextExtentPoint32(pDC->m_hDC,s1,s1.GetLength(), &size1);
	//	::GetTextExtentPoint32(pDC->m_hDC,s2,s2.GetLength(), &size2);
	//	::GetTextExtentPoint32(pDC->m_hDC,s3,s3.GetLength(), &size3);
	//	wmax =  max(size1.cx,size2.cx); 
	//	wmax =  max(wmax,size3.cx);
	//	h = size1.cy;
	//	pDC->TextOut(r.right-wmax,nYright-h-1,s3,s3.GetLength());//up maximum;
	//	pDC->TextOut(r.right-wmax,nYright,    s2,s2.GetLength());
	//	pDC->TextOut(r.right-wmax,nYright+h+1,s1,s1.GetLength());

	//}
}

int CAcqDraw02OverlayOptimize::drawOverlaySlct_LftRitFrtBckInfo(CDC* pDC, CRect r)//, __int64 nYlf,__int64 nYlb,__int64 nYrf,__int64 nYrb)
{
	if (!this->updateMEGData()) return false;
	//measurements;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//

	const int nYlf = r.Height() / 8.0;
	const int nYlb = r.Height()*(3.0 / 8.0);
	const int nYrf = r.Height()*(5.0 / 8.0);
	const int nYrb = r.Height()*(7.0 / 8.0);


	if (this->m_bShowColumnChnlName) {
		pDC->TextOut(r.left - this->m_nColumnOffSetX, nYlf - 16, _T("Left Front"));
		pDC->TextOut(r.left - this->m_nColumnOffSetX, nYlb - 16, _T("Left Back"));
		pDC->TextOut(r.left - this->m_nColumnOffSetX, nYrf - 16, _T("Right Front"));
		pDC->TextOut(r.left - this->m_nColumnOffSetX, nYrb - 16, _T("Right Back"));
	}
	if (this->m_bShowColumnValue) {
		CString unit = this->m_pMegData->getSelectUnitMonit(-1);
		int nMEG = 0, nEEG = 0, nVisible = 0;
		//left values;
		double dMin = 0, dMean = 0, dMax = 0, dRMS = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0, a1 = 0, a2 = 0, a3 = 0, a4 = 0;
		////m_pMegData->getMeasurementResultsSN(_T("LF"),b1,b2,b3,b4,true);
		//nMEG = this->m_pMegData->getMeasurementResultsSN(_T("LF"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("LF"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("LF"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}

		////m_pMegData->getMeasurementResultsSN(_T("LC"),a1,a2,a3,a4, true);
		//nMEG = this->m_pMegData->getMeasurementResultsSN(_T("LC"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("LC"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("LC"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}

		dMin = min(a1, b1); dMax = max(a3, b3); dMean = (b2 + a2) / 2.0;
		if (m_bShowSelectTimeWndPeaks) dRMS = max(a4, b4);
		else dRMS = (a4 + b4) / 2.0;

		CString s1, s2, s3, s4;

		s1.Format(_T("Min%0.1f %s"), dMin, unit);
		s2.Format(_T("Mea%0.1f %s"), dMean, unit);
		s3.Format(_T("Max%0.1f %s"), dMax, unit);
		s4.Format(_T("RMS%0.1f %s"), dRMS, unit);

		//s1.Format(_T("Min:%0.1f fT"),dMin);
		//s2.Format(_T("Mea:%0.1f fT"),dMean);
		//s3.Format(_T("Max:%0.1f fT"),dMax);
		//s4.Format(_T("RMs:%0.1f fT"),dRMS);

		CSize size1, size2, size3, size4;
		::GetTextExtentPoint32(pDC->m_hDC, s1, s1.GetLength(), &size1);
		::GetTextExtentPoint32(pDC->m_hDC, s2, s2.GetLength(), &size2);
		::GetTextExtentPoint32(pDC->m_hDC, s3, s3.GetLength(), &size3);
		::GetTextExtentPoint32(pDC->m_hDC, s4, s4.GetLength(), &size4);
		int wmax = max(size1.cx, size2.cx);
		wmax = max(wmax, size3.cx);
		wmax = max(wmax, size4.cx);
		int h = size1.cy;
		pDC->TextOut(r.right - wmax, nYlf - h - h - 2, s4, s4.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYlf - h - 1, s3, s3.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYlf, s2, s2.GetLength());
		pDC->TextOut(r.right - wmax, nYlf + h + 1, s1, s1.GetLength());

		////right values;
		////m_pMegData->getMeasurementResultsSN(_T("LP"),b1,b2,b3,b4,true);
		//nMEG = this->m_pMegData->getMeasurementResultsSN(_T("LP"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("LP"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("LP"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}

		////m_pMegData->getMeasurementResultsSN(_T("LO"),a1,a2,a3,a4, true);
		//nMEG = this->m_pMegData->getMeasurementResultsSN(_T("LO"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("LO"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("LO"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}

		dMin = min(a1, b1); dMax = max(a3, b3); dMean = (b2 + a2) / 2.0;
		if (m_bShowSelectTimeWndPeaks) dRMS = max(a4, b4);
		else dRMS = (a4 + b4) / 2.0;


		s1.Format(_T("Min%0.1f %s"), dMin, unit);
		s2.Format(_T("Mea%0.1f %s"), dMean, unit);
		s3.Format(_T("Max%0.1f %s"), dMax, unit);
		s4.Format(_T("RMS%0.1f %s"), dRMS, unit);
		//s1.Format(_T("Min:%0.1f fT"),dMin);
		//s2.Format(_T("Mea:%0.1f fT"),dMean);
		//s3.Format(_T("Max:%0.1f fT"),dMax);
		//s4.Format(_T("RMS:%0.1f fT"),dRMS);

		::GetTextExtentPoint32(pDC->m_hDC, s1, s1.GetLength(), &size1);
		::GetTextExtentPoint32(pDC->m_hDC, s2, s2.GetLength(), &size2);
		::GetTextExtentPoint32(pDC->m_hDC, s3, s3.GetLength(), &size3);
		::GetTextExtentPoint32(pDC->m_hDC, s4, s4.GetLength(), &size4);
		wmax = max(size1.cx, size2.cx);
		wmax = max(wmax, size3.cx);
		wmax = max(wmax, size4.cx);
		h = size1.cy;
		pDC->TextOut(r.right - wmax, nYlb - h - h - 2, s4, s4.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYlb - h - 1, s3, s3.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYlb, s2, s2.GetLength());
		pDC->TextOut(r.right - wmax, nYlb + h + 1, s1, s1.GetLength());


		////m_pMegData->getMeasurementResultsSN(_T("RF"),b1,b2,b3,b4,true);
		//nMEG = this->m_pMegData->getMeasurementResultsSN(_T("RF"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("RF"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("RF"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}

		////m_pMegData->getMeasurementResultsSN(_T("RC"),a1,a2,a3,a4,true);
		//nMEG = this->m_pMegData->getMeasurementResultsSN(_T("RC"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("RC"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("RC"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}

		dMin = min(a1, b1); dMax = max(a3, b3); dMean = (b2 + a2) / 2.0;
		if (m_bShowSelectTimeWndPeaks) dRMS = max(a4, b4);
		else dRMS = (a4 + b4) / 2.0;

		s1.Format(_T("Min%0.1f %s"), dMin, unit);
		s2.Format(_T("Mea%0.1f %s"), dMean, unit);
		s3.Format(_T("Max%0.1f %s"), dMax, unit);
		s4.Format(_T("RMS%0.1f %s"), dRMS, unit);
		//s1.Format(_T("Min:%0.1f fT"),dMin);
		//s2.Format(_T("Mea:%0.1f fT"),dMean);
		//s3.Format(_T("Max:%0.1f fT"),dMax);
		//s4.Format(_T("RMS:%0.1f fT"),dRMS);

		::GetTextExtentPoint32(pDC->m_hDC, s1, s1.GetLength(), &size1);
		::GetTextExtentPoint32(pDC->m_hDC, s2, s2.GetLength(), &size2);
		::GetTextExtentPoint32(pDC->m_hDC, s3, s3.GetLength(), &size3);
		::GetTextExtentPoint32(pDC->m_hDC, s4, s4.GetLength(), &size4);
		wmax = max(size1.cx, size2.cx);
		wmax = max(wmax, size3.cx);
		wmax = max(wmax, size4.cx);
		h = size1.cy;
		pDC->TextOut(r.right - wmax, nYrf - h - h - 1, s4, s4.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYrf - h - 1, s3, s3.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYrf, s2, s2.GetLength());
		pDC->TextOut(r.right - wmax, nYrf + h + 1, s1, s1.GetLength());


		////m_pMegData->getMeasurementResultsSN(_T("RP"),b1,b2,b3,b4,true);
		//nMEG = this->m_pMegData->getMeasurementResultsSN(_T("RP"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("RP"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("RP"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}

		////m_pMegData->getMeasurementResultsSN(_T("RO"),a1,a2,a3,a4,true);
		//nMEG = this->m_pMegData->getMeasurementResultsSN(_T("RO"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("RO"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("RO"), a1, a2, a3, a4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}

		dMin = min(a1, b1); dMax = max(a3, b3); dMean = (b2 + a2) / 2.0;
		if (m_bShowSelectTimeWndPeaks) dRMS = max(a4, b4);
		else dRMS = (a4 + b4) / 2.0;


		s1.Format(_T("Min%0.1f %s"), dMin, unit);
		s2.Format(_T("Mea%0.1f %s"), dMean, unit);
		s3.Format(_T("Max%0.1f %s"), dMax, unit);
		s4.Format(_T("RMS%0.1f %s"), dRMS, unit);

		//s1.Format(_T("Min:%0.1f fT"),dMin);
		//s2.Format(_T("Mea:%0.1f fT"),dMean);
		//s3.Format(_T("Max:%0.1f fT"),dMax);
		//s4.Format(_T("RMS:%0.1f fT"),dRMS);
		::GetTextExtentPoint32(pDC->m_hDC, s1, s1.GetLength(), &size1);
		::GetTextExtentPoint32(pDC->m_hDC, s2, s2.GetLength(), &size2);
		::GetTextExtentPoint32(pDC->m_hDC, s3, s3.GetLength(), &size3);
		::GetTextExtentPoint32(pDC->m_hDC, s4, s4.GetLength(), &size4);
		wmax = max(size1.cx, size2.cx);
		wmax = max(wmax, size3.cx);
		wmax = max(wmax, size4.cx);
		h = size1.cy;
		pDC->TextOut(r.right - wmax, nYrb - h - h - 2, s3, s3.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYrb - h - 1, s3, s3.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYrb, s2, s2.GetLength());
		pDC->TextOut(r.right - wmax, nYrb + h + 1, s1, s1.GetLength());
	}

	pDC->SetTextColor(oldColor);
	pDC->SetBkColor(oldBg);
	pDC->SelectObject(pFontOld);

	return true;

	//if(this->m_bShowColumnValue){
	//	//left values;
	//	double dMin=0,dMean=0,dMax=0, b1,b2,b3,a1,a2,a3;
	//	m_pMDTrial->getMeasurementResultsSN(_T("LF"),b1,b2,b3,true);
	//	m_pMDTrial->getMeasurementResultsSN(_T("LC"),a1,a2,a3,true);
	//	dMin = min(a1,b1); dMax = max(a3,b3); dMean=(b2+a2)/2.0;

	//	CString s1,s2,s3;
	//	s1.Format(_T("%0.1f fT"),dMin);
	//	s2.Format(_T("%0.1f fT"), dMean);
	//	s3.Format(_T("%0.1f fT"),dMax);
	//	CSize size1,size2,size3;
	//	::GetTextExtentPoint32(pDC->m_hDC,s1,s1.GetLength(), &size1);
	//	::GetTextExtentPoint32(pDC->m_hDC,s2,s2.GetLength(), &size2);
	//	::GetTextExtentPoint32(pDC->m_hDC,s3,s3.GetLength(), &size3);
	//	int wmax =  max(size1.cx,size2.cx); 
	//	wmax =  max(wmax,size3.cx);
	//	int h = size1.cy;
	//	pDC->TextOut(r.right-wmax,nYlf-h-1,s3,s3.GetLength());//up maximum;
	//	pDC->TextOut(r.right-wmax,nYlf,    s2,s2.GetLength());
	//	pDC->TextOut(r.right-wmax,nYlf+h+1,s1,s1.GetLength());

	//	//right values;
	//	m_pMDTrial->getMeasurementResultsSN(_T("LP"),b1,b2,b3,true);
	//	m_pMDTrial->getMeasurementResultsSN(_T("LO"),a1,a2,a3,true);
	//	dMin = min(a1,b1); dMax = max(a3,b3); dMean=(b2+a2)/2.0;

	//	s1.Format(_T("%0.1f fT"),dMin);
	//	s2.Format(_T("%0.1f fT"), dMean);
	//	s3.Format(_T("%0.1f fT"),dMax);
	//	::GetTextExtentPoint32(pDC->m_hDC,s1,s1.GetLength(), &size1);
	//	::GetTextExtentPoint32(pDC->m_hDC,s2,s2.GetLength(), &size2);
	//	::GetTextExtentPoint32(pDC->m_hDC,s3,s3.GetLength(), &size3);
	//	wmax =  max(size1.cx,size2.cx); 
	//	wmax =  max(wmax,size3.cx);
	//	h = size1.cy;
	//	pDC->TextOut(r.right-wmax,nYlb-h-1,s3,s3.GetLength());//up maximum;
	//	pDC->TextOut(r.right-wmax,nYlb,    s2,s2.GetLength());
	//	pDC->TextOut(r.right-wmax,nYlb+h+1,s1,s1.GetLength());


	//	m_pMDTrial->getMeasurementResultsSN(_T("RF"),b1,b2,b3,true);
	//	m_pMDTrial->getMeasurementResultsSN(_T("RC"),a1,a2,a3,true);
	//	dMin = min(a1,b1); dMax = max(a3,b3); dMean=(b2+a2)/2.0;

	//	s1.Format(_T("%0.1f fT"),dMin);
	//	s2.Format(_T("%0.1f fT"), dMean);
	//	s3.Format(_T("%0.1f fT"),dMax);
	//	::GetTextExtentPoint32(pDC->m_hDC,s1,s1.GetLength(), &size1);
	//	::GetTextExtentPoint32(pDC->m_hDC,s2,s2.GetLength(), &size2);
	//	::GetTextExtentPoint32(pDC->m_hDC,s3,s3.GetLength(), &size3);
	//	wmax =  max(size1.cx,size2.cx); 
	//	wmax =  max(wmax,size3.cx);
	//	h = size1.cy;
	//	pDC->TextOut(r.right-wmax,nYrf-h-1,s3,s3.GetLength());//up maximum;
	//	pDC->TextOut(r.right-wmax,nYrf,    s2,s2.GetLength());
	//	pDC->TextOut(r.right-wmax,nYrf+h+1,s1,s1.GetLength());


	//	m_pMDTrial->getMeasurementResultsSN(_T("RP"),b1,b2,b3,true);
	//	m_pMDTrial->getMeasurementResultsSN(_T("RO"),a1,a2,a3,true);
	//	dMin = min(a1,b1); dMax = max(a3,b3); dMean=(b2+a2)/2.0;

	//	s1.Format(_T("%0.1f fT"),dMin);
	//	s2.Format(_T("%0.1f fT"), dMean);
	//	s3.Format(_T("%0.1f fT"),dMax);
	//	::GetTextExtentPoint32(pDC->m_hDC,s1,s1.GetLength(), &size1);
	//	::GetTextExtentPoint32(pDC->m_hDC,s2,s2.GetLength(), &size2);
	//	::GetTextExtentPoint32(pDC->m_hDC,s3,s3.GetLength(), &size3);
	//	wmax =  max(size1.cx,size2.cx); 
	//	wmax =  max(wmax,size3.cx);
	//	h = size1.cy;
	//	pDC->TextOut(r.right-wmax,nYrb-h-1,s3,s3.GetLength());//up maximum;
	//	pDC->TextOut(r.right-wmax,nYrb,    s2,s2.GetLength());
	//	pDC->TextOut(r.right-wmax,nYrb+h+1,s1,s1.GetLength());

	//}

}

