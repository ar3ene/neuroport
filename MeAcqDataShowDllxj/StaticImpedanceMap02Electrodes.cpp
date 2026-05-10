// StaticImpedanceMap02Electrodes.cpp : implementation file
//

#include "stdafx.h"
#include "StaticImpedanceMap02Electrodes.h"


// CStaticImpedanceMap02Electrodes

IMPLEMENT_DYNAMIC(CStaticImpedanceMap02Electrodes, CStaticImpedanceMap)

CStaticImpedanceMap02Electrodes::CStaticImpedanceMap02Electrodes()

{

	this->m_penCntWavBkgWhite.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));  //by default, it is black;
	this->m_penCntWavBkgBlack.CreatePen(PS_SOLID, 1, RGB(0, 255, 0));  //by default, it is green



}

CStaticImpedanceMap02Electrodes::~CStaticImpedanceMap02Electrodes()
{
}

BEGIN_MESSAGE_MAP(CStaticImpedanceMap02Electrodes, CStaticImpedanceMap)
END_MESSAGE_MAP()

int CStaticImpedanceMap02Electrodes::drawContourMapWaveform(CDC* pDC, int sX, int sY, int nW, int nH, bool borntRadiology)
{
	if (!this->updateMEGdata()) {
		return false;
	}
	try {
		const int nChannel = this->m_dataGridRect.m_nCntSnsr2DNumb;
		if (nChannel <= 0) {
			return false;
		}
		SnsrLocIndImp* sli = this->m_dataGridRect.m_pSnsrLocIndx2D;
		if (!sli) {
			return false;
		}
		CMeAcgChannelxj **chdt = m_pMDTrial->m_ppMDChannelxj; ASSERT(chdt);

		CPen* pWave =  pWave = &this->m_penCntWavBkgBlack;

		LOGPEN lp;
		pWave->GetLogPen(&lp);
		CPen redPen(lp.lopnStyle, lp.lopnWidth.x, RGB(255, 0, 0));//fixed, red color for selection;

		CPen *pOldPen = (CPen *)m_pDcMemo->SelectObject(pWave);
		float  dXs = m_dZoomXtime;//m_pMEGDrawxj->m_fTimeScaleX;
		float  dYs = m_dZoomYamplitude;
		__int64 nViewWaveLength = this->m_nSelectE - this->m_nSelectB + 1;
		int nBaseXshift = 0;
		if (!this->m_bWaveFromSensor) {
			nBaseXshift = (nViewWaveLength / 2.0)*dXs;//*dXs;	m_dCntmap2DrawZoomX*
		}
		__int64 sb = m_nSelectB, se = m_nSelectE;
		if (sb < 0) sb = 0;
		const __int64 uSample = this->m_pMDTrial->getTotalSample();
		if (se > uSample) se = uSample - 1;
		double* pData = NULL;//int x,y, x1,y1,xx;
		for (int i = 0; i < nChannel; i++) {
			int ci = sli[i].nChnlID;

 			pData = chdt[ci]->getDataWave();//m_pData;

			int x1 = sX + sli[i].x*m_dCntmap2DrawZoomX - (nBaseXshift);//*m_dCntmap2DrawZoomX);
			if (borntRadiology) { //reverse;
				x1 = nW - x1 - 2 * nBaseXshift;//becase x1 minus 1;
			}

			int y1 = nH - (sY + sli[i].y*m_dCntmap2DrawZoomY);

			if (m_bNoseUp) {
				y1 = nH - y1;
			}

			if (x1 < 0) x1 = 0;
			if (x1 >= nW) x1 = nW - 1;
			if (y1 < 0) y1 = 0;
			if (y1 >= nH) y1 = nH - 1;
			if (m_pMDTrial->m_nCurntChannel == sli[i].nChnlID) {
				m_pDcMemo->SelectObject(&redPen);

				int xx = 0;
				pDC->MoveTo(x1, y1 - pData[sb] * dYs);
				for (int s = sb + 1; s<se; s++) {
					int x = x1 + xx*dXs;
					int y = y1 - pData[s] * dYs;// chdt[c]->m_fShowGain;
					pDC->LineTo(x, y);
					xx++;
				}

				//draw it at the left corner;
				int xch = 1;
				int ych = nH - this->m_nCntMapBorder / 2.0;
				pDC->MoveTo(xch + (se - sb)*dXs / 2.0, ych);
				pDC->LineTo(xch + (se - sb)*dXs / 2.0, ych - m_nCntMapBorder / 2.0); //y axis;
				pDC->MoveTo(xch, ych);
				pDC->LineTo(xch + (se - sb)*dXs, ych);         //x axis;

				m_pDcMemo->SelectObject(pWave);      //draw waveform;

				xx = 0;
				pDC->MoveTo(xch, ych - pData[sb] * dYs);
				for (int s = sb + 1; s<se; s++) {
					int x = xch + xx*dXs;
					int y = ych - pData[s] * dYs;
					pDC->LineTo(x, y);
					xx++;
				}

			} else {
				int xx = 0;
				pDC->MoveTo(x1, y1 - pData[sb] * dYs);
				for (int s = sb + 1; s<se; s++) {
					int x = x1 + xx*dXs;
					int y = y1 - pData[s] * dYs;//chdt[c]->m_fShowGain;
					pDC->LineTo(x, y);
					xx++;
				}
			}
		}

		m_pDcMemo->SelectObject(pOldPen);

	} catch (...) {
		::AfxMessageBox(_T("Draw sensor error !"));
	}

	return true;
}

