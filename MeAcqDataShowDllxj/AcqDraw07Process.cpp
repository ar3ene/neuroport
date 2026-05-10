#include "stdafx.h"
#include "AcqDraw07Process.h"


CAcqDraw07Process::CAcqDraw07Process()
{
}


CAcqDraw07Process::~CAcqDraw07Process()
{
}

int CAcqDraw07Process::autoFitView(CRect r, CMeAcqDataxj* pAryMeds, bool bX, bool bY)
{
	this->m_pMegData = pAryMeds;
	if (!this->updateMEGData()) return false;

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				__int64 nSample = m_pMegData->getTotalSample();//(&nChannel, &dwSample,&ppMDTrial);
				if (nSample <= 0) return false;
				if (bX)this->m_fTimeScaleX = (float)(r.Width()) / nSample;
				if (this->m_bFirstOverlapView) {
					this->m_nBaseLineY = r.Height() / 2;
					this->m_bFirstOverlapView = false;
				} else {
					if (bY)this->m_nBaseLineY = r.Height() / 2;
				}
			}
			break;
		case SHOW_MODE_COLUMN:
			{
				int nChnl = m_pMegData->getTotalChannel();
				m_nDrawColumnNo = nChnl / SM_STD_CHNL4COLUMN;
				if (m_nDrawColumnNo < SM_COLUMN_NUM_MIN) m_nDrawColumnNo = SM_COLUMN_NUM_MIN;
				if (m_nDrawColumnNo > SM_COLUMN_NUM_MAX) m_nDrawColumnNo = SM_COLUMN_NUM_MAX;

				__int64 nSample = m_pMegData->getTotalSample();//(&nChannel, &dwSample,&ppMDTrial);
				if (nSample <= 0) return false;

				if (bX)this->m_fTimeScaleX = (float)(r.Width()) / (nSample*this->m_nDrawColumnNo);
				if (bY)this->m_nBaseLineY = r.Height() / 2;
			}
			break;
		case SHOW_MODE_OVLY_CLN:
			{
				__int64 nSample = m_pMegData->getTotalSample();//(&nChannel, &dwSample,&ppMDTrial);
				if (nSample <= 0) return false;

				if (bX)this->m_fTimeScaleX = (float)(r.Width()) / (nSample*this->m_nDrawColumnNo);
				if (bY)this->m_nBaseLineY = r.Height() / 2;
			}
	}
	return true;
	////check the samples;
	//if(this->m_fTimeScaleX < 0.5){
	//	if(IDYES == ::AfxMessageBox(_T("More than 2 points will be on one pixel, Woudl you like to set to 2?"), MB_YESNO)){
	//		this->m_fTimeScaleX =0.5;
	//	}
	//}

}

