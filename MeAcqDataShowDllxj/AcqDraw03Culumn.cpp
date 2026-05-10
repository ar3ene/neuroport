#include "stdafx.h"
#include "AcqDraw03Culumn.h"


CAcqDraw03Culumn::CAcqDraw03Culumn()
{
}


CAcqDraw03Culumn::~CAcqDraw03Culumn()
{
}

int CAcqDraw03Culumn::_calculateColumnBlockH(CDC *pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;
	if (m_nDrawColumnNo < SHOW_COLUMN_MIN) m_nDrawColumnNo = SHOW_COLUMN_MIN;
	if (m_nDrawColumnNo > SHOW_COLUMN_MAX) m_nDrawColumnNo = SHOW_COLUMN_MAX;

	this->m_nTotalShowChnl = this->m_pMegData->getTotalChnlMonit(true);
	if (m_nTotalShowChnl <= 0) {
		CString s;
		s.Format(_T("No sensor for showing?, at least %d is necessary!!"), MIN_NUM_CHANL4DRAWING);
		::AfxMessageBox(s);//_T("No sensor for showing?, at least one is necessary!!"));
		this->m_nTotalShowChnl = MIN_NUM_CHANL4DRAWING;
	} else if (m_nTotalShowChnl > MAX_NUM_CHANL4DRAWING) {
		CString s;
		s.Format(_T("Too many sensor (%d) for showing?, no more than %d channels can be handled!!"), m_nTotalShowChnl, MAX_NUM_CHANL4DRAWING);
		::AfxMessageBox(s);//_T("No sensor for showing?, at least one is necessary!!"));
		this->m_nTotalShowChnl = MAX_NUM_CHANL4DRAWING;

	}

	CRect rdc = r;
	//calculate how many channels for each column;
	this->m_nColumnBlockC = m_nTotalShowChnl / this->m_nDrawColumnNo;//how many channel in each column;
	if (m_nTotalShowChnl%this->m_nDrawColumnNo) this->m_nColumnBlockC++;//can not equaly divided;

	//calculate Y interval for each column;
	if (this->m_nColumnBlockC < 1) this->m_nColumnBlockC = 1;
	this->m_nColumnBlockH = (rdc.Height() - this->m_nEndOffY - this->m_nColumnOffSetY) / (m_nColumnBlockC + 1);

	//calculate X interval for each column;
	int cw = r.Width() / this->m_nDrawColumnNo;//divid whole square with columns;
	this->m_nColumnBlockW = cw - this->m_nColumnOffSetX - this->m_nEndOffX;

	return true;
}

int CAcqDraw03Culumn::_drawColumnChannelName(CDC *pDC, CRect r)
{
	//check parameters;
	if (!this->m_bShowColumnChnlName) return false;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	const int nTotalChnl = this->m_pMDTrial->getTotalChannel(); if (nTotalChnl <= 0) return false;
	const __int64 nSample = this->m_pMDTrial->getTotalSample(); if (nSample <= 0) return false;
	const int nCrntChnl = this->m_pMDTrial->getCurntChnlIndx();

	//draw information;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//

	int y0 = m_nColumnOffSetY - m_szColumnChnlName.cy / 2; 
	int x0 = r.left+1;
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn

	//all MEG channels' names;
	CString s, sv;
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);//getChannMEGData(c);
		if (!pData) continue;
		s = this->m_pMegData->getChnlNameMonit(c, true);
		if (s.IsEmpty()) {
			s.Format(_T("No Name:%d"), c);
		}

		y0 += m_nColumnBlockH;

		//draw Channel name;
		if (c == nCrntChnl) {
			COLORREF oldColor = pDC->SetTextColor(RGB(255, 0, 0));  
			pDC->TextOut(x0, y0, s);

			pDC->SetTextColor(m_cText);
		} else {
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

int CAcqDraw03Culumn::_drawColumnDataValues(CDC *pDC, CRect r)
{
	//check parameters;
	if (!this->m_bShowColumnValue) return false;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntChnl = m_pMDTrial->getCurntChnlIndx();
 
	//draw information;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//

	int y0 = m_nColumnOffSetY - m_szColumnValue.cy / 2;
	int x0 = r.left + 1+ m_nColumnOffSetX;
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn

	if (this->m_szColumnValue.cx <= DRAW_VALUE_SIZEX_MIN) {
		this->m_szColumnValue.cx = DRAW_VALUE_SIZEX_MIN;
	}
	__int64 xLmt = x0 + m_nColumnBlockW - m_szColumnValue.cx + 1;// DRAW_VALUE_SPACE_MIN;
	//TRACE(_T("%d %d \n"), xLmt,txtsz.cx);
	CString sv;
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);//getChannMEGData(c);
		if (!pData) continue;
		sv = this->m_pMegData->getSelectDataValueUnitMonit(c, -1, -1, m_bShowSelectTimeWndPeaks);
		if (sv.IsEmpty()) {
			sv.Format(_T("No Value:%d"), c);
		}
	
		y0 += m_nColumnBlockH;

		//draw Channel name;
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
			xLmt = x0 + m_nColumnOffSetX + m_nColumnBlockW - m_szColumnValue.cx + DRAW_VALUE_SPACE_MIN;
			//TRACE(_T("%d %d \n"), xLmt,m_szColumnValue.cx);
			y0 = m_nColumnOffSetY;
		}
	}

	pDC->SetBkColor(oldBg);
	pDC->SetTextColor(oldColor);
	pDC->SelectObject(pFontOld);

	return true;

	//	double v = this->m_pMegData->getSelectData(c,-1,-1);
	//if(abs(v) < 1000){
	//	sv.Format(_T("%0.0ffT"),v);
	//}else{
	//	sv.Format(_T("%0.2fpT"),v/1000);
	//}
	//all MEG channels' names;
	//CString s;
	//s.Format(_T("%0.0f fT"), 9000);//maximum
	//CSize txtsz;
	//   ::GetTextExtentPoint32(pDC->m_hDC,s,s.GetLength(), &txtsz);
}