int CStaticImpedanceMap02Electrodes::drawSensors(CDC* pDC, bool bOrntRadiology)
{
	if (!m_bShowSensor) return true;
	if (NULL == m_dataGridRect.m_pSnsrLocIndx2D) {
		 this->initMapShow();
		if (!this->m_dataGridRect.m_pSnsrLocIndx2D) {
			return false;
		}
	}

	try {
		CPen whitePen(PS_SOLID, m_nSensorWide, m_clFrgrnd);    // show sensor
		CPen grayPen(PS_SOLID, m_nSensorWide, RGB(125, 125, 125));// hide sensor
		CPen yellowPen(PS_SOLID, m_nSensorWide, RGB(255, 255, 0));   //select
		CPen redPen(PS_SOLID, m_nSensorWide, RGB(255, 0, 0));    	//current click	

		CPen *pOldPen = (CPen *)m_pDcMemo->SelectObject(&whitePen);
		int nMemW = this->m_rMemo.Width();
		int nMemH = this->m_rMemo.Height();

		SnsrLocIndImp* pSLI = this->m_dataGridRect.m_pSnsrLocIndx2D;//new SnsrLocIndImp[nChl];
		int nChannel = m_dataGridRect.m_nCntSnsr2DNumb;

		for (int c = 0; c < nChannel; c++) {
			if (pSLI[c].nChnlID < 1) { //not set
				continue;
			}

			int x1 = m_nCntMapBorder / 2 + pSLI[c].x*m_dCntmap2DrawZoomX;;
			if (bOrntRadiology) {
				x1 = nMemW - x1;
			}
			int y1 = nMemH - (m_nCntMapBorder / 2 + pSLI[c].y*m_dCntmap2DrawZoomY);

			if (this->m_bNoseUp) {
				y1 = nMemH - y1;
			}

			if (x1 < 0) x1 = 0;
			if (x1 >= nMemW) x1 = nMemW - 1;
			if (y1 < 0) y1 = 0;
			if (y1 >= nMemH) y1 = nMemH - 1;
			//TRACE(_T("Draw sensor:%d (%d %d %d %d) \n"), c, x1,x2,y1,y2);
			if (this->m_pMegDataxj->isSelectChnl4Alltrials(pSLI[c].nChnlID)) {
				m_pDcMemo->SelectObject(&yellowPen);
				m_pDcMemo->MoveTo(x1 + m_nSizeSensor, y1);
				m_pDcMemo->AngleArc(x1, y1, m_nSizeSensor, 0, 360);
				m_pDcMemo->SelectObject(&whitePen);
			} else if (!this->m_pMegDataxj->isShowChnl4Alltrials(pSLI[c].nChnlID)) {
				m_pDcMemo->SelectObject(&grayPen);
				m_pDcMemo->MoveTo(x1 + m_nSizeSensor, y1);
				m_pDcMemo->AngleArc(x1, y1, m_nSizeSensor, 0, 360);
				m_pDcMemo->SelectObject(&whitePen);
			} else if (m_pMDTrial->m_nCurntChannel == pSLI[c].nChnlID) {//current channel;
				m_pDcMemo->SelectObject(&redPen);
				m_pDcMemo->MoveTo(x1 + m_nSizeSensor, y1);
				m_pDcMemo->AngleArc(x1, y1, m_nSizeSensor, 0, 360);
				m_pDcMemo->SelectObject(&whitePen);
			} else {
				m_pDcMemo->MoveTo(x1 + m_nSizeSensor, y1);
				m_pDcMemo->AngleArc(x1, y1, m_nSizeSensor, 0, 360);
			}
		}

		m_pDcMemo->SelectObject(pOldPen);
	} catch (...) {
		::AfxMessageBox(_T("Draw sensor error !"));
	}

	return true;
}