int CAcqDraw07Process::setViewPositionX(int nShowPpType)
{
	if (!this->updateMEGData()) return false;
	__int64 nSample = m_pMegData->getTotalSample();//(&nChannel, &dwSample,&ppMDTrial);
	if (nSample <= 0) return false;

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				switch (nShowPpType) {

					case SHOW_WAVE_MIDDLE_AT_MEDIAN: //show the middle point of the waveform at the median of the viewer;
						{
							__int64 nMp = nSample / 2.0;
							__int64 nHalfPts4Viewer = (m_nDrwEndSmpXTime - m_nDrwBgnSmpXTime) / 2.0;
							if (nHalfPts4Viewer < 1) nHalfPts4Viewer = 1;
							m_nDrwBgnSmpXTime = nMp - nHalfPts4Viewer;
							if (m_nDrwBgnSmpXTime < 0) m_nDrwBgnSmpXTime = 0;
							if (m_nDrwBgnSmpXTime >= nSample) m_nDrwBgnSmpXTime = nSample - 1;
						}
						break;
					case SHOW_WAVE_POINT2SELECT:
						{
							__int64 sb = 0, se = 0, st = 0;
							this->m_pMegData->getSelect(sb, se);
							//st = (se - sb); if (st < 1) st = 1;

							__int64 nMp = (se + sb) / 2.0;
							__int64 nHalfPts4Viewer = (m_nDrwEndSmpXTime - m_nDrwBgnSmpXTime) / 2.0;
							if (nHalfPts4Viewer < 1) nHalfPts4Viewer = 1;
							m_nDrwBgnSmpXTime = nMp - nHalfPts4Viewer;
							if (m_nDrwBgnSmpXTime < 0) m_nDrwBgnSmpXTime = 0;
							if (m_nDrwBgnSmpXTime >= nSample) m_nDrwBgnSmpXTime = nSample - 1;
						}
						break;
					case SHOW_WAVE_FROM_BEGIN:
						m_nDrwBgnSmpXTime = 0;
						break;
					case SHOW_WAVE_TO_END://the end point of the draw is the end of the waveform data;
						{
							__int64 nPts4Viewer = (m_nDrwEndSmpXTime - m_nDrwBgnSmpXTime) / 2.0;
							if (nPts4Viewer < 1) nPts4Viewer = 1;
							m_nDrwBgnSmpXTime = nSample - nPts4Viewer;
							if (m_nDrwBgnSmpXTime < 0) m_nDrwBgnSmpXTime = 0;
							if (m_nDrwBgnSmpXTime >= nSample) m_nDrwBgnSmpXTime = nSample - 1;
						}
						break;
					case SHOW_WAVE_POINT2MEDIAN:
						{
							//CDlgSetWavePt4CenterView dlgwcv;
							//dlgwcv.m_pMegDataxj = m_pMegData;
							//dlgwcv.m_pMegDraw = this;
							//if (IDOK == dlgwcv.DoModal()) {

							//}
						}
						break;
					default:
						::AfxMessageBox(_T("Set view position x (horizontal) error!"));
						return false;
				}
			}
			break;
		case SHOW_MODE_COLUMN:
			{
				switch (nShowPpType) {
					case SHOW_WAVE_MIDDLE_AT_MEDIAN: //show the middle point of the waveform at the median of the viewer;
						{
							__int64 nMp = nSample / 2.0;
							__int64 nHalfPts4Viewer = (m_nDrwEndSmpXTime - m_nDrwBgnSmpXTime) / 2.0;
							if (nHalfPts4Viewer < 1) nHalfPts4Viewer = 1;
							m_nDrwBgnSmpXTime = nMp - nHalfPts4Viewer;
							if (m_nDrwBgnSmpXTime < 0) m_nDrwBgnSmpXTime = 0;
							if (m_nDrwBgnSmpXTime >= nSample) m_nDrwBgnSmpXTime = nSample - 1;
						}
						break;
					case SHOW_WAVE_POINT2SELECT:
						{
							__int64 sb = 0, se = 0, st = 0;
							this->m_pMegData->getSelect(sb, se);
							//st = (se - sb); if (st < 1) st = 1;

							__int64 nMp = (se + sb) / 2.0;
							__int64 nHalfPts4Viewer = (m_nDrwEndSmpXTime - m_nDrwBgnSmpXTime) / 2.0;
							if (nHalfPts4Viewer < 1) nHalfPts4Viewer = 1;
							m_nDrwBgnSmpXTime = nMp - nHalfPts4Viewer;
							if (m_nDrwBgnSmpXTime < 0) m_nDrwBgnSmpXTime = 0;
							if (m_nDrwBgnSmpXTime >= nSample) m_nDrwBgnSmpXTime = nSample - 1;
						}
						break;
					case SHOW_WAVE_FROM_BEGIN:
						m_nDrwBgnSmpXTime = 0;
						break;

					case SHOW_WAVE_TO_END://the end point of the draw is the end of the waveform data;
						{
							__int64 nHalfPts4Viewer = (m_nDrwEndSmpXTime - m_nDrwBgnSmpXTime) / 2.0;
							if (nHalfPts4Viewer < 1) nHalfPts4Viewer = 1;
							m_nDrwBgnSmpXTime = nSample - nHalfPts4Viewer;
							if (m_nDrwBgnSmpXTime < 0) m_nDrwBgnSmpXTime = 0;
							if (m_nDrwBgnSmpXTime >= nSample) m_nDrwBgnSmpXTime = nSample - 1;
						}
						break;
					case SHOW_WAVE_POINT2MEDIAN:
						{
							//CDlgSetWavePt4CenterView dlgwcv;
							//dlgwcv.m_pMegDataxj = m_pMegData;
							//dlgwcv.m_pMegDraw = this;
							//if (IDOK == dlgwcv.DoModal()) {

							//}
						}
						break;
					default:
						::AfxMessageBox(_T("Set view position x (horizontal) error!"));
						return false;
				}
			}
			break;
		case SHOW_MODE_OVLY_CLN:
			{
				switch (nShowPpType) {
					case SHOW_WAVE_FROM_BEGIN:
						m_nDrwBgnSmpXTime = 0;
						break;
					case SHOW_WAVE_MIDDLE_AT_MEDIAN: //show the middle point of the waveform at the median of the viewer;
						{
							__int64 nMp = nSample / 2.0;
							__int64 nHalfPts4Viewer = (m_nDrwEndSmpXTime - m_nDrwBgnSmpXTime) / 2.0;
							m_nDrwBgnSmpXTime = nMp - nHalfPts4Viewer;
							if (m_nDrwBgnSmpXTime < 0) m_nDrwBgnSmpXTime = 0;
							if (m_nDrwBgnSmpXTime >= nSample) m_nDrwBgnSmpXTime = nSample - 1;
						}
						break;
					case SHOW_WAVE_POINT2SELECT:
						{
							__int64 sb = 0, se = 0, st = 0;
							this->m_pMegData->getSelect(sb, se);
							//st = (se - sb); if (st < 1) st = 1;

							__int64 nMp = (se + sb) / 2.0;
							__int64 nHalfPts4Viewer = (m_nDrwEndSmpXTime - m_nDrwBgnSmpXTime) / 2.0;
							m_nDrwBgnSmpXTime = nMp - nHalfPts4Viewer;
							if (m_nDrwBgnSmpXTime < 0) m_nDrwBgnSmpXTime = 0;
							if (m_nDrwBgnSmpXTime >= nSample) m_nDrwBgnSmpXTime = nSample - 1;
						}
						break;
					case SHOW_WAVE_TO_END://the end point of the draw is the end of the waveform data;
						{
							__int64 nPts4Viewer = (m_nDrwEndSmpXTime - m_nDrwBgnSmpXTime);
							m_nDrwBgnSmpXTime = nSample - nPts4Viewer;
							if (m_nDrwBgnSmpXTime < 0) m_nDrwBgnSmpXTime = 0;
							if (m_nDrwBgnSmpXTime >= nSample) m_nDrwBgnSmpXTime = nSample - 1;
						}
						break;
					case SHOW_WAVE_POINT2MEDIAN:
						{
							//CDlgSetWavePt4CenterView dlgwcv;
							//dlgwcv.m_pMegDataxj = m_pMegData;
							//dlgwcv.m_pMegDraw = this;
							//if (IDOK == dlgwcv.DoModal()) {

							//}
						}
						break;
					default:
						::AfxMessageBox(_T("Set view position x (horizontal) error!"));
						return false;
				}
			}
	}
	return true;
	////check the samples;
	//if(this->m_fTimeScaleX < 0.5){
	//	if(IDYES == ::AfxMessageBox(_T("More than 2 points will be on one pixel, Woudl you like to set to 2?"), MB_YESNO)){
	//		this->m_fTimeScaleX =0.5;
	//	}
	//}

}