int CAcqDraw03Culumn::_drawColumnChannelBaseLine(CDC *pDC, CRect r)
{
	//check parameters;
	if (!m_bDrawBaseLine) return false;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	const int nTotalChnlShow = this->m_pMegData->getTotalChnlMonit(true);
	//draw information;
	CPen *pOldPen = pDC->SelectObject(&this->m_penBsln);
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

int CAcqDraw03Culumn::drawColumnTime_obsolete(CDC *pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	ASSERT(m_pMDTrial); 
	ASSERT(m_pMegData);

	//draw information;
	const int nTotalChnl = this->m_pMDTrial->getTotalChannel(); if (nTotalChnl <= 0) return false;
	const __int64 nSample = this->m_pMDTrial->getTotalSample(); if (nSample <= 0) return false;
	const int nCrntChnl = this->m_pMDTrial->getCurntChnlIndx();  

	__int64 nPtRecord = m_nAcqPrcsPt = m_pMDTrial->m_nAcqPrcsPt; if (nPtRecord <= 0) return false;
	__int64 nPtDraw = m_nAcqDrawPt; 
	if (nPtDraw < 0) nPtDraw = 0;
 	BOOL bEndData = false;
	if (nPtDraw > nPtRecord) {//monit repeat?
		if (m_pMDTrial->m_uAcqRepeat > m_nAcqRepeat4Draw) {
			nPtRecord = nSample;//all of them;
			if (nPtDraw >= nPtRecord) return false;
			bEndData = true;
		} else {
			TRACE("nPtDraw > nPtRecord ? \n");
			return false;
		}
	}
	if (nPtRecord == nPtDraw) {
			TRACE("nPtDraw == nPtRecord ? \n");
		return false;
	}

	if (this->m_nDrwBgnSmpXTime > nPtDraw) this->m_nDrwBgnSmpXTime = nPtDraw;//in case at the end of data, 	__int64 s0 = 0; 
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn

	__int64 y0 = m_nColumnOffSetY;
	__int64 x0 = r.left + m_nColumnOffSetX;
 	__int64 xLmt = x0 + m_nColumnBlockW;
	if (this->m_bShowColumnValue) {
		xLmt -= this->m_szColumnValue.cx;
	}


	BOOL bEndDraw = false;
	__int64 newDrawPt = nPtRecord;
	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmGood);

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;
		double zoom = m_pMegData->getShowZoomChnlMonit(c);
		//TRACE(_T("zoom %f \n"), zoom);

		if (c == nCrntChnl) {
			pDC->SelectObject(&m_penWvFmSlct);
		} else if (this->m_pMegData->isGoodChnl4Alltrials(c)) {
			pDC->SelectObject(&m_penWvFmGood);
		} else {
			pDC->SelectObject(&m_penWvFmBad);
		}


		int xc = x0 + (nPtDraw - m_nDrwBgnSmpXTime)* m_fTimeScaleX;// (x0 >= m_nAcqDrawXold[nDrawColumnN]) ? x0 : m_nAcqDrawXold[nDrawColumnN];

		if (0 == nDrawChnl) {
			CRect rc = r;
			rc.left = xc;// +(nPtDraw - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
			rc.right = x0 + (nPtRecord - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
			pDC->FillSolidRect(rc, m_cBackGround);
		}
		y0 += m_nColumnBlockH;
		pDC->MoveTo(xc, y0 - pData[nPtDraw] * zoom);

		__int64 ds = 0;//draw sample;
		int x = 0, y = 0;
		for (__int64 s = nPtDraw+1; s < nPtRecord; s++) {
 			x = x0 + (s - m_nDrwBgnSmpXTime)*m_fTimeScaleX; ASSERT(x >= 0);// (&& ();
			if (x >= xLmt) {
				bEndDraw = true;
				newDrawPt = s;
				break;
			}

			y = y0 - pData[s] * zoom;
			pDC->LineTo(x, y);
			//if (0 == nDrawChnl) {
			//	TRACE("data zoom:%f  x: %d y: %d data:  %f \n",zoom,  x, y,  pData[s]);
			//}
		}
		if (0 == nDrawChnl) {
			m_nAcqDrawXnew[nDrawColumnN] = x;
		}

		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + m_nColumnOffSetX + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
 			xLmt = x0 + m_nColumnBlockW;
			if (this->m_bShowColumnValue) {
				xLmt -= this->m_szColumnValue.cx;
			}
			y0 = m_nColumnOffSetY;//set y to top;
		}

	}
	pDC->SelectObject(pOldPen);
	//TRACE(_T("Acq show repeat: %I64d,  record: %I64d draw:%I64d drawBgn:%I64d endData:%d endDraw:%d \n"), m_nAcqRepeat4Draw, nPtRecord, nPtDraw, m_nDrwBgnSmpXTime, bEndData, bEndDraw);

	//keep recording;
	m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
	if (bEndData) {
		m_nDrwBgnSmpXTime = 0;
		m_pMDTrial->m_nAcqDrawPt = m_nAcqDrawPt = 0;
	//TRACE(_T("acq data end:%I64d  New Record:%I64d repeat:%I64d \n"), m_pMDTrial->m_nAcqDrawPt, m_pMDTrial->m_nAcqPrcsPt, m_nAcqRepeat4Draw);
	} else {
		this->m_pMDTrial->m_nAcqDrawPt = m_nAcqDrawPt = newDrawPt;
	}
	if (bEndDraw) {
		 m_nDrwBgnSmpXTime = newDrawPt;
	}

	if (nDrawColumnN >= SHOW_COLUMN_MAX)nDrawColumnN = SHOW_COLUMN_MAX - 1;

	for (int nClm = 0; nClm <= nDrawColumnN; nClm++) {
		if (bEndDraw) {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm] = r.left + m_nColumnOffSetX + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nClm;
			//TRACE(_T("acq draw end:%d clmn:%d  x:%d \n"), bEndDraw, nClm, m_nAcqDrawXold[nClm]);
		} else {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm];
			//TRACE(_T("acq draw reset:%d clmn:%d  x:%d \n"),bReachEnd, nClm, m_nAcqDrawXold[nClm]);
		}
	}


	//TRACE(_T("acq record Pt:%I64d   draw Pt:%I64d -> %I64d \n"), nPtRecord,m_nAcqDrawPt, newDrawPt );

	m_nDrwEndSmpXTime = m_nDrwBgnSmpXTime + (xLmt - x0) / m_fTimeScaleX;
	m_nDrwAbl2ViewSiz = (xLmt - x0) / m_fTimeScaleX;



	return true;
	/*

	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	//if (m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	for (__int64 s = s0; s<dwSample; s++) {
	ds = s - this->m_nDrwBgnSmpXTime;
	if (ds < 0) continue;//wait;
	__int64 x = x0 + ds*this->m_fTimeScaleX;
	if (x > xLmt) break;//not go beyond the rect;
	__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
	pDC->LineTo(x, y);
	}


	for (__int64 s = s0; s<dwSample; s++) {
	ds = s - this->m_nDrwBgnSmpXTime;
	if (ds < 0) continue;//wait;
	__int64 x = x0 + ds*this->m_fTimeScaleX;
	if (x > xLmt) break;//not go beyond the rect;
	__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
	pDC->LineTo(x, y);
	}

	*/
}