int CStaticImpedanceMap02Electrodes::drawSensorsName(CDC* pDC, bool bOrntRadiology)
{
	if (!m_bShowLabel) return true;
	if (NULL == m_dataGridRect.m_pSnsrLocIndx2D) {
		this->initMapShow();
		if (!this->m_dataGridRect.m_pSnsrLocIndx2D) {
			return false;
		}
	}

	try {
		int nOldBM = m_pDcMemo->SetBkMode(TRANSPARENT);
		COLORREF oldCT = m_pDcMemo->SetTextColor(this->m_clTxt);
		CFont* pOldFT = m_pDcMemo->SelectObject(m_cmFont);
		int nMemW = this->m_rMemo.Width();
		int nMemH = this->m_rMemo.Height();

		SnsrLocIndImp* pSLI = this->m_dataGridRect.m_pSnsrLocIndx2D;//new SnsrLocIndImp[nChl];
		int nChannel = m_dataGridRect.m_nCntSnsr2DNumb;
		CMeAcgChannelxj **chdt = m_pMDTrial->m_ppMDChannelxj; ASSERT(chdt);
		int r, g, b, divid, x1, y1; CSize cs;
		for (int c = 0; c < nChannel; c++) {
			if (pSLI[c].nChnlID < 0) {
				continue;
			}

			x1 = m_nCntMapBorder / 2 + pSLI[c].x*m_dCntmap2DrawZoomX;
			if (bOrntRadiology) {
				x1 = nMemW - x1; //reverse x;
			}
			y1 = nMemH - (m_nCntMapBorder / 2 + pSLI[c].y*m_dCntmap2DrawZoomY);

			if (this->m_bNoseUp) {
				y1 = nMemH - y1;
			}

			if (x1 < 0) x1 = 0;
			if (x1 >= nMemW) x1 = nMemW - 1;
			if (y1 < 0) y1 = 0;
			if (y1 >= nMemH) y1 = nMemH - 1;
			//TRACE(_T("Draw sensor:%d (%d %d %d %d) \n"), c, x1,x2,y1,y2);
			//(1) 1st letter, M->MEG,;remove
			CString s = chdt[pSLI[c].nChnlID]->m_sNameShow.Right(4);//m_sNameShow.Right(4);
			switch (this->m_nSnsNameLength) {
				case  CMSNSNAME_LEFT4:
					s = chdt[pSLI[c].nChnlID]->m_sNameShow.Left(4);
					break;
				case CMSNSNAME_ALLNAME:
					s = chdt[pSLI[c].nChnlID]->m_sNameShow;
					break;
			}

			//(2)2nd letter, L->left, R->Right, Z->Zenith (midline);
			if (this->m_nSnsNameSpatialColor) {
				switch (s.GetAt(1)) {
					case 'F':
						switch (s.GetAt(0)) {
							case 'L':
								r = 125;
								g = 0;//204;
								b = 122;
								break;
							case 'R':
								r = 125;
								g = 255;
								b = 204;
								break;
							default:
								r = 0;
								g = 204;
								b = 255;
						}
						break;
					case 'C':
						switch (s.GetAt(0)) {
							case 'L':
								r = 0;
								g = 255;
								b = 153;
								break;
							case 'R':
								r = 255;
								g = 153;
								b = 0;
								break;
							default:
								r = 0;
								g = 153;
								b = 255;
						}
						break;
					case 'P':
						switch (s.GetAt(0)) {
							case 'L':
								r = 255;
								g = 255;
								b = 0;
								break;
							case 'R':
								r = 255;
								g = 102;
								b = 102;
								break;
							default:
								r = 102;
								g = 102;
								b = 255;
						}
						break;
					case 'O':
						switch (s.GetAt(0)) {
							case 'L':
								r = 0;
								g = 200;
								b = 255;
								break;
							case 'R':
								r = 255;
								g = 125;
								b = 51;
								break;
							default:
								r = 51;
								g = 125;
								b = 255;
						}
						break;
					default: //temp
						switch (s.GetAt(0)) {
							case 'L':
								r = 0;
								g = 255;
								b = 0;
								break;
							case 'R':
								r = 255;
								g = 0;
								b = 0;
								break;
							default:
								r = 0;
								g = 0;
								b = 255;
						}
				}
				m_pDcMemo->SetTextColor(RGB(r, g, b));
			} else {
				m_pDcMemo->SetTextColor(this->m_clTxt);
			}

			cs = m_pDcMemo->GetOutputTextExtent(s);
			m_pDcMemo->TextOut(x1 - cs.cx / 2.0, y1 - cs.cy / 2.0, s);
		}

		m_pDcMemo->SetTextColor(oldCT);
		m_pDcMemo->SetBkMode(nOldBM);
		m_pDcMemo->SelectObject(pOldFT);

	} catch (...) {
		::AfxMessageBox(_T("Draw sensor error !"));
	}

	return true;

}