__int64 CAcqDraw07Process::setShowLatencyX(double fLatency)
{

	if (!this->updateMEGData()) return false;

	//limit the rectangle with offset;
	__int64 pt = this->m_nDrwBgnSmpXTime;
	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				CRect rt = this->m_rShowRect;
				rt.left += this->m_nColumnOffSetX;
				__int64 w = rt.Width() / m_fTimeScaleX;
				pt = m_pMegData->getPts4LatencyMs(fLatency);
				this->m_nDrwBgnSmpXTime = pt - w / 2;
			}
			//return true;
			break;
		case SHOW_MODE_COLUMN:
			{
				CRect rt = this->m_rShowRect;
				rt.left += this->m_nColumnOffSetX;
				__int64 w = rt.Width() / m_fTimeScaleX;
				pt = m_pMegData->getPts4LatencyMs(fLatency);
				this->m_nDrwBgnSmpXTime = pt - w / (2 * m_nDrawColumnNo);
			}
			break;//return true;
		case SHOW_MODE_OVLY_CLN:
			{
				CRect rt = this->m_rShowRect;
				rt.left += this->m_nColumnOffSetX;
				__int64 w = rt.Width() / m_fTimeScaleX;
				pt = m_pMegData->getPts4LatencyMs(fLatency);
				this->m_nDrwBgnSmpXTime = pt - w / (2 * m_nDrawColumnNo + 1);
			}
			break;
		default:
			ASSERT(false);
	}
	//CMDTrialxj *pTrial = m_pMegData->getCurrentTrialPt();
	__int64 sb, se;
	m_pMegData->getSelect(sb, se);
	__int64 sbe = (se - sb) / 2.0;
	if (sbe < 0) sbe = 0;
	m_pMegData->setSelect(pt + sbe, pt - sbe);



	return m_nDrwBgnSmpXTime;
}