int CAcqDraw03Culumn::drawColumnTimeBegn2Record(CDC *pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	ASSERT(m_pMDTrial); 
	ASSERT(m_pMegData);

	__int64 y0 = m_nColumnOffSetY;
	__int64 x0 = r.left + m_nColumnOffSetX;
	__int64 xLmt = x0 + m_nColumnBlockW;
	if (this->m_bShowColumnValue) {
		xLmt -= this->m_szColumnValue.cx;
	}

	//draw information;
	const int nTotalChnl = this->m_pMDTrial->getTotalChannel(); if (nTotalChnl <= 0) return false;
	const __int64 nSample = this->m_pMDTrial->getTotalSample(); if (nSample <= 0) return false;
	const int nCrntChnl = this->m_pMDTrial->getCurntChnlIndx();  

	__int64 nPtRecord = m_nAcqPrcsPt = m_pMDTrial->m_nAcqPrcsPt; if (nPtRecord <= 0) return false;
 	BOOL bEndData = false;
 
	if (this->m_nDrwBgnSmpXTime > nPtRecord) {//in case at the end of data, 	__int64 s0 = 0; 
		if (m_pMDTrial->m_uAcqRepeat > m_nAcqRepeat4Draw) {
			m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
			this->m_nDrwBgnSmpXTime = nPtRecord;
			bEndData = true;
			return false;
		} else {
			m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
			this->m_nDrwBgnSmpXTime = nPtRecord;
			TRACE("m_nDrwBgnSmpXTime > nPtRecord ? \n");
			return false;
		}
	} else {
		__int64 nMaxDraw = (xLmt - x0) / m_fTimeScaleX;
		if ((nPtRecord - m_nDrwBgnSmpXTime) >= nMaxDraw) {
			m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
			m_nDrwBgnSmpXTime = nPtRecord;// -nMaxDraw / 2;
			CRect rr = r;
			rr.left = x0;
			rr.right = xLmt;
			pDC->FillSolidRect(rr, m_cBackGround);
 			TRACE("nPtRecord > max draw wind (acq too fast to draw?), error correct...\n");
			return false;
		}
	}
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn

	BOOL bEndDraw = false;
	__int64 newDrawPt = nPtRecord-1;

	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmGood);

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;
		double zoom = m_pMegData->getShowZoomChnlMonit(c);
		//TRACE(_T("%d, zoom %f \n"), c, zoom);

		if (c == nCrntChnl) {
			pDC->SelectObject(&m_penWvFmSlct);
		} else if (this->m_pMegData->isGoodChnl4Alltrials(c)) {
			pDC->SelectObject(&m_penWvFmGood);
		} else {
			pDC->SelectObject(&m_penWvFmBad);
		}

		if (0 == nDrawChnl) {
			CRect rc = r;
			rc.left = x0;
			rc.right = 1+ x0 + (nPtRecord - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
			pDC->FillSolidRect(rc, m_cBackGround);
		}
		y0 += m_nColumnBlockH;
		pDC->MoveTo(x0, y0 - pData[m_nDrwBgnSmpXTime] * zoom);

		__int64 ds = 0;//draw sample;
		int x = 0, y = 0;
		for (__int64 s = m_nDrwBgnSmpXTime+1, t = 0; s < nPtRecord; s++, t++) {
 			x = x0 + t*m_fTimeScaleX; ASSERT(x >= 0);// (&& ();
			if (x >= xLmt) {
				newDrawPt = s;
				x--;
				bEndDraw = true;
				break;
			}

			y = y0 - pData[s] * zoom;
			pDC->LineTo(x, y);
			//if (0 == nDrawChnl) {
			//	TRACE("data zoom:%f  x: %d y: %d data:  %f \n",zoom,  x, y,  pData[s]);
			//}
		}
		if (0 == nDrawChnl) {
			m_nAcqDrawXnew[nDrawColumnN] = x;
		}

		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + m_nColumnOffSetX + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
 			xLmt = x0 + m_nColumnBlockW;
			if (this->m_bShowColumnValue) {
				xLmt -= this->m_szColumnValue.cx;
			}
			y0 = m_nColumnOffSetY;//set y to top;
		}

	}
	pDC->SelectObject(pOldPen);
	//TRACE(_T("Acq show repeat: %I64d,  record: %I64d draw:%I64d drawBgn:%I64d endData:%d endDraw:%d \n"), m_nAcqRepeat4Draw, nPtRecord, nPtDraw, m_nDrwBgnSmpXTime, bEndData, bEndDraw);

	//keep recording;
	m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
	if (bEndData) {
		m_nDrwBgnSmpXTime = 0;
		m_pMDTrial->m_nAcqDrawPt = m_nAcqDrawPt = 0;
	//TRACE(_T("acq data end:%I64d  New Record:%I64d repeat:%I64d \n"), m_pMDTrial->m_nAcqDrawPt, m_pMDTrial->m_nAcqPrcsPt, m_nAcqRepeat4Draw);
	} else {
		this->m_pMDTrial->m_nAcqDrawPt = m_nAcqDrawPt = newDrawPt;
	}

	if (bEndDraw) {
		 m_nDrwBgnSmpXTime = newDrawPt;
	}
 
	if (nDrawColumnN >= SHOW_COLUMN_MAX)nDrawColumnN = SHOW_COLUMN_MAX - 1;

	for (int nClm = 0; nClm <= nDrawColumnN; nClm++) {
		if (bEndDraw) {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm] = r.left + m_nColumnOffSetX + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nClm;
			//TRACE(_T("acq draw end:%d clmn:%d  x:%d \n"), bEndDraw, nClm, m_nAcqDrawXold[nClm]);
		} else {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm];
			//TRACE(_T("acq draw reset:%d clmn:%d  x:%d \n"),bReachEnd, nClm, m_nAcqDrawXold[nClm]);
		}
	}

	//TRACE(_T("acq record Pt:%I64d   draw Pt:%I64d -> %I64d \n"), nPtRecord,m_nAcqDrawPt, newDrawPt );

	m_nDrwEndSmpXTime = m_nDrwBgnSmpXTime + (xLmt - x0) / m_fTimeScaleX;
	m_nDrwAbl2ViewSiz = (xLmt - x0) / m_fTimeScaleX;

	return true;
	/*

	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	//if (m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	for (__int64 s = s0; s<dwSample; s++) {
	ds = s - this->m_nDrwBgnSmpXTime;
	if (ds < 0) continue;//wait;
	__int64 x = x0 + ds*this->m_fTimeScaleX;
	if (x > xLmt) break;//not go beyond the rect;
	__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
	pDC->LineTo(x, y);
	}


	for (__int64 s = s0; s<dwSample; s++) {
	ds = s - this->m_nDrwBgnSmpXTime;
	if (ds < 0) continue;//wait;
	__int64 x = x0 + ds*this->m_fTimeScaleX;
	if (x > xLmt) break;//not go beyond the rect;
	__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
	pDC->LineTo(x, y);
	}

	*/
}

