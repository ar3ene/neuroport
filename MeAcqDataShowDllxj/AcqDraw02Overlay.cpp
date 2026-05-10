#include "stdafx.h"
#include "AcqDraw02Overlay.h"


CAcqDraw02Overlay::CAcqDraw02Overlay()
{
}


CAcqDraw02Overlay::~CAcqDraw02Overlay()
{
}

// faster and huge data
int CAcqDraw02Overlay::drawOverlay_All_fast(CDC* pDC, CRect r, int nYline)
{
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//For avoiding slow drawing, use a buffer;
	//int bn = 1.0 / this->m_fTimeScaleX;
	//if (bn <= 0) bn = 2;

	int y0 = nYline;// this->m_nBaseLineY;
	int x0 = r.left + 1;
	__int64 xLmt = r.right - 1;
	if (m_bShowOverlayName) {
		x0 += m_szOverlayName.cx;
	}
	if (this->m_bShowOverlayValue) {
		xLmt -= m_szOverlayValue.cx;
	}


	//only draw one trial, the current one//;
	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntChnl = m_pMDTrial->getCurntChnlIndx();
	const __int64 nSample = m_pMDTrial->getTotalSample();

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

	//all MEG channels;
	BOOL bEndDraw = false;
	__int64 dwStep = 1.0 / m_fTimeScaleX, dwMS=0;
	__int64 newDrawPt = nPtRecord - 1;
	double *pData = NULL, dZoom = 0, dMin=0, dMax=0;

	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmGood);
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		pData = m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;
		dZoom = m_pMegData->getShowZoomChnlMonit(c);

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
			if (m_pXyOld[c].bDraw) {
				rc.left = m_pXyOld[c].x;
			} else {
				rc.left = xc;
			}
			rc.right = 1 + rc.left + (nPtRecord - nPtDraw)*m_fTimeScaleX;
			pDC->FillSolidRect(rc, m_cBackGround);
		}
		//y0 += m_nColumnBlockH;
		if (m_pXyOld[c].bDraw) {
			xc = m_pXyOld[c].x;
			pDC->MoveTo(m_pXyOld[c].x, m_pXyOld[c].y);
		} else {
			pDC->MoveTo(xc, y0 - pData[nPtDraw] * dZoom);
		}

		int x = 0, y = 0;
		for (__int64 s = nPtDraw, t = 0; s < nPtRecord; s++, t++) {
			__int64 dwMS = s + dwStep;
			dMin = dMax = pData[s];
			for (s++, t++; s < dwMS; s++, t++) {
				if (pData[s] < dMin)      dMin = pData[s];
				else if (pData[s] > dMax) dMax = pData[s];
			}
 
			x = xc + t*this->m_fTimeScaleX;
			if (x >= xLmt) {
				bEndDraw = true;
				newDrawPt = s - 1;
				x--;
				break;
			}
			y = y0 - dMin*dZoom;
			pDC->LineTo(x, y);
			y = y0 - dMax*dZoom;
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

	if (bEndDraw) {
		m_nAcqDrawXold[0] = m_nAcqDrawXnew[0] = r.left + m_nColumnOffSetX;
		//TRACE(_T("acq draw end:%d clmn:%d  x:%d \n"), bEndDraw, nClm, m_nAcqDrawXold[nClm]);
	} else {
		m_nAcqDrawXold[0] = m_nAcqDrawXnew[0];
		//TRACE(_T("acq draw reset:%d clmn:%d  x:%d \n"),bReachEnd, nClm, m_nAcqDrawXold[nClm]);
	}

	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	this->m_nDrwEndSmpXTime = (r.right - x0) / m_fTimeScaleX + m_nDrwBgnSmpXTime;
	if (m_nDrwEndSmpXTime > nSample) m_nDrwEndSmpXTime = nSample;

	return true;

}

