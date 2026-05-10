#include "stdafx.h"
#include "AcqDraw03CulumnOptimize.h"


CAcqDraw03CulumnOptimize::CAcqDraw03CulumnOptimize()
{
}


CAcqDraw03CulumnOptimize::~CAcqDraw03CulumnOptimize()
{
}

int CAcqDraw03CulumnOptimize::_drawColumnChannelNameMain(CDC *pDC, CRect r)
{
	//check parameters;
	if (!this->m_bShowColumnChnlName) return false;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntChnl = m_pMDTrial->getCurntChnlIndx();
	int nTP = this->m_pMDTrial->getTotalChannel();

	//draw information;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//

	int y0 = m_nColumnOffSetY;//-m_nViewWaveLengthizeChannelNameMax.cy/2;
	int x0 = r.left;
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn

	//all MEG channels' names;
	CString s, sv;
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		s = this->m_pMegData->getChnlNameMonit(c, true);
		if (s.IsEmpty()) continue;
		y0 += m_nColumnBlockH;

		//draw Channel name;
		pDC->TextOut(x0, y0, s);


		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
			y0 = m_nColumnOffSetY;
		}
	}

	pDC->SetBkColor(oldBg);
	pDC->SetTextColor(oldColor);
	pDC->SelectObject(pFontOld);

	return true;
}

int CAcqDraw03CulumnOptimize::_drawColumnChannelNameSlct(CDC *pDC, CRect r)
{
	//check parameters;
	if (!this->m_bShowColumnChnlName) return false;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntChnl = m_pMDTrial->getCurntChnlIndx();
	int nTP = this->m_pMDTrial->getTotalChannel();

	//draw information;
	COLORREF oldColor = pDC->SetTextColor(RGB(255, 0, 0));//m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//

	int y0 = m_nColumnOffSetY;//-m_nViewWaveLengthizeChannelNameMax.cy/2;
	int x0 = r.left;
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn

	//all MEG channels' names;
	CString s, sv;
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		s = this->m_pMegData->getChnlNameMonit(c, true);
		if (s.IsEmpty()) continue;
		y0 += m_nColumnBlockH;

		//draw Channel name;
		if (c == nCrntChnl) {
			pDC->TextOut(x0, y0, s);
		}


		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
			y0 = m_nColumnOffSetY;
		}
	}

	pDC->SetBkColor(oldBg);
	pDC->SetTextColor(oldColor);
	pDC->SelectObject(pFontOld);

	return true;
}

int CAcqDraw03CulumnOptimize::_drawColumnDataValuesSlct(CDC *pDC, CRect r)
{
	//check parameters;
	if (!this->m_bShowColumnValue) return false;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntChnl = m_pMDTrial->getCurntChnlIndx();
	int nTP = this->m_pMDTrial->getTotalChannel();

	//draw information;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//
	int y0 = m_nColumnOffSetY;
	int x0 = r.left + m_nColumnOffSetX;
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn

	if (this->m_szColumnValue.cx <= 36) {
		this->m_szColumnValue.cx = 40;
	}
	__int64 xLmt = x0 + m_nColumnBlockW - m_szColumnValue.cx + 6;
	//TRACE(_T("%d %d \n"), xLmt,txtsz.cx);
	CString sv;
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		if (!this->m_pMegData->getChnlShow_PhycVirt(c)) continue;//getChnlName_PhycVirt(c,true);
		sv = this->m_pMegData->getSelectDataValueUnitMonit(c, -1, -1, m_bShowSelectTimeWndPeaks);
		//	double v = this->m_pMegData->getSelectData(c,-1,-1);
		//if(abs(v) < 1000){
		//	sv.Format(_T("%0.1ffT"),v);
		//}else{
		//	sv.Format(_T("%0.2fpT"),v/1000);
		//}

		y0 += m_nColumnBlockH;

		//draw value;
		if (c == nCrntChnl) {
			COLORREF oldColor = pDC->SetTextColor(RGB(255, 0, 0));

			pDC->TextOut(xLmt, y0, sv);

			pDC->SetTextColor(m_cText);
		} else {
			pDC->TextOut(xLmt, y0, sv);
		}

		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
			xLmt = x0 + m_nColumnOffSetX + m_nColumnBlockW - m_szColumnValue.cx + 6;
			//TRACE(_T("%d %d \n"), xLmt,m_szColumnValue.cx);
			y0 = m_nColumnOffSetY;
		}
	}

	pDC->SetBkColor(oldBg);
	pDC->SetTextColor(oldColor);
	pDC->SelectObject(pFontOld);

	return true;
}

