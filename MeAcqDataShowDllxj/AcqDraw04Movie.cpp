#include "stdafx.h"
#include "AcqDraw04Movie.h"


CAcqDraw04Movie::CAcqDraw04Movie()
{
	this->m_dwMoviePt = 0;
	this->m_pfMovieBufferTemp = NULL;

}


CAcqDraw04Movie::~CAcqDraw04Movie()
{
	if (this->m_pfMovieBufferTemp) {
		delete[]this->m_pfMovieBufferTemp;
		this->m_pfMovieBufferTemp = NULL;
	}
}

DWORD CAcqDraw04Movie::drawWaveFormMovie(CDC *pDC, CRect r)
{
	//check parameters;
	if (NULL == pDC) return 0;
	if (!this->updateMEGData()) return false;

	const int nTotalChnl = m_pMegData->getTotalChannel(); if (nTotalChnl <= 0) return false;// goto ErrorOut;
	const __int64 dwMaxSample = m_pMegData->getTotalSample(); if (dwMaxSample <= 0) return false;// goto ErrorOut;
	CMeAcgChannelxj **ppMDCG = m_pMDTrial->getAllChannelPt(); 	 if (!ppMDCG) return false;// goto ErrorOut;
	if (!this->_calculateColumnBlockH(pDC, r)) return false;// goto ErrorOut;

	//draw information;
	CPen *pOldPen = pDC->SelectObject(&this->m_penWvFmGood);
	__int64 y0 = m_nColumnOffSetY;
	__int64 x0 = r.left + m_nColumnOffSetX;
	__int64 x = x0 + m_dwMoviePt*this->m_fTimeScaleX;
	if (x >= (x0 + m_nColumnBlockW)) {//should return
		this->m_nDrwBgnSmpXTime += (m_nColumnBlockW / this->m_fTimeScaleX);
		if (this->m_nDrwBgnSmpXTime >= dwMaxSample) {
			m_nDrwBgnSmpXTime = 0;
		}
		this->m_dwMoviePt = 0;
		//for sign
		this->_drawColumnChannelName(pDC, r);
		this->_drawColumnDataValues(pDC, r);
	}
	//for signe;
	CRect rt;
	rt = r;
	this->_drawColumnChannelBaseLine(pDC, r);
	for (int i = 0; i < this->m_nDrawColumnNo; i++) {
		rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
		rt.right = rt.left + this->m_nColumnBlockW;
		ASSERT(rt.Width() == m_nColumnBlockW);
		this->drawGridLines(pDC, rt);
		this->drawMarksLine(pDC, rt);
	}


	//*********
	__int64 ds = this->m_nDrwBgnSmpXTime + m_dwMoviePt;
	if (ds >= ppMDCG[0]->getTotalSample()) {//maximum;
		m_nDrwBgnSmpXTime = 0;
		ds = this->m_nDrwBgnSmpXTime + m_dwMoviePt;
	}

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_COLUMN:
			{

				__int64 nDrawChnl = 0;   //how many channel have been drawn in each column;
				__int64 nDrawColumnN = 0;//how many column have been drawn
				pDC->FillSolidRect(x + 1, r.top, 2, r.bottom, RGB(255, 255, 255));
				for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
					if (!this->m_pMegData->isShowChnl4Alltrials(c)) continue;
					if (!this->m_pMegData->isGoodChnl4Alltrials(c)) continue;


					double *pData = ppMDCG[c]->getDataWave();//m_pData;
					if (!pData) continue;
					int Temp1 = m_pfMovieBufferTemp[c];///m_nZoomY;
					int Temp2 = pData[ds] * m_pMegData->getShowZoomChnlMonit(c);//ppMDCG[c]->m_fShowGain;
					x = x0 + m_dwMoviePt*this->m_fTimeScaleX;
					y0 += m_nColumnBlockH;
					pDC->MoveTo(x, y0 - Temp1);
					pDC->LineTo(x + 1, y0 - Temp2);
					m_pfMovieBufferTemp[c] = Temp2;//keep the new one;

					nDrawChnl++;
					if (nDrawChnl >= m_nColumnBlockC) {//check if one column is full;
						nDrawColumnN++;
						nDrawChnl = 0;
						x0 = r.left + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nDrawColumnN;//move to next column;
						x0 += this->m_nColumnOffSetX;//this->m_nColumnOffSetX +  
						y0 = m_nColumnOffSetY;//set y to top;
						int nx = x0 + m_dwMoviePt*this->m_fTimeScaleX;
						pDC->FillSolidRect(nx + 1, r.top, 2, r.bottom, RGB(255, 255, 255));
					}
				}
				m_dwMoviePt++;
			}
			break;//return true;
	}

	pDC->SelectObject(pOldPen);

	return ds;

ErrorOut:
	::AfxMessageBox(_T("Drawing parameter error!"));
	return false;
}

int CAcqDraw04Movie::initWaveFormMovie(CDC *pDC, CRect r)
{
	if (!this->updateMEGData()) return false;

	const int nTotalChnl = m_pMDTrial->getTotalChannel();
	if (!this->_calculateColumnBlockH(pDC, r)) {
		return false;
	}
	if (this->m_pfMovieBufferTemp) {
		delete[]this->m_pfMovieBufferTemp;
		this->m_pfMovieBufferTemp = NULL;
	}
	this->m_pfMovieBufferTemp = new float[nTotalChnl];
	ASSERT(this->m_pfMovieBufferTemp);
	for (int i = 0; i< nTotalChnl; i++) {
		this->m_pfMovieBufferTemp[i] = 0;
	}
	this->m_dwMoviePt = 0;

	return true;
}