int CAcqDraw03Culumn::drawColumnTimeDraw2Record(CDC *pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	ASSERT(m_pMDTrial); 
	ASSERT(m_pMegData);

	//draw information;
	__int64 y0 = m_nColumnOffSetY;
	__int64 x0 = r.left + m_nColumnOffSetX;
	__int64 xLmt = x0 + m_nColumnBlockW;
	if (this->m_bShowColumnValue) {
		xLmt -= this->m_szColumnValue.cx;
	}

	const int nTotalChnl = this->m_pMDTrial->getTotalChannel(); if (nTotalChnl <= 0) return false;
	const __int64 nSample = this->m_pMDTrial->getTotalSample(); if (nSample <= 0) return false;
	const int nCrntChnl = this->m_pMDTrial->getCurntChnlIndx();  

	__int64 nPtRecord = m_nAcqPrcsPt = m_pMDTrial->m_nAcqPrcsPt; if (nPtRecord <= 0) return false;
	__int64 nPtDraw = m_nAcqDrawPt; 
	if (nPtDraw < 0) nPtDraw = 0;
	BOOL bEndData = false;
	if (nPtDraw > nPtRecord) {//monit repeat?
		if (m_pMDTrial->m_uAcqRepeat > m_nAcqRepeat4Draw) {
			nPtRecord = nSample;//all of them;
			if (nPtDraw >= nPtRecord) {
				//correct
				m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
				m_nAcqDrawPt = nPtRecord;
				TRACE("nPtDraw  > nPtRecord ? error correct... \n");
				return false;
			}
			bEndData = true;
		} else {
			m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
			m_nAcqDrawPt = nPtRecord;
			TRACE("nPtDraw > nPtRecord ? error correct...\n");
			return false;
		}
	} else {
		__int64 nMaxDraw = (xLmt - x0) / m_fTimeScaleX;
		if ((nPtRecord - nPtDraw) >= nMaxDraw) {
			m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
			m_nAcqDrawPt = nPtRecord;
			TRACE("nPtRecord > max draw wind (acq too fast to draw?), error correct...\n");
			return false;
		}
	}

	if (nPtRecord == nPtDraw) {
		m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
		m_nAcqDrawPt = nPtRecord;
		TRACE("nPtDraw == nPtRecord ? \n");
		return false;
	}

	if (this->m_nDrwBgnSmpXTime > nPtDraw) this->m_nDrwBgnSmpXTime = nPtDraw;//in case at the end of data, 	__int64 s0 = 0; 
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn



	BOOL bEndDraw = false;
	__int64 newDrawPt = nPtRecord-1;
	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmGood);

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;
		double zoom = m_pMegData->getShowZoomChnlMonit(c);
			//TRACE(_T("%d, zoom %f \n"), c, zoom);

		if (c == nCrntChnl) {
			pDC->SelectObject(&m_penWvFmSlct);
		} else if (this->m_pMegData->isGoodChnl4Alltrials(c)) {
			pDC->SelectObject(&m_penWvFmGood);
		} else {
			pDC->SelectObject(&m_penWvFmBad);
		}


		int xc = m_nAcqDrawXold[nDrawColumnN];// x0 + (nPtDraw - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
		if (xc < x0) xc = x0;//xc = (xc >  m_nAcqDrawXold[nDrawColumnN]) ? xc : m_nAcqDrawXold[nDrawColumnN];

		if (0 == nDrawChnl) {
			CRect rc = r;
			rc.left = xc;// +(nPtDraw - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
			rc.right = xc + (nPtRecord -nPtDraw )*m_fTimeScaleX; ///1 + x0 + (nPtRecord - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
			pDC->FillSolidRect(rc, m_cBackGround);
		}
		y0 += m_nColumnBlockH;
		pDC->MoveTo(xc, y0 - pData[nPtDraw] * zoom);
		if (0 == nDrawChnl) {
			TRACE("last channel:%d drawChnl:%d pt:%I64d  x: %d  y: %d \n", c, nDrawChnl, nPtDraw, xc,int( y0 - pData[nPtDraw] * zoom));
		}
		__int64 ds = 0;//draw sample;
		int x = 0, y = 0;
		for (__int64 s = nPtDraw, t=0; s < nPtRecord; s++, t++) {
 			x = xc + t*m_fTimeScaleX; ASSERT(x >= 0);// (&& ();
			if (x >= xLmt) {
				bEndDraw = true;
				newDrawPt = s-1;
				x--;
				break;
			}

			y = y0 - pData[s] * zoom;
			pDC->LineTo(x, y);
			//if (0 == nDrawChnl) {
			//	TRACE("data zoom:%f  x: %d y: %d data:  %f \n",zoom,  x, y,  pData[s]);
			//}
		}
		if (0 == nDrawChnl) {
			m_nAcqDrawXnew[nDrawColumnN] = x;
			//TRACE("keep channel:%d drawChnl:%d pt:%I64d x: %d  y: %d \n \n", c, nDrawChnl, newDrawPt,  x, y);
		}

		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + m_nColumnOffSetX + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
 			xLmt = x0 + m_nColumnBlockW;
			if (this->m_bShowColumnValue) {
				xLmt -= this->m_szColumnValue.cx;
			}
			y0 = m_nColumnOffSetY;//set y to top;
		}

	}
	pDC->SelectObject(pOldPen);
	//TRACE(_T("Acq show repeat: %I64d,  record: %I64d draw:%I64d drawBgn:%I64d endData:%d endDraw:%d \n"), m_nAcqRepeat4Draw, nPtRecord, nPtDraw, m_nDrwBgnSmpXTime, bEndData, bEndDraw);

	//keep recording;
	m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
	if (bEndData) {
		m_nDrwBgnSmpXTime = 0;
		m_pMDTrial->m_nAcqDrawPt = m_nAcqDrawPt = 0;
	//TRACE(_T("acq data end:%I64d  New Record:%I64d repeat:%I64d \n"), m_pMDTrial->m_nAcqDrawPt, m_pMDTrial->m_nAcqPrcsPt, m_nAcqRepeat4Draw);
	} else {
		m_pMDTrial->m_nAcqDrawPt = m_nAcqDrawPt = newDrawPt;
	}
	if (bEndDraw) {
		 m_nDrwBgnSmpXTime = newDrawPt;
	}

	if (nDrawColumnN >= SHOW_COLUMN_MAX)nDrawColumnN = SHOW_COLUMN_MAX - 1;

	for (int nClm = 0; nClm <= nDrawColumnN; nClm++) {
		if (bEndDraw) {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm] = r.left + m_nColumnOffSetX + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nClm;
			//TRACE(_T("acq draw end:%d clmn:%d  x:%d \n"), bEndDraw, nClm, m_nAcqDrawXold[nClm]);
		} else {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm];
			//TRACE(_T("acq draw reset:%d clmn:%d  x:%d \n"),bReachEnd, nClm, m_nAcqDrawXold[nClm]);
		}
	}


	//TRACE(_T("acq record Pt:%I64d   draw Pt:%I64d -> %I64d \n"), nPtRecord,m_nAcqDrawPt, newDrawPt );

	m_nDrwEndSmpXTime = m_nDrwBgnSmpXTime + (xLmt - x0) / m_fTimeScaleX;
	m_nDrwAbl2ViewSiz = (xLmt - x0) / m_fTimeScaleX;

	return true;
	/*

	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	//if (m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	for (__int64 s = s0; s<dwSample; s++) {
	ds = s - this->m_nDrwBgnSmpXTime;
	if (ds < 0) continue;//wait;
	__int64 x = x0 + ds*this->m_fTimeScaleX;
	if (x > xLmt) break;//not go beyond the rect;
	__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
	pDC->LineTo(x, y);
	}


	for (__int64 s = s0; s<dwSample; s++) {
	ds = s - this->m_nDrwBgnSmpXTime;
	if (ds < 0) continue;//wait;
	__int64 x = x0 + ds*this->m_fTimeScaleX;
	if (x > xLmt) break;//not go beyond the rect;
	__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
	pDC->LineTo(x, y);
	}

	*/
}