int CAcqDraw03CulumnOptimize::_drawColumnChannelBaseLineMain(CDC *pDC, CRect r)
{
	//check parameters;
	if (!m_bDrawBaseLine) return false;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//draw information;
	CPen *pOldPen = pDC->SelectObject(&this->m_penBsln);

	const int nTotalChnlShow = this->m_pMegData->getTotalChnlMonit(true);
	//all MEG channels;
	int y0 = m_nColumnOffSetY;
	int x0 = r.left + m_nColumnOffSetX;
	int xLmt = 0;
	if (this->m_bShowColumnValue) {
		xLmt = this->m_szColumnValue.cx;
	}

	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn
	for (int c = 0; c< nTotalChnlShow; c++) {//draw all channels;
		y0 += m_nColumnBlockH;
		//draw base line;
		pDC->MoveTo(x0, y0);
		pDC->LineTo(x0 + m_nColumnBlockW - xLmt, y0);
		//
		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
			x0 += this->m_nColumnOffSetX;
			if (this->m_bShowColumnValue) {
				xLmt = this->m_szColumnValue.cx;
			}
			y0 = m_nColumnOffSetY;//set y to top;
		}
	}

	pDC->SelectObject(pOldPen);

	return true;
}

int CAcqDraw03CulumnOptimize::drawColumnTimeMain(CDC *pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//draw information;
	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmGood);
	__int64 y0 = m_nColumnOffSetY;
	__int64 x0 = r.left + m_nColumnOffSetX;
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn

	const int nTotalChnl = this->m_pMDTrial->getTotalChannel();//getTotalChannel();
	const int nCrntChnl = this->m_pMDTrial->getCurntChnlIndx();
	int nTPC = this->m_pMDTrial->getTotalChannel();
	const __int64 dwSample = this->m_pMDTrial->getTotalSample();
	__int64 xLmt = x0 + m_nColumnBlockW;

	if (this->m_bShowColumnValue) {
		xLmt -= this->m_szColumnValue.cx;
	}

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;

		y0 += m_nColumnBlockH;
		pDC->MoveTo(x0, y0);

		__int64 ds = 0;//draw sample;
		__int64 s0 = 0; if (this->m_nDrwBgnSmpXTime > 0) s0 = this->m_nDrwBgnSmpXTime;//in case at the end of data, 
		if (this->m_pMegData->isGoodChnl4Alltrials(c)) {
			pDC->SelectObject(&m_penWvFmGood);

			for (__int64 s = s0; s<dwSample; s++) {
				ds = s - this->m_nDrwBgnSmpXTime;
				if (ds < 0) continue;//wait;
				__int64 x = x0 + ds*this->m_fTimeScaleX;
				if (x > xLmt) {
					m_nDrwEndSmpXTime = s;
					break;//not go beyond the rect;
				}
				__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
				pDC->LineTo(x, y);
			}
		} else {
			pDC->SelectObject(&m_penWvFmBad);

			for (__int64 s = s0; s<dwSample; s++) {
				ds = s - this->m_nDrwBgnSmpXTime;
				if (ds < 0) continue;//wait;
				__int64 x = x0 + ds*this->m_fTimeScaleX;
				if (x > xLmt) break;//not go beyond the rect;
				__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
				pDC->LineTo(x, y);
			}
		}

		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
			x0 += this->m_nColumnOffSetX;
			xLmt = x0 + m_nColumnBlockW;
			if (this->m_bShowColumnValue) {
				xLmt -= this->m_szColumnValue.cx;
			}
			y0 = m_nColumnOffSetY;//set y to top;
		}
	}
	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	//this->m_nDrwEndSmpXTime = (r.right - x0)/m_fTimeScaleX + m_nDrwBgnSmpXTime;
	//if(m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	pDC->SelectObject(pOldPen);

	return true;
}