int CStaticImpedanceMap02Electrodes::checkSensorName(CPoint point, bool bOrntRadiology, BOOL bSwitchSnsSelect, BOOL bSwitchSnsShow)
{
	//test;
	//TRACE(_T("check sensor name point:%d %d %d %d\n"), point.x,point.y,this->m_bRadiology,bOrntRadiology);
	if (!m_bShowSensor) return true;
	if (!this->m_pMDTrial) return false;
	if (!this->m_pMegDataxj) return false;

	if (NULL == m_dataGridRect.m_pSnsrLocIndx2D) {
		this->initMapShow();
		if (!this->m_dataGridRect.m_pSnsrLocIndx2D) {
			return false;
		}
	}
	try {
		CMeAcgChannelxj **chdt = m_pMDTrial->m_ppMDChannelxj;
		if (!chdt) return false;
		int nMemW = this->m_rMemo.Width();
		int nMemH = this->m_rMemo.Height();

		SnsrLocIndImp* pSLI = this->m_dataGridRect.m_pSnsrLocIndx2D;//new SnsrLocIndImp[nChl];
		int nChannel = m_dataGridRect.m_nCntSnsr2DNumb;
		for (int c = 0; c < nChannel; c++) {
			if (pSLI[c].nChnlID < 0) {
				continue;
			}

			int x1 = m_nCntMapBorder / 2 + pSLI[c].x *m_dCntmap2DrawZoomX;;
			if (bOrntRadiology) {
				x1 = nMemW - x1;
			}
			int y1 = nMemH - (m_nCntMapBorder / 2 + pSLI[c].y*m_dCntmap2DrawZoomY);

			if (this->m_bNoseUp) {
				y1 = nMemH - y1;
			}

			if (x1 < 0) x1 = 0;
			if (x1 >= nMemW) x1 = nMemW - 1;
			if (y1 < 0) y1 = 0;
			if (y1 >= nMemH) y1 = nMemH - 1;

			if ((point.x >(x1 - m_nSizeSensor)) && (point.x < (x1 + m_nSizeSensor)) &&
				(point.y >(y1 - m_nSizeSensor)) && (point.y <  (y1 + m_nSizeSensor))) {
				int nC = pSLI[c].nChnlID;
				m_pMDTrial->m_nCurntChannel = nC;
				this->m_sCurrentChnlName = chdt[nC]->m_sNameShow;//m_sNameShow;

				//2014;
				if (bSwitchSnsSelect) {
					if (m_pMegDataxj->isSelectChnl4Alltrials(nC)) { //tangle the status;
						m_pMegDataxj->setSelectChnl4Alltrials(nC, false, false);
					} else {
						m_pMegDataxj->setSelectChnl4Alltrials(nC, true, false);
					}
				}

				if (bSwitchSnsShow) {
					if (m_pMegDataxj->isShowChnl4Alltrials(nC)) { //tangle the status;
						m_pMegDataxj->setShowChnl4Alltrials(nC, false);
					} else {
						m_pMegDataxj->setShowChnl4Alltrials(nC, true);
					}
				}

				//this->_cleanMemoDraw();
				//this->Invalidate(false);//(0,0,this->m_nCntMapBorder
				return true;
			}
		}

	} catch (...) {
		::AfxMessageBox(_T("Draw sensor error !"));
	}

	return false;
}

int CStaticImpedanceMap02Electrodes::drawSelectChnlName(CDC* pDC)
{
	if (!m_bShowSensor) return true;
	int nOldBM = pDC->SetBkMode(TRANSPARENT);
	COLORREF oldCT = pDC->SetTextColor(this->m_clTxt);
	CFont* pOldFT = pDC->SelectObject(m_cmFont);

	pDC->TextOut(0, 0, m_sCurrentChnlName);

	pDC->SetTextColor(oldCT);
	pDC->SetBkMode(nOldBM);
	pDC->SelectObject(pOldFT);

	return true;
}