int CAcqDraw03Culumn::drawColumnTimeDraw2RecordXY(CDC *pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return false;
	ASSERT(m_pMDTrial); 
	ASSERT(m_pMegData);

	//draw information;
	__int64 y0 = m_nColumnOffSetY;
	__int64 x0 = r.left + m_nColumnOffSetX;
	__int64 xLmt = x0 + m_nColumnBlockW;
	if (this->m_bShowColumnValue) {
		xLmt -= this->m_szColumnValue.cx;
	}

	const int nTotalChnl = this->m_pMDTrial->getTotalChannel(); if (nTotalChnl <= 0) return false;
	const __int64 nSample = this->m_pMDTrial->getTotalSample(); if (nSample <= 0) return false;
	const int nCrntChnl = this->m_pMDTrial->getCurntChnlIndx();  

	__int64 nPtRecord = m_nAcqPrcsPt = m_pMDTrial->m_nAcqPrcsPt; if (nPtRecord <= 0) return false;
	__int64 nPtDraw = m_nAcqDrawPt; 
	if (nPtDraw < 0) nPtDraw = 0;
	BOOL bEndData = false;
	if (nPtDraw > nPtRecord) {//monit repeat?
		if (m_pMDTrial->m_uAcqRepeat > m_nAcqRepeat4Draw) {
			nPtRecord = nSample;//all of them;
			if (nPtDraw >= nPtRecord) {
				//correct
				m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
				m_nAcqDrawPt = nPtRecord;
				TRACE("nPtDraw  > nPtRecord ? error correct... \n");
				return false;
			}
			bEndData = true;
		} else {
			m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
			m_nAcqDrawPt = nPtRecord;
			TRACE("nPtDraw > nPtRecord ? error correct...\n");
			return false;
		}
	} else {
		__int64 nMaxDraw = (xLmt - x0) / m_fTimeScaleX;
		if ((nPtRecord - nPtDraw) >= nMaxDraw) {
			m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
			m_nAcqDrawPt = nPtRecord;
			TRACE("nPtRecord > max draw wind (acq too fast to draw?), error correct...\n");
			return false;
		}
	}

	if (nPtRecord == nPtDraw) {
		m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
		m_nAcqDrawPt = nPtRecord;
		TRACE("nPtDraw == nPtRecord ? \n");
		return false;
	}

	if (this->m_nDrwBgnSmpXTime > nPtDraw) this->m_nDrwBgnSmpXTime = nPtDraw;//in case at the end of data, 	__int64 s0 = 0; 
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn

	if (nTotalChnl != m_nChnlOld) {
		delete m_pXyOld;
		m_pXyOld = NULL;
		m_nChnlOld = 0;
	}
	if (!m_pXyOld) {
		m_pXyOld = new PtDrawx[nTotalChnl];
 		m_nChnlOld = nTotalChnl;
	}

	BOOL bEndDraw = false;
	__int64 newDrawPt = nPtRecord-1;
	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmGood);

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;
		double zoom = m_pMegData->getShowZoomChnlMonit(c);
			//TRACE(_T("%d, zoom %f \n"), c, zoom);

		if (c == nCrntChnl) {
			pDC->SelectObject(&m_penWvFmSlct);
		} else if (this->m_pMegData->isGoodChnl4Alltrials(c)) {
			pDC->SelectObject(&m_penWvFmGood);
		} else {
			pDC->SelectObject(&m_penWvFmBad);
		}


		int xc = m_nAcqDrawXold[nDrawColumnN];// x0 + (nPtDraw - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
		if (xc < x0) xc = x0;//xc = (xc >  m_nAcqDrawXold[nDrawColumnN]) ? xc : m_nAcqDrawXold[nDrawColumnN];

		if (0 == nDrawChnl) {
			CRect rc = r;
			rc.left = xc;// +(nPtDraw - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
			rc.right = xc + (nPtRecord -nPtDraw )*m_fTimeScaleX; ///1 + x0 + (nPtRecord - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
			pDC->FillSolidRect(rc, m_cBackGround);
		}
		y0 += m_nColumnBlockH;
		if (m_pXyOld[c].bDraw) {
			pDC->MoveTo(m_pXyOld[c].x, m_pXyOld[c].y);
		} else {
			pDC->MoveTo(xc, y0 - pData[nPtDraw] * zoom);
		}
 		//if (0 == nDrawChnl) {
		//	TRACE("last channel:%d drawChnl:%d pt:%I64d  x: %d  y: %d \n", c, nDrawChnl, nPtDraw, xc,int( y0 - pData[nPtDraw] * zoom));
		//}
		//__int64 ds = 0;//draw sample;
		int x = 0, y = 0;
		for (__int64 s = nPtDraw, t=0; s < nPtRecord; s++, t++) {
 			x = xc + t*m_fTimeScaleX; ASSERT(x >= 0);// (&& ();
			if (x >= xLmt) {
				bEndDraw = true;
				newDrawPt = s-1;
				x--;
				break;
			}

			y = y0 - pData[s] * zoom;
			pDC->LineTo(x, y);
			//if (0 == nDrawChnl) {
			//	TRACE("data zoom:%f  x: %d y: %d data:  %f \n",zoom,  x, y,  pData[s]);
			//}
		}
		if (0 == nDrawChnl) {
			m_nAcqDrawXnew[nDrawColumnN] = x;
			//TRACE("keep channel:%d drawChnl:%d pt:%I64d x: %d  y: %d \n \n", c, nDrawChnl, newDrawPt,  x, y);
		}
		m_pXyOld[c].x = x;
		m_pXyOld[c].y = y;
		m_pXyOld[c].nPt = newDrawPt;
		m_pXyOld[c].bDraw = true;

		nDrawChnl++;
		if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
			nDrawColumnN++;
			nDrawChnl = 0;
			x0 = r.left + m_nColumnOffSetX + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
 			xLmt = x0 + m_nColumnBlockW;
			if (this->m_bShowColumnValue) {
				xLmt -= this->m_szColumnValue.cx;
			}
			y0 = m_nColumnOffSetY;//set y to top;
		}

	}
	pDC->SelectObject(pOldPen);
	//TRACE(_T("Acq show repeat: %I64d,  record: %I64d draw:%I64d drawBgn:%I64d endData:%d endDraw:%d \n"), m_nAcqRepeat4Draw, nPtRecord, nPtDraw, m_nDrwBgnSmpXTime, bEndData, bEndDraw);

	//keep recording;
	m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
	if (bEndData) {
		m_nDrwBgnSmpXTime = 0;
		m_pMDTrial->m_nAcqDrawPt = m_nAcqDrawPt = 0;
	//TRACE(_T("acq data end:%I64d  New Record:%I64d repeat:%I64d \n"), m_pMDTrial->m_nAcqDrawPt, m_pMDTrial->m_nAcqPrcsPt, m_nAcqRepeat4Draw);
	} else {
		m_pMDTrial->m_nAcqDrawPt = m_nAcqDrawPt = newDrawPt;
	}
	if (bEndDraw) {
		 m_nDrwBgnSmpXTime = newDrawPt;
		 for (int c = 0; c < nTotalChnl; c++) {
			 m_pXyOld[c].bDraw = false;
		 }
 	}

	if (nDrawColumnN >= SHOW_COLUMN_MAX)nDrawColumnN = SHOW_COLUMN_MAX - 1;

	for (int nClm = 0; nClm <= nDrawColumnN; nClm++) {
		if (bEndDraw) {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm] = r.left + m_nColumnOffSetX + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nClm;
			//TRACE(_T("acq draw end:%d clmn:%d  x:%d \n"), bEndDraw, nClm, m_nAcqDrawXold[nClm]);
		} else {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm];
			//TRACE(_T("acq draw reset:%d clmn:%d  x:%d \n"),bReachEnd, nClm, m_nAcqDrawXold[nClm]);
		}
	}


	//TRACE(_T("acq record Pt:%I64d   draw Pt:%I64d -> %I64d \n"), nPtRecord,m_nAcqDrawPt, newDrawPt );

	m_nDrwEndSmpXTime = m_nDrwBgnSmpXTime + (xLmt - x0) / m_fTimeScaleX;
	m_nDrwAbl2ViewSiz = (xLmt - x0) / m_fTimeScaleX;

	return true;
	/*

	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	//if (m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	for (__int64 s = s0; s<dwSample; s++) {
	ds = s - this->m_nDrwBgnSmpXTime;
	if (ds < 0) continue;//wait;
	__int64 x = x0 + ds*this->m_fTimeScaleX;
	if (x > xLmt) break;//not go beyond the rect;
	__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
	pDC->LineTo(x, y);
	}


	for (__int64 s = s0; s<dwSample; s++) {
	ds = s - this->m_nDrwBgnSmpXTime;
	if (ds < 0) continue;//wait;
	__int64 x = x0 + ds*this->m_fTimeScaleX;
	if (x > xLmt) break;//not go beyond the rect;
	__int64 y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
	pDC->LineTo(x, y);
	}

	*/
}