int CAcqDraw02Overlay::drawOverlay_All_normal(CDC* pDC, CRect r, int nYline)
{

	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//For avoiding slow drawing, use a buffer;
	int bn = 1.0 / this->m_fTimeScaleX;
	if (bn <= 0) bn = 2;
 
	int y0 = nYline; // this->m_nBaseLineY;
	int x0 = r.left + 1;
	__int64 xLmt = r.right -1;
	if (m_bShowOverlayName) {
		x0 += m_szOverlayName.cx;
	}
	if (this->m_bShowOverlayValue) {
		xLmt -=  m_szOverlayValue.cx ;
	} 

	//only draw one trial, the current one//;
	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntChnl = m_pMDTrial->getCurntChnlIndx();
	const __int64 nSample = m_pMDTrial->getTotalSample();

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

	//all MEG channels;
	BOOL bEndDraw = false;
	__int64 newDrawPt = nPtRecord - 1;
	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmGood);
	double *pData = NULL, dZoom = 0;

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		pData = m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;
		dZoom = m_pMegData->getShowZoomChnlMonit(c);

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
			if (m_pXyOld[c].bDraw) {
				rc.left = m_pXyOld[c].x;
			} else {
				rc.left = xc;
			}
			rc.right = 1 + rc.left + (nPtRecord - nPtDraw)*m_fTimeScaleX;  
			pDC->FillSolidRect(rc, m_cBackGround);
			//TRACE("newPt:%I64d Fillsoled x: %d  y: %d \n", nPtRecord, rc.left, rc.right);

		}
		//y0 += m_nColumnBlockH;
		if (m_pXyOld[c].bDraw) {
			pDC->MoveTo(m_pXyOld[c].x, m_pXyOld[c].y);
		} else {
			pDC->MoveTo(xc, y0 - pData[nPtDraw] * dZoom);
		}

		int x = 0, y = 0;
		for (__int64 s = nPtDraw, t = 0; s < nPtRecord; s++, t++) {
			x = xc + t*m_fTimeScaleX; ASSERT(x >= 0);// (&& ();
			if (x >= xLmt) {
				bEndDraw = true;
				newDrawPt = s - 1;
				x--;
				break;
			}

			y = y0 - pData[s] *dZoom; 

			pDC->LineTo(x, y);
		}

		if (0 == nDrawChnl) {
			m_nAcqDrawXnew[nDrawColumnN] = x;
			//TRACE("DataChannel:%d drawChnl:%d RecordPt:%I64d x: %d  y: %d \n \n", c, nDrawChnl, nPtRecord, x, y);
			//TRACE("keep channel:%d drawChnl:%d pt:%I64d x: %d  y: %d \n \n", c, nDrawChnl, newDrawPt,  x, y);
		}
		m_pXyOld[c].x = x;
		m_pXyOld[c].y = y;
		m_pXyOld[c].nPt = newDrawPt;
		m_pXyOld[c].bDraw = true;

		nDrawChnl++;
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

	if (bEndDraw) {
		m_nAcqDrawXold[0] = m_nAcqDrawXnew[0] = r.left + m_nColumnOffSetX;
		//TRACE(_T("acq draw end:%d clmn:%d  x:%d \n"), bEndDraw, nClm, m_nAcqDrawXold[nClm]);
	} else {
		m_nAcqDrawXold[0] = m_nAcqDrawXnew[0];
		//TRACE(_T("acq draw reset:%d clmn:%d  x:%d \n"),bReachEnd, nClm, m_nAcqDrawXold[nClm]);
	}
 
	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	this->m_nDrwEndSmpXTime = (r.right - x0) / m_fTimeScaleX + m_nDrwBgnSmpXTime;
	if (m_nDrwEndSmpXTime > nSample) m_nDrwEndSmpXTime = nSample;
 
	return true;
	//CString s = this->m_pMegData->m_sSesionName;//this->m_nViewWaveLengthhowGroup.m_name;
	//pDC->TextOut(r.left-this->m_nColumnOffSetX, this->m_nBaseLineY-16,s);

	//draw outline;
	//CPen *pOldPen = pDC->SelectObject(&this->m_penXYbar);

	//pDC->MoveTo(r.left, r.top);
	//pDC->LineTo(r.left, r.bottom);
	//pDC->MoveTo(r.left, this->m_nBaseLineY);
	//pDC->LineTo(r.right, this->m_nBaseLineY);
	//pDC->MoveTo(r.left, this->m_nBaseLineY);

	//pDC->SetBkColor(oldBg);
	//pDC->SetTextColor(oldColor);
	//pDC->SelectObject(pFontOld);

	////draw information;
	////COLORREF oldColor = pDC->SetTextColor(m_cText);
	////COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	//CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//


}

int CAcqDraw02Overlay::drawOverlay_All(CDC* pDC, CRect r, int nYlin)
{
	if (!this->updateMEGData()) return false;


	if (this->m_fTimeScaleX < 0.5) {
		this->drawOverlay_All_fast(pDC, r, nYlin);
	} else {
		this->drawOverlay_All_normal(pDC, r, nYlin);
	}



	return true;
}