int CAcqDraw03CulumnOptimize::drawColumnTimeSlct(CDC *pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//draw information;
	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmSlct);
	__int64 y0 = m_nColumnOffSetY;
	__int64 x0 = r.left + m_nColumnOffSetX;
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn

	const int nTotalChnl = this->m_pMDTrial->getTotalChannel();//getTotalChannel();
	const int nCrntChnl = this->m_pMDTrial->getCurntChnlIndx();
	int nTPC = this->m_pMDTrial->getTotalChannel();
	const __int64 dwSample = this->m_pMDTrial->getTotalSample();
	__int64 xLmt = x0 + m_nColumnBlockW;
	if (this->m_bShowColumnValue) {
		xLmt -= this->m_szColumnValue.cx;
	}
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;

		y0 += m_nColumnBlockH;
		pDC->MoveTo(x0, y0);

		__int64 ds = 0;//draw sample;
		__int64 s0 = 0; if (this->m_nDrwBgnSmpXTime > 0) s0 = this->m_nDrwBgnSmpXTime;//in case at the end of data, 
		if (c == nCrntChnl) {
			for (__int64 s = s0; s<dwSample; s++) {
				ds = s - this->m_nDrwBgnSmpXTime;
				if (ds < 0) continue;//wait;
				__int64 x = x0 + ds*this->m_fTimeScaleX;
				if (x > xLmt) {
					m_nDrwEndSmpXTime = s;
					break;//not go beyond the rect;
				}
				double zoom = m_pMegData->getShowZoomChnlMonit(c);
				__int64 y = y0 - pData[s] * zoom;
				pDC->LineTo(x, y);
			}
		}

		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
			x0 += this->m_nColumnOffSetX;
			xLmt = x0 + m_nColumnBlockW;
			if (this->m_bShowColumnValue) {
				xLmt -= this->m_szColumnValue.cx;
			}
			y0 = m_nColumnOffSetY;//set y to top;
		}
	}

	pDC->SelectObject(pOldPen);

	return true;
}

int CAcqDraw03CulumnOptimize::drawColumnTimeXMain(CDC* pDC, CRect r)
{
	//This function is designed for deal with huge data which may cause problems;
	//ASSERT(this->m_fTimeScaleX < 0.1);//at least ten sample for one points;
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//draw information;
	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmGood);
	__int64 y0 = m_nColumnOffSetY;
	__int64 x0 = r.left + m_nColumnOffSetX;
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn
	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntChnl = m_pMDTrial->getCurntChnlIndx();
	int nTPC = this->m_pMDTrial->getTotalChannel();
	const __int64 dwSample = this->m_pMDTrial->getTotalSample();
	__int64 dwStep = 1.0 / this->m_fTimeScaleX;//ASSERT(dwStep >= 10);
	__int64 x, y, ds, xLmt;
	xLmt = x0 + m_nColumnBlockW;
	if (this->m_bShowColumnValue) {
		xLmt -= this->m_szColumnValue.cx;
	}
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);//getChannMEGData(c);
		if (!pData) continue;

		y0 += m_nColumnBlockH;
		ds = 0;//draw sample;
		__int64 s0 = 0; if (this->m_nDrwBgnSmpXTime > 0) s0 = this->m_nDrwBgnSmpXTime;//in case at the end of data, 
		__int64 dSmapleX = dwSample - dwStep;

		double dMin = 0, dMax = 0;
		pDC->MoveTo(x0, y0);
		if (m_pMegData->isGoodChnl4Alltrials(c)) {
			pDC->SelectObject(&m_penWvFmGood);

			for (__int64 s = s0; s<dSmapleX;) {
				__int64 dwMS = s + dwStep;
				dMin = dMax = pData[s];
				for (s++; s < dwMS; s++) {
					if (pData[s] < dMin) dMin = pData[s];
					else if (pData[s] > dMax) dMax = pData[s];
				}
				ds = s - this->m_nDrwBgnSmpXTime;
				if (ds < 0) continue;//wait;
				x = x0 + ds*this->m_fTimeScaleX;
				if (x > xLmt) break;//not go beyond the rect;
				y = y0 - dMin*m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
				pDC->LineTo(x, y);
				y = y0 - dMax*m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
				pDC->LineTo(x, y);
			}
		} else {
			pDC->SelectObject(&m_penWvFmBad);

			for (__int64 s = s0; s<dSmapleX;) {
				__int64 dwMS = s + dwStep;
				dMin = dMax = pData[s];
				for (s++; s < dwMS; s++) {
					if (pData[s] < dMin) dMin = pData[s];
					else if (pData[s] > dMax) dMax = pData[s];
				}
				ds = s - this->m_nDrwBgnSmpXTime;
				if (ds < 0) continue;//wait;
				x = x0 + ds*this->m_fTimeScaleX;
				if (x > xLmt) break;//not go beyond the rect;
				y = y0 - dMin*m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
				pDC->LineTo(x, y);
				y = y0 - dMax*m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
				pDC->LineTo(x, y);
			}
		}


		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
			x0 += this->m_nColumnOffSetX;
			xLmt = x0 + m_nColumnBlockW;
			if (this->m_bShowColumnValue) {
				xLmt -= this->m_szColumnValue.cx;
			}
			y0 = m_nColumnOffSetY;//set y to top;
		}
	}
	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	//this->m_nDrwEndSmpXTime = (r.right - x0)/m_fTimeScaleX + m_nDrwBgnSmpXTime;
	//if(m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	pDC->SelectObject(pOldPen);

	return true;
}