int CAcqDraw03Culumn::drawColumnTimeXDraw2RecordXY(CDC* pDC, CRect r)
{
	//This function is designed for deal with huge data which may cause problems;
	//ASSERT(this->m_fTimeScaleX < 0.1);//at least ten sample for one points;
	//check parameters;
	if (NULL == pDC) return false;
	ASSERT(m_pMDTrial);
	ASSERT(m_pMegData);

	//draw information;
	__int64 y0 = m_nColumnOffSetY;
	__int64 x0 = r.left + m_nColumnOffSetX;
	__int64 xLmt = x0 + m_nColumnBlockW;
	if (this->m_bShowColumnValue) {
		xLmt -= this->m_szColumnValue.cx;
	}

	const int nTotalChnl = this->m_pMDTrial->getTotalChannel(); if (nTotalChnl <= 0) return false;
	const __int64 nSample = this->m_pMDTrial->getTotalSample(); if (nSample <= 0) return false;
	const int nCrntChnl = this->m_pMDTrial->getCurntChnlIndx();

	__int64 nPtRecord = m_nAcqPrcsPt = m_pMDTrial->m_nAcqPrcsPt; if (nPtRecord <= 0) return false;
	__int64 nPtDraw = m_nAcqDrawPt;
	if (nPtDraw < 0) nPtDraw = 0;
	BOOL bEndData = false;
	if (nPtDraw > nPtRecord) {//monit repeat?
		if (m_pMDTrial->m_uAcqRepeat > m_nAcqRepeat4Draw) {
			nPtRecord = nSample;//all of them;
			if (nPtDraw >= nPtRecord) {
				//correct
				m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
				m_nAcqDrawPt = nPtRecord;
				TRACE("nPtDraw  > nPtRecord ? error correct... \n");
				return false;
			}
			bEndData = true;
		} else {
			m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
			m_nAcqDrawPt = nPtRecord;
			TRACE("nPtDraw > nPtRecord ? error correct...\n");
			return false;
		}
	} else {
		__int64 nMaxDraw = (xLmt - x0) / m_fTimeScaleX;
		if ((nPtRecord - nPtDraw) >= nMaxDraw) {
			m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
			m_nAcqDrawPt = nPtRecord;
			TRACE("nPtRecord > max draw wind (acq too fast to draw?), error correct...\n");
			return false;
		}
	}

	if (nPtRecord == nPtDraw) {
		m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
		m_nAcqDrawPt = nPtRecord;
		TRACE("nPtDraw == nPtRecord ? \n");
		return false;
	}

	if (this->m_nDrwBgnSmpXTime > nPtDraw) this->m_nDrwBgnSmpXTime = nPtDraw;//in case at the end of data, 	__int64 s0 = 0; 
	int nDrawChnl = 0; //how many channel have been drawn in each column;
	int nDrawColumnN = 0;//how many column have been drawn

	if (nTotalChnl != m_nChnlOld) {
		delete m_pXyOld;
		m_pXyOld = NULL;
		m_nChnlOld = 0;
	}
	if (!m_pXyOld) {
		m_pXyOld = new PtDrawx[nTotalChnl];
		m_nChnlOld = nTotalChnl;
	}

	BOOL bEndDraw = false;
	__int64 newDrawPt = nPtRecord - 1;
	__int64 dwStep = 1.0 / this->m_fTimeScaleX;//ASSERT(dwStep >= 10);

	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmGood);

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);//getChannMEGData(c);
		if (!pData) continue;
		double zoom = m_pMegData->getShowZoomChnlMonit(c);
		//TRACE(_T("%d, zoom %f \n"), c, zoom);

		if (c == nCrntChnl) {
			pDC->SelectObject(&m_penWvFmSlct);
		} else if (this->m_pMegData->isGoodChnl4Alltrials(c)) {
			pDC->SelectObject(&m_penWvFmGood);
		} else {
			pDC->SelectObject(&m_penWvFmBad);
		}

		int xc = m_nAcqDrawXold[nDrawColumnN];// x0 + (nPtDraw - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
		if (xc < x0) xc = x0;//xc = (xc >  m_nAcqDrawXold[nDrawColumnN]) ? xc : m_nAcqDrawXold[nDrawColumnN];

		if (0 == nDrawChnl) {
			CRect rc = r;
			rc.left = xc;// +(nPtDraw - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
			rc.right = xc + (nPtRecord - nPtDraw)*m_fTimeScaleX; ///1 + x0 + (nPtRecord - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
			pDC->FillSolidRect(rc, m_cBackGround);
		}
		y0 += m_nColumnBlockH;
		if (m_pXyOld[c].bDraw) {
			pDC->MoveTo(m_pXyOld[c].x, m_pXyOld[c].y);
		} else {
			pDC->MoveTo(xc, y0 - pData[nPtDraw] * zoom);
		}
		//pDC->MoveTo(x0, y0);

		//y0 += m_nColumnBlockH;
		//ds = 0;//draw sample;
		//__int64 s0 = 0; if (this->m_nDrwBgnSmpXTime > 0) s0 = this->m_nDrwBgnSmpXTime;//in case at the end of data, 
		//__int64 dSmapleX = dwSample - dwStep;
		int x = 0, y = 0;
		double dMin = 0, dMax = 0;
		__int64 dwMS = 0;
		for (__int64 s = nPtDraw, t=0; s < nPtRecord; s++, t++) {
			dwMS = s + dwStep;
			dMin = dMax = pData[s];
			;
			for (s++,t++; s < dwMS; s++, t++) {
				if (pData[s] < dMin) dMin = pData[s];
				else if (pData[s] > dMax) dMax = pData[s];
			}
 			x = xc + t*m_fTimeScaleX; ASSERT(x >= 0);// (&& ();
			if (x > xLmt) {
				bEndDraw = true;
				newDrawPt = s - 1;
				x--;
				break;
			}
			y = y0 - dMin*m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
			pDC->LineTo(x, y);
			y = y0 - dMax*m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
			pDC->LineTo(x, y);
		}
		if (0 == nDrawChnl) {
			m_nAcqDrawXnew[nDrawColumnN] = x;
			//TRACE("keep channel:%d drawChnl:%d pt:%I64d x: %d  y: %d \n \n", c, nDrawChnl, newDrawPt,  x, y);
		}
		m_pXyOld[c].x = x;
		m_pXyOld[c].y = y;
		m_pXyOld[c].nPt = newDrawPt;
		m_pXyOld[c].bDraw = true;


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

	//keep recording;
	m_nAcqRepeat4Draw = m_pMDTrial->m_uAcqRepeat;
	if (bEndData) {
		m_nDrwBgnSmpXTime = 0;
		m_pMDTrial->m_nAcqDrawPt = m_nAcqDrawPt = 0;
		//TRACE(_T("acq data end:%I64d  New Record:%I64d repeat:%I64d \n"), m_pMDTrial->m_nAcqDrawPt, m_pMDTrial->m_nAcqPrcsPt, m_nAcqRepeat4Draw);
	} else {
		m_pMDTrial->m_nAcqDrawPt = m_nAcqDrawPt = newDrawPt;
	}
	if (bEndDraw) {
		m_nDrwBgnSmpXTime = newDrawPt;
		for (int c = 0; c < nTotalChnl; c++) {
			m_pXyOld[c].bDraw = false;
		}
	}

	if (nDrawColumnN >= SHOW_COLUMN_MAX)nDrawColumnN = SHOW_COLUMN_MAX - 1;

	for (int nClm = 0; nClm <= nDrawColumnN; nClm++) {
		if (bEndDraw) {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm] = r.left + m_nColumnOffSetX + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nClm;
			//TRACE(_T("acq draw end:%d clmn:%d  x:%d \n"), bEndDraw, nClm, m_nAcqDrawXold[nClm]);
		} else {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm];
			//TRACE(_T("acq draw reset:%d clmn:%d  x:%d \n"),bReachEnd, nClm, m_nAcqDrawXold[nClm]);
		}
	}


	//TRACE(_T("acq record Pt:%I64d   draw Pt:%I64d -> %I64d \n"), nPtRecord,m_nAcqDrawPt, newDrawPt );

	m_nDrwEndSmpXTime = m_nDrwBgnSmpXTime + (xLmt - x0) / m_fTimeScaleX;
	m_nDrwAbl2ViewSiz = (xLmt - x0) / m_fTimeScaleX;

	return true;
}