int CAcqDraw02Overlay::drawOverlay_LeftRight(CDC* pDC, CRect r, int nYleft, int nYright)
{
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//For avoiding slow drawing, use a buffer;
	int bn = 1.0 / this->m_fTimeScaleX;
	if (bn <= 0) bn = 2;
 
	int y0 = nYleft;
	int x0 = r.left + 1;
	__int64 xLmt = r.right - 1;
	if (m_bShowOverlayName) {
		x0 += m_szOverlayName.cx;
	}
	if (this->m_bShowOverlayValue) {
		xLmt -= m_szOverlayValue.cx;
	}


	//only draw one trial, the current one//;
	CMeAcgChannelxj **ppMDCG = m_pMDTrial->getAllChannelPt();
 	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntChnl = m_pMDTrial->getCurntChnlIndx();
	const __int64 nSample = m_pMDTrial->getTotalSample();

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

	//all MEG channels;
	BOOL bEndDraw = false;
	__int64 newDrawPt = nPtRecord - 1;
	CPen penL; penL.CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	CPen penR; penR.CreatePen(PS_SOLID, 1, RGB(0, 0, 255));
 	CPen *pOldPen = pDC->SelectObject(&penL);
 	double *pData = NULL, dZoom = 0;

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		pData = m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;
		dZoom = m_pMegData->getShowZoomChnlMonit(c);

		if (-1 == ppMDCG[c]->m_sNameShow.Find(_T("R"))){
			pDC->SelectObject(&penL);
			y0 = nYleft;
		} else {
			pDC->SelectObject(&penR);
			y0 = nYright;
		}

		int xc = m_nAcqDrawXold[nDrawColumnN];// x0 + (nPtDraw - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
		if (xc < x0) xc = x0;//xc = (xc >  m_nAcqDrawXold[nDrawColumnN]) ? xc : m_nAcqDrawXold[nDrawColumnN];

		if (0 == nDrawChnl) {
			CRect rc = r;
			if (m_pXyOld[c].bDraw) {
				rc.left = m_pXyOld[c].x;
			} else {
				rc.left = xc;
			}
			rc.right = 1 + rc.left + (nPtRecord - nPtDraw)*m_fTimeScaleX;
			pDC->FillSolidRect(rc, m_cBackGround);
		}
		//y0 += m_nColumnBlockH;
		if (m_pXyOld[c].bDraw) {
			xc = m_pXyOld[c].x;
			pDC->MoveTo(m_pXyOld[c].x, m_pXyOld[c].y);
		} else {
			pDC->MoveTo(xc, y0 - pData[nPtDraw] * dZoom);
		}

		int x = 0, y = 0;
		for (__int64 s = nPtDraw, t = 0; s < nPtRecord; s++, t++) {
			x = xc + t*m_fTimeScaleX; ASSERT(x >= 0);// (&& ();
			if (x >= xLmt) {
				bEndDraw = true;
				newDrawPt = s - 1;
				x--;
				break;
			}

			y = y0 - pData[s] * dZoom;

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

	if (bEndDraw) {
		m_nAcqDrawXold[0] = m_nAcqDrawXnew[0] = r.left + m_nColumnOffSetX;
		//TRACE(_T("acq draw end:%d clmn:%d  x:%d \n"), bEndDraw, nClm, m_nAcqDrawXold[nClm]);
	} else {
		m_nAcqDrawXold[0] = m_nAcqDrawXnew[0];
		//TRACE(_T("acq draw reset:%d clmn:%d  x:%d \n"),bReachEnd, nClm, m_nAcqDrawXold[nClm]);
	}

	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	this->m_nDrwEndSmpXTime = (r.right - x0) / m_fTimeScaleX + m_nDrwBgnSmpXTime;
	if (m_nDrwEndSmpXTime > nSample) m_nDrwEndSmpXTime = nSample;



	return true;

	/*
	const int nYleft = r.Height() / 4.0;
	const int nYright = r.Height()*(3.0 / 4.0);


		//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//only draw one trial, the current one//;
	CMeAcqTrialxj *ppMDTrial = this->m_pMDTrial;
	CMeAcgChannelxj **ppMDCG = ppMDTrial->getAllChannelPt();
	const int nTotalChnl = ppMDTrial->getTotalChannel();
	const int nCrntChnl = ppMDTrial->getCurntChnlIndx();
	const __int64 dwSample = ppMDTrial->getTotalSample();
	//draw information;
	CString s = this->m_pMegData->m_sSesionName;//this->m_nViewWaveLengthhowGroup.m_name;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//

	const int nYleft = r.Height() / 4.0;
	const int nYright = r.Height()*(3.0 / 4.0);

	__int64 x0 = r.left;// + this->m_nColumnOffSetX;
	__int64 y0 = nYleft;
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
		if ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl)) {
			penCurrentSnsor = pDC->SelectObject(&m_penWvFmSlct);
		}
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
		if ((penCurrentSnsor) && ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl))) {
			pDC->SelectObject(penCurrentSnsor);
			penCurrentSnsor = NULL;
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
		if ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl)) {
			penCurrentSnsor = pDC->SelectObject(&m_penWvFmSlct);
		}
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
		if ((penCurrentSnsor) && ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl))) {
			pDC->SelectObject(penCurrentSnsor);
			penCurrentSnsor = NULL;
		}
	}
	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	this->m_nDrwEndSmpXTime = (r.right - x0) / m_fTimeScaleX + m_nDrwBgnSmpXTime;
	if (m_nDrwEndSmpXTime > dwSample) m_nDrwEndSmpXTime = dwSample;

	pDC->SelectObject(pOldPen);
	pDC->SetBkColor(oldBg);
	pDC->SetTextColor(oldColor);
	pDC->SelectObject(pFontOld);
	*/
}

int CAcqDraw02Overlay::drawOverlay_LftRitFrtBck(CDC* pDC, CRect r, int nYlf, int nYlb, int nYrf, int nYrb)
{
	//check parameters;
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//For avoiding slow drawing, use a buffer;
	int bn = 1.0 / this->m_fTimeScaleX;
	if (bn <= 0) bn = 2;

	CPen penLF; penLF.CreatePen(PS_SOLID, 1, RGB(125, 255, 0));
	CPen penLB; penLB.CreatePen(PS_SOLID, 1, RGB(255, 255, 0));
	CPen penRF; penRF.CreatePen(PS_SOLID, 1, RGB(125, 0, 255));
	CPen penRB; penRB.CreatePen(PS_SOLID, 1, RGB(255, 0, 255));

	int y0 = nYlf;
	int x0 = r.left + 1;
	__int64 xLmt = r.right - 1;
	if (m_bShowOverlayName) {
		x0 += m_szOverlayName.cx;
	}
	if (this->m_bShowOverlayValue) {
		xLmt -= m_szOverlayValue.cx;
	}


	//only draw one trial, the current one//;
	CMeAcgChannelxj **ppMDCG = m_pMDTrial->getAllChannelPt();
	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	const int nCrntChnl = m_pMDTrial->getCurntChnlIndx();
	const __int64 nSample = m_pMDTrial->getTotalSample();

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

	//all MEG channels;
	BOOL bEndDraw = false;
	__int64 newDrawPt = nPtRecord - 1;

	CPen *pOldPen = pDC->SelectObject(&penLF);
	double *pData = NULL, dZoom = 0;

	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		pData = m_pMegData->getMonitTrlChnlDataWave(c, true);
		if (!pData) continue;
		dZoom = m_pMegData->getShowZoomChnlMonit(c);

		if ((-1 != ppMDCG[c]->m_sNameShow.Find(_T("LF"))) ||
			(-1 != ppMDCG[c]->m_sNameShow.Find(_T("LC")))) {
			pDC->SelectObject(&penLF);
			y0 = nYlf;
		} else	if ((-1 != ppMDCG[c]->m_sNameShow.Find(_T("LP"))) ||
					(-1 != ppMDCG[c]->m_sNameShow.Find(_T("LO")))) {
			pDC->SelectObject(&penLB);
			y0 = nYlb;
		} else if ((-1 != ppMDCG[c]->m_sNameShow.Find(_T("RF"))) ||
				   (-1 != ppMDCG[c]->m_sNameShow.Find(_T("RC")))) {
			pDC->SelectObject(&penRF);
			y0 = nYrf;
		}else{//((-1 == ppMDCG[c]->m_sNameShow.Find(_T("RP")))&& (-1 == ppMDCG[c]->m_sNameShow.Find(_T("RO"))))
			pDC->SelectObject(&penRB);
			y0 = nYrb;
		}

		int xc = m_nAcqDrawXold[nDrawColumnN];// x0 + (nPtDraw - m_nDrwBgnSmpXTime)* m_fTimeScaleX;
		if (xc < x0) xc = x0;//xc = (xc >  m_nAcqDrawXold[nDrawColumnN]) ? xc : m_nAcqDrawXold[nDrawColumnN];

		if (0 == nDrawChnl) {
			CRect rc = r;
			if (m_pXyOld[c].bDraw) {
				rc.left = m_pXyOld[c].x;
			} else {
				rc.left = xc;
			}
			rc.right = 1 + rc.left + (nPtRecord - nPtDraw)*m_fTimeScaleX;
			pDC->FillSolidRect(rc, m_cBackGround);
		}
		//y0 += m_nColumnBlockH;
		if (m_pXyOld[c].bDraw) {
			xc = m_pXyOld[c].x;
			pDC->MoveTo(m_pXyOld[c].x, m_pXyOld[c].y);
		} else {
			pDC->MoveTo(xc, y0 - pData[nPtDraw] * dZoom);
		}

		int x = 0, y = 0;
		for (__int64 s = nPtDraw, t = 0; s < nPtRecord; s++, t++) {
			x = xc + t*m_fTimeScaleX; ASSERT(x >= 0);// (&& ();
			if (x >= xLmt) {
				bEndDraw = true;
				newDrawPt = s - 1;
				x--;
				break;
			}

			y = y0 - pData[s] * dZoom;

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

	if (bEndDraw) {
		m_nAcqDrawXold[0] = m_nAcqDrawXnew[0] = r.left + m_nColumnOffSetX;
		//TRACE(_T("acq draw end:%d clmn:%d  x:%d \n"), bEndDraw, nClm, m_nAcqDrawXold[nClm]);
	} else {
		m_nAcqDrawXold[0] = m_nAcqDrawXnew[0];
		//TRACE(_T("acq draw reset:%d clmn:%d  x:%d \n"),bReachEnd, nClm, m_nAcqDrawXold[nClm]);
	}

	//x0 + (s- m_nDrwBgnSmpXTime)*m_fTimeScaleX = r.right;
	this->m_nDrwEndSmpXTime = (r.right - x0) / m_fTimeScaleX + m_nDrwBgnSmpXTime;
	if (m_nDrwEndSmpXTime > nSample) m_nDrwEndSmpXTime = nSample;

	return true;
	/*

	if (m_bFirstDrawAll) {
		this->drawOverlay_LftRitFrtBckInfo(pDC, r, nYlf, nYlb, nYrf, nYrb);
	}

	//const int nYlf = r.Height() / 8.0;
	//const int nYlb = r.Height()*(3.0 / 8.0);
	//const int nYrf = r.Height()*(5.0 / 8.0);
	//const int nYrb = r.Height()*(7.0 / 8.0);

	//only draw one trial, the current one//;
	CMeAcqTrialxj *ppMDTrial = this->m_pMDTrial;
	const int nTotalChnl = this->m_pMDTrial->getTotalChannel();
	const int nCrntChnl = this->m_pMDTrial->getCurntChnlIndx();
	const __int64 dwSample = this->m_pMDTrial->getTotalSample();

	CMeAcgChannelxj **ppMDCG = ppMDTrial->m_ppMDChannelxj;
	//draw information;
	CString s = this->m_pMegData->m_sSesionName;//this->m_nViewWaveLengthhowGroup.m_name;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//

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
		if ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl)) {
			penCurrentSnsor = pDC->SelectObject(&m_penWvFmSlct);
		}
		__int64 ds = 0;
		for (__int64 s = m_nDrwBgnSmpXTime; s<dwSample; s++) {
			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;
			x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
			if (y > r.bottom) y = r.bottom;
			if (y < r.top) y = r.top;
			pDC->LineTo(x, y);
		}
		if ((penCurrentSnsor) && ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl))) {
			pDC->SelectObject(penCurrentSnsor);
			penCurrentSnsor = NULL;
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
		if ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl)) {
			penCurrentSnsor = pDC->SelectObject(&m_penWvFmSlct);
		}
		__int64 ds = 0;
		for (__int64 s = m_nDrwBgnSmpXTime; s<dwSample; s++) {
			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;
			x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
			if (y > r.bottom) y = r.bottom;
			if (y < r.top) y = r.top;
			pDC->LineTo(x, y);
		}
		if ((penCurrentSnsor) && ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl))) {
			pDC->SelectObject(penCurrentSnsor);
			penCurrentSnsor = NULL;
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
		if ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl)) {
			penCurrentSnsor = pDC->SelectObject(&m_penWvFmSlct);
		}
		__int64 ds = 0;
		for (__int64 s = m_nDrwBgnSmpXTime; s<dwSample; s++) {
			ds = s - this->m_nDrwBgnSmpXTime;
			if (ds < 0) continue;//wait;
			x = x0 + ds*this->m_fTimeScaleX;
			if (x > r.right) break;//no beyond the rect;
			y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
			if (y > r.bottom) y = r.bottom;
			if (y < r.top) y = r.top;
			pDC->LineTo(x, y);
		}
		if ((penCurrentSnsor) && ((ppMDCG[c]->m_bSelect) || (c == nCrntChnl))) {
			pDC->SelectObject(penCurrentSnsor);
			penCurrentSnsor = NULL;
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
			y = y0 - pData[s] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;//this->m_fAmplitudeMEGSensorY;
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

	//
	pDC->SelectObject(pOldPen);
	pDC->SetBkColor(oldBg);
	pDC->SetTextColor(oldColor);
	pDC->SelectObject(pFontOld);

	this->drawOverlay_LftRitFrtBckInfo(pDC, r, nYlf, nYlb, nYrf, nYrb);

	return true;

	*/
}

int CAcqDraw02Overlay::drawOverlay(CDC* pDC, CRect r)
{

	switch (this->m_nOverlayType) {
		case SM_OVERLAY_ALLCHNLS:
			{
				if (m_bFirstDrawAll) {
					m_nBaseLineY = r.Height() / 2.0;
					this->drawOverlay_AllInfo(pDC, r, m_nBaseLineY);
				}
				return this->drawOverlay_All(pDC, r, m_nBaseLineY);
			}

			break;
		case  SM_OVERLAY_LEFTRIGHT:
			{
				const int nYleft = r.Height() / 4.0;
				const int nYright = r.Height()*(3.0 / 4.0);

				if (m_bFirstDrawAll) {
					this->drawOverlay_LeftRightInfo(pDC, r, nYleft, nYright);
				}
				return this->drawOverlay_LeftRight(pDC, r,  nYleft, nYright);

			}
			break;
		case SM_OVERLAY_LFTRITFRNTBCK:
			{
				const int nYlf = r.Height() / 8.0;
				const int nYlb = r.Height()*(3.0 / 8.0);
				const int nYrf = r.Height()*(5.0 / 8.0);
				const int nYrb = r.Height()*(7.0 / 8.0);
				if (m_bFirstDrawAll) {
					this->drawOverlay_LftRitFrtBckInfo(pDC, r, nYlf, nYlb, nYrf, nYrb);
				}
				return this->drawOverlay_LftRitFrtBck(pDC, r, nYlf, nYlb, nYrf, nYrb);
			}
	}

	return false;
}

int CAcqDraw02Overlay::drawOverlay_AllInfo(CDC* pDC, CRect r, int nYlin)
{
	if (!this->updateMEGData()) return false;
	//draw information;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//
	//name;
	if (this->m_bShowOverlayName) {
		CString s("Overlay");

		CSize size = pDC->GetTextExtent(s);

		pDC->TextOut(r.left + 1, nYlin - size.cy / 2, s);

		m_szOverlayName.cx = size.cx+2;
		m_szOverlayName.cy = size.cy;

		//CString s = m_pMegData->getSessionName();//m_sSesionName;
		//if (s.IsEmpty()) {
		//	s = "Overlay";
		//}
		//CString s("Overlay");
		//int nLength = s.GetLength();
		//if (nLength > 0) {
		//	CSize size = pDC->GetTextExtent(s);
		//	//::GetTextExtentPoint32(pDC->m_hDC, s, s.GetLength(), &size);
		//	//int nChar = size.cx / nLength;
		//	CString draws = s;
		//	if (nLength > DRAW_TRIAL_NAME_MAX) {
		//		draws = s.Right(DRAW_TRIAL_NAME_MAX);
		//	}
		//	pDC->TextOut(r.left+1, this->m_nBaseLineY - size.cy / 2, draws);
		//	
		//	m_szOverlayName.cx = size.cx;
		//	m_szOverlayName.cy = size.cy;
		//}
	}

	if (this->m_bShowOverlayValue) {
		//measurements;
		CString unit = this->m_pMegData->getSelectUnitMonit(-1);
		double dMin = 0, dMean = 0, dMax = 0, dRMS = 0;
		int nMEG = 0, nEEG = 0, nVisible = 0;
		////		if (){
		//nMEG = this->m_pMegData->getMeasurementResults(dMin, dMean, dMax, dRMS, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResults(dMin, dMean, dMax, dRMS, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResults(dMin, dMean, dMax, dRMS, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
		//	} else {
		//		unit = "uV";
		//	}
		//} else {
		//	unit = "fT";
		//}
		//	}
		//else{
		//	nMEG = this->m_pMegData->getMeasurementResults(dMin, dMean, dMax, dRMS, true, false, WAVE_AMP_MEASURE_MEG);
		//	if (nMEG < 0){
		//		nEEG = this->m_pMegData->getMeasurementResults(dMin, dMean, dMax, dRMS, true, false, WAVE_AMP_MEASURE_EEG);
		//		if (nEEG < 0){
		//			nVisible = this->m_pMegData->getMeasurementResults(dMin, dMean, dMax, dRMS, false, true, WAVE_AMP_MEASURE_ALL);
		//		}
		//		else{
		//			unit = "uV";
		//		}
		//	}
		//	else{
		//		unit = "fT";
		//	}
		//}

		CString s1, s2, s3, s4;


		s1.Format(_T("Min%0.1f %s"), dMin, unit);
		s2.Format(_T("Mean%0.1f %s"), dMean, unit);
		s3.Format(_T("Max%0.1f %s"), dMax, unit);
		s4.Format(_T("RMS%0.1f %s"), dRMS, unit);

		CSize size1, size2, size3, size4;
		::GetTextExtentPoint32(pDC->m_hDC, s1, s1.GetLength(), &size1);
		::GetTextExtentPoint32(pDC->m_hDC, s2, s2.GetLength(), &size2);
		::GetTextExtentPoint32(pDC->m_hDC, s3, s3.GetLength(), &size3);
		::GetTextExtentPoint32(pDC->m_hDC, s4, s4.GetLength(), &size4);
		int wmax = max(size1.cx, size2.cx);
		wmax = max(wmax, size3.cx);
		wmax = max(wmax, size4.cx);
		int h = size1.cy;
		pDC->TextOut(r.right - wmax, nYlin - 2 * h - 1, s4, s4.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYlin - h - 1, s3, s3.GetLength());
		pDC->TextOut(r.right - wmax, nYlin, s2, s2.GetLength());
		pDC->TextOut(r.right - wmax, nYlin + h + 1, s1, s1.GetLength());

		m_szOverlayValue.cx = wmax + 2;
		m_szOverlayValue.cy = size1.cy;
	}
	pDC->SetTextColor(oldColor);
	pDC->SetBkColor(oldBg);
	pDC->SelectObject(pFontOld);

	return true;

}

int CAcqDraw02Overlay::drawOverlay_LeftRightInfo(CDC* pDC, CRect r, int nYleft, int nYright)
{
	if (!this->updateMEGData()) return false;

	//measurements;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//

	if (this->m_bShowOverlayName) {
		CString sL("Left"), sR("Right");

		CSize sizeL = pDC->GetTextExtent(sL);
		CSize sizeR = pDC->GetTextExtent(sR);
		CSize szMax = sizeL;
		if (szMax.cx < sizeR.cx) szMax.cx = sizeR.cx;
		if (szMax.cy < sizeR.cy) szMax.cy = sizeR.cy;

		pDC->TextOut(r.left + 1, nYleft - szMax.cy / 2, sL);
		pDC->TextOut(r.left + 1, nYright - szMax.cy / 2, sR);

		m_szOverlayName.cx = szMax.cx + 2;
		m_szOverlayName.cy = szMax.cy;

		////::GetTextExtentPoint32(pDC->m_hDC, s, s.GetLength(), &size);
		////int nChar = size.cx / nLength;
		//CString draws = s;
		//if (nLength > DRAW_TRIAL_NAME_MAX) {
		//	draws = s.Right(DRAW_TRIAL_NAME_MAX);
		//}
		//pDC->TextOutW(r.left - this->m_nColumnOffSetX, nYleft - 16, _T("Left"));
		//pDC->TextOut(r.left - this->m_nColumnOffSetX, nYright - 16, _T("Right"));

	}

	if (this->m_bShowOverlayValue) {
		CString unit = this->m_pMegData->getSelectUnitMonit(-1);
		//left values;
		double dMin = 0, dMean = 0, dMax = 0, dRMS=0;
		////this->m_pMegData->getMeasurementResultsSN(_T("L"),dMin,dMean,dMax,dRMS,true);
		//int nMEG = 0, nEEG = 0, nVisible = 0;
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

		//s1.Format(_T("Min%0.1f fT"), dMin);
		//s2.Format(_T("Mea%0.1f fT"),dMean);
		//s3.Format(_T("Max%0.1f fT"),dMax);
		//s4.Format(_T("RMS%0.1f fT"),dRMS);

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
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("R"), dMin, dMean, dMax, dRMS, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_ALL);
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

		//s1.Format(_T("Min%0.1f fT"),dMin);
		//s2.Format(_T("Mea%0.1f fT"), dMean);
		//s3.Format(_T("Max%0.1f fT"),dMax);
		//s4.Format(_T("RMS%0.1f fT"),dRMS);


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

		m_szOverlayValue.cx = wmax + 2;
		m_szOverlayValue.cy = size1.cy;

	}

	pDC->SetTextColor(oldColor);
	pDC->SetBkColor(oldBg);
	pDC->SelectObject(pFontOld);

	return true;
}
int CAcqDraw02Overlay::drawOverlay_LftRitFrtBckInfo(CDC* pDC, CRect r, int nYlf, int nYlb, int nYrf, int nYrb)
{
	if (!this->updateMEGData()) return false;
	//measurements;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//

	if (this->m_bShowOverlayName) {
		CString sLf("LftFront"), sLb("LeftBack"), sRf("RightFront"), sRb("RightBack");


		CSize szLf = pDC->GetTextExtent(sLf);
		CSize szLb = pDC->GetTextExtent(sLb);
		CSize szRf = pDC->GetTextExtent(sRf);
		CSize szRb = pDC->GetTextExtent(sRb);
		CSize szMax = szLf;
		if (szMax.cx < szLb.cx) szMax.cx = szLb.cx;
		if (szMax.cx < szRf.cx) szMax.cx = szRf.cx;
		if (szMax.cx < szRb.cx) szMax.cx = szRb.cx;

		if (szMax.cy < szLb.cy) szMax.cy = szLb.cy;
		if (szMax.cy < szRf.cy) szMax.cy = szRf.cy;
		if (szMax.cy < szRb.cy) szMax.cy = szRb.cy;

		pDC->TextOut(r.left+1,  nYlf - szMax.cy/2.0, sLf);
		pDC->TextOut(r.left + 1, nYlb - szMax.cy / 2.0, sLb);
		pDC->TextOut(r.left + 1, nYrf - szMax.cy / 2.0, sRf);
		pDC->TextOut(r.left + 1, nYrb - szMax.cy / 2.0, sRb);

		m_szOverlayName.cx = szMax.cx + 2;
		m_szOverlayName.cy = szMax.cy;
	}

	if (this->m_bShowOverlayValue) {
		CString unit = this->m_pMegData->getSelectUnitMonit(-1);

		//left values;
		double dMin = 0, dMean = 0, dMax = 0, dRMS = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0, a1 = 0, a2 = 0, a3 = 0, a4 = 0;
		//m_pMegData->getMeasurementResultsSN(_T("LF"),b1,b2,b3,b4,true);
		int nMEG = 0, nEEG = 0, nVisible = 0;

		//nMEG = this->m_pMegData->getMeasurementResultsSN(_T("LF"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_MEG);
		//if (nMEG < 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("LF"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG < 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("LF"), b1, b2, b3, b4, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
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
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("LC"), a1, a2, a3, a4, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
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

		//s1.Format(_T("Min%0.1f fT"), dMin);
		//s2.Format(_T("Mea%0.1f fT"),dMean);
		//s3.Format(_T("Max%0.1f fT"),dMax);
		//s4.Format(_T("RMS%0.1f fT"),dRMS);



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
		//if (nMEG <= 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("LP"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG <= 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("LP"), b1, b2, b3, b4, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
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
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("LO"), a1, a2, a3, a4, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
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

		//s1.Format(_T("Min%0.1f fT"),dMin);
		//s2.Format(_T("Mea%0.1f fT"),dMean);
		//s3.Format(_T("Max%0.1f fT"),dMax);
		//s4.Format(_T("RMS%0.1f fT"),dRMS);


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
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("RF"), b1, b2, b3, b4, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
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
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("RC"), a1, a2, a3, a4, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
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

		//s1.Format(_T("Min%0.1f fT"),dMin);
		//s2.Format(_T("Mea%0.1f fT"),dMean);
		//s3.Format(_T("Max%0.1f fT"),dMax);
		//s4.Format(_T("RMS%0.1f fT"),dRMS);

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
		//if (nMEG <= 0) {
		//	nEEG = this->m_pMegData->getMeasurementResultsSN(_T("RP"), b1, b2, b3, b4, true, m_bShowSelectTimeWndPeaks, WAVE_AMP_MEASURE_EEG);
		//	if (nEEG <= 0) {
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("RP"), b1, b2, b3, b4, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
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
		//		nVisible = this->m_pMegData->getMeasurementResultsSN(_T("RO"), a1, a2, a3, a4, m_bShowSelectTimeWndPeaks, true, WAVE_AMP_MEASURE_ALL);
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
		//s1.Format(_T("Min%0.1f fT"),dMin);
		//s2.Format(_T("Mea%0.1f fT"),dMean);
		//s3.Format(_T("Max%0.1f fT"),dMax);
		//s4.Format(_T("RMS%0.1f fT"),dRMS);


		::GetTextExtentPoint32(pDC->m_hDC, s1, s1.GetLength(), &size1);
		::GetTextExtentPoint32(pDC->m_hDC, s2, s2.GetLength(), &size2);
		::GetTextExtentPoint32(pDC->m_hDC, s3, s3.GetLength(), &size3);
		::GetTextExtentPoint32(pDC->m_hDC, s4, s4.GetLength(), &size4);
		wmax = max(size1.cx, size2.cx);
		wmax = max(wmax, size3.cx);
		wmax = max(wmax, size4.cx);
		h = size1.cy;
		pDC->TextOut(r.right - wmax, nYrb - h - h - 2, s3, s3.GetLength());//up maximum;
		pDC->TextOut(r.right - wmax, nYrb - h - 1, s3, s3.GetLength());  //up maximum;
		pDC->TextOut(r.right - wmax, nYrb, s2, s2.GetLength());
		pDC->TextOut(r.right - wmax, nYrb + h + 1, s1, s1.GetLength());

		m_szOverlayValue.cx = wmax + 2;
		m_szOverlayValue.cy = size1.cy;

	}

	pDC->SetTextColor(oldColor);
	pDC->SetBkColor(oldBg);
	pDC->SelectObject(pFontOld);

	return true;

}