int CAcqDraw07Process::isSelectLine(__int64 nPt, CRect r)
{
	if (!this->updateMEGData()) return false;

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			if (this->m_nSelectB >= this->m_nSelectE) {
				if (_abs64(nPt - this->m_nSelectE) <3) return true;
				else return false;
			} else {
				if ((nPt > m_nSelectB) && (nPt < m_nSelectE)) return true;
				else return false;
			}
			break;
		case SHOW_MODE_COLUMN:
			{
				r.left = 0;
				CRect rt = r;
				for (int i = 0; i < this->m_nDrawColumnNo; i++) {
					rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
					rt.right = rt.left + this->m_nColumnBlockW;
					int b = rt.left + (m_pMegData->m_nSelectPtB - this->m_nDrwBgnSmpXTime) / this->m_fTimeScaleX;
					int e = rt.left + (m_pMegData->m_nSelectPtE - this->m_nDrwBgnSmpXTime) / this->m_fTimeScaleX;
					if (this->m_nSelectB >= this->m_nSelectE) {
						if (_abs64(nPt - e) < 3) return true;
					} else {
						if ((nPt > b) && (nPt < e)) return true;
					}
				}
				return false;
			}
			break;//return true;
		case SHOW_MODE_OVLY_CLN:
			{
				int cw = r.Width() / (this->m_nDrawColumnNo + 1);//divid whole square with columns;
				int wn = cw - this->m_nColumnOffSetX - this->m_nEndOffX;//*this->m_nDrawColumnNo;
				CRect rt = r;
				for (int i = 0; i < this->m_nDrawColumnNo; i++) {
					rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + wn) + this->m_nColumnOffSetX;
					rt.right = rt.left + wn;
					int b = rt.left + (m_pMegData->m_nSelectPtB - this->m_nDrwBgnSmpXTime) / this->m_fTimeScaleX;
					int e = rt.left + (m_pMegData->m_nSelectPtE - this->m_nDrwBgnSmpXTime) / this->m_fTimeScaleX;
					if (this->m_nSelectB >= this->m_nSelectE) {
						if (_abs64(nPt - e) < 3) return true;
					} else {
						if ((nPt > b) && (nPt < e)) return true;
					}
				}
				return false;
			}
	}

	return false;
}

__int64 CAcqDraw07Process::getSampleID4Mouse(CDC *pDC, CPoint ptMouse, CRect r, int& nMode)
{

	if (!this->m_pMegData) return false;

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				CRect rt = r;
				rt.left += this->m_nColumnOffSetX;
				int x = ptMouse.x - rt.left;//(r.left + this->m_nColumnOffSetX);
				if (x < 0) x = 0;
				if (x > rt.right) x = rt.right - 1;
				__int64 dwSS = m_nDrwBgnSmpXTime + (x / m_fTimeScaleX);
				nMode = MOUSEPT2DATA_SELECT_LINE;
				return dwSS;
			}
			break;
		case SHOW_MODE_COLUMN:
			{
				if (!this->updateMEGData()) return false;
				// Here decide either selection or select channel;
				CRect rt = r;
				for (int i = 0; i < this->m_nDrawColumnNo; i++) {
					rt.left = r.left + this->m_nColumnOffSetX + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW);
					rt.right = rt.left + this->m_nColumnBlockW;
					if ((ptMouse.x > rt.left) && (ptMouse.x < rt.right)) {
						int x = ptMouse.x - rt.left;//(rt.left + this->m_nColumnOffSetX);//rt.left;//
						if (x < 0) x = 0;
						if (x > rt.right) x = rt.right - 1;
						__int64 dwSS = m_nDrwBgnSmpXTime + (x / m_fTimeScaleX);
						nMode = MOUSEPT2DATA_SELECT_LINE;
						return dwSS;
					}
				}
				//must not find in the selected area;
				CMeAcgChannelxj **ppMDCG = m_pMDTrial->getAllChannelPt();//m_ppMDChannelxj;
				//int nTotal = m_pMDTrial->getTotalChannel();
				const int nTotalChnl = this->m_pMDTrial->getTotalChannel();//getTotalChannel();
				const int nCrntChnl = this->m_pMDTrial->getCurntChnlIndx();
				int nTPC = this->m_pMDTrial->getTotalChannel();
				//const int nCrntChnlVc = nTPC + this->m_pMDTrial->getCurntChnlIndxVirt();
				int y0 = m_nColumnOffSetY;//-m_nViewWaveLengthizeChannelNameMax.cy/2;
				int x0 = r.left;//+ m_nColumnOffSetX-m_nViewWaveLengthizeChannelNameMax.cx;//m_nColumnOffSetX;
				int nDrawChnl = 0; //how many channel have been drawn in each column;
				int nDrawColumnN = 0;//how many column have been drawn
				//physc channel;
				for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
					//if(!ppMDCG[c]->m_bShow) continue;
					double* pData = this->m_pMegData->getMonitTrlChnlDataWave(c, true);
					if (!pData) continue;

					y0 += m_nColumnBlockH;
					if (((ptMouse.y - y0) <= m_nColumnBlockH) &&
						((ptMouse.x - x0) <= m_nColumnOffSetX)) {
						if (c <= nTPC) {
							//this->m_nCrntShowChnl = nDrawChnl;
							//this->m_nCrntChannel = c;
							m_pMDTrial->setCurrentChannel(c);
						} else {//must be virtual sensor;
							//m_pMDTrial->setCurntChnlIndxVirt(c-nTPC);//current channel is large than the number of physical channels
						}
						nMode = MOUSEPT2DATA_SELECT_CHNL;
						return c;
					}
					nDrawChnl++;
					if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
						nDrawColumnN++;
						nDrawChnl = 0;
						x0 = r.left + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
						x0 += (m_nColumnOffSetX);//-m_nViewWaveLengthizeChannelNameMax.cx);//this->m_nColumnOffSetX +  
						y0 = m_nColumnOffSetY;//-m_nViewWaveLengthizeChannelNameMax.cy/2;//set y to top;
					}
				}
				//draw virtual sensor;
			}
			break;//return true;
		case SHOW_MODE_OVLY_CLN:
			{
				//int cw = r.Width()/(this->m_nDrawColumnNo+1);//divid whole square with columns;
				//int wn = cw-this->m_nColumnOffSetX-this->m_nEndOffX;//*this->m_nDrawColumnNo;
				int n = this->m_nDrawColumnNo + 1;
				CRect rt = r;
				for (int i = 0; i < n; i++) {
					rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + this->m_nColumnBlockW) + this->m_nColumnOffSetX;
					rt.right = rt.left + this->m_nColumnBlockW;
					if ((ptMouse.x > rt.left) && (ptMouse.x < rt.right)) {
						int x = ptMouse.x - rt.left - this->m_nColumnOffSetX;
						if (x < 0) x = 0;
						if (x > rt.right) x = rt.right - 1;
						__int64 dwSS = m_nDrwBgnSmpXTime + (x / m_fTimeScaleX);
						return dwSS;
					}
				}
				return 0;
			}
	}
	return false;
}