int CAcqDraw03CulumnOptimize::drawColumnTimeXSlct(CDC* pDC, CRect r)
{
	//This function is designed for deal with huge data which may cause problems;
	//ASSERT(this->m_fTimeScaleX < 0.1);//at least ten sample for one points;
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//draw information;
	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmSlct);
	__int64 y0 = m_nColumnOffSetY;
	__int64 x0 = r.left + m_nColumnOffSetX;
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn
	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntChnl = m_pMDTrial->getCurntChnlIndx();
	int nTPC = this->m_pMDTrial->getTotalChannel();
	const __int64 dwSample = this->m_pMDTrial->getTotalSample();
	__int64 dwStep = 1.0 / this->m_fTimeScaleX;//ASSERT(dwStep >= 10);
	__int64 x, y, ds, xLmt;
	xLmt = x0 + m_nColumnBlockW;
	if (this->m_bShowColumnValue) {
		xLmt -= this->m_szColumnValue.cx;
	}
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);//getChannMEGData(c);
		if (!pData) continue;

		y0 += m_nColumnBlockH;
		ds = 0;//draw sample;
		__int64 s0 = 0; if (this->m_nDrwBgnSmpXTime > 0) s0 = this->m_nDrwBgnSmpXTime;//in case at the end of data, 
		__int64 dSmapleX = dwSample - dwStep;

		double dMin = 0, dMax = 0;
		pDC->MoveTo(x0, y0);
		if (c == nCrntChnl) {
			for (__int64 s = s0; s<dSmapleX;) {
				__int64 dwMS = s + dwStep;
				dMin = dMax = pData[s];
				for (s++; s < dwMS; s++) {
					if (pData[s] < dMin) dMin = pData[s];
					else if (pData[s] > dMax) dMax = pData[s];
				}
				ds = s - this->m_nDrwBgnSmpXTime;
				if (ds < 0) continue;//wait;
				x = x0 + ds*this->m_fTimeScaleX;
				if (x > xLmt) {
					m_nDrwEndSmpXTime = s;
					break;//not go beyond the rect;
				}
				y = y0 - dMin*m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
				pDC->LineTo(x, y);
				y = y0 - dMax*m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
				pDC->LineTo(x, y);
			}
		}

		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
			x0 += this->m_nColumnOffSetX;
			xLmt = x0 + m_nColumnBlockW;
			if (this->m_bShowColumnValue) {
				xLmt -= this->m_szColumnValue.cx;
			}
			y0 = m_nColumnOffSetY;//set y to top;
		}
	}

	pDC->SelectObject(pOldPen);

	return true;
}