__int64 CAcqDraw07Process::setMarkPt4Mouse(__int64 nMsPt, CRect r)
{

	//this function does not need data;

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				CRect rt = r;
				rt.left += this->m_nColumnOffSetX;
				int x = nMsPt - rt.left;//(r.left + this->m_nColumnOffSetX);
				if (x < 0) x = 0;
				if (x > rt.right) x = rt.right - 1;
				__int64 dwSS = m_nDrwBgnSmpXTime + (x / m_fTimeScaleX);
				return dwSS;
			}
			break;
		case SHOW_MODE_COLUMN:
			{
				//r.left = 0;
				CRect rt = r;
				for (int i = 0; i < this->m_nDrawColumnNo; i++) {
					rt.left = r.left + this->m_nColumnOffSetX + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW);
					rt.right = rt.left + this->m_nColumnBlockW;
					if ((nMsPt > rt.left) && (nMsPt < rt.right)) {
						int x = nMsPt - rt.left;//(rt.left + this->m_nColumnOffSetX);//rt.left;//
						if (x < 0) x = 0;
						if (x > rt.right) x = rt.right - 1;
						__int64 dwSS = m_nDrwBgnSmpXTime + (x / m_fTimeScaleX);
						return dwSS;
					}
				}
				return 0;
			}
			break;//return true;
		case SHOW_MODE_OVLY_CLN:
			{
				//int cw = r.Width()/(this->m_nDrawColumnNo+1);//divid whole square with columns;
				//int wn = cw-this->m_nColumnOffSetX-this->m_nEndOffX;//*this->m_nDrawColumnNo;
				int n = this->m_nDrawColumnNo + 1;
				CRect rt = r;
				for (int i = 0; i < n; i++) {
					rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + this->m_nColumnBlockW) + this->m_nColumnOffSetX;
					rt.right = rt.left + this->m_nColumnBlockW;
					if ((nMsPt > rt.left) && (nMsPt < rt.right)) {
						int x = nMsPt - rt.left - this->m_nColumnOffSetX;
						if (x < 0) x = 0;
						if (x > rt.right) x = rt.right - 1;
						__int64 dwSS = m_nDrwBgnSmpXTime + (x / m_fTimeScaleX);
						return dwSS;
					}
				}
				return 0;
			}
	}
	return 0;
}
