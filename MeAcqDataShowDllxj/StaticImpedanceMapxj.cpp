// StaticImpedanceMapxj.cpp : implementation file
//

#include "stdafx.h"
#include "StaticImpedanceMapxj.h"


// CStaticImpedanceMapxj

IMPLEMENT_DYNAMIC(CStaticImpedanceMapxj, CStaticImpedanceMap02Electrodes)

CStaticImpedanceMapxj::CStaticImpedanceMapxj()
{

}

CStaticImpedanceMapxj::~CStaticImpedanceMapxj()
{
	this->_cleanMemoDraw();
}


BEGIN_MESSAGE_MAP(CStaticImpedanceMapxj, CStaticImpedanceMap02Electrodes)
	ON_WM_PAINT()

END_MESSAGE_MAP()



int CStaticImpedanceMapxj::_cleanMemoDraw()
{
	if (this->m_pBitmapMemo) {
		delete this->m_pBitmapMemo;
		this->m_pBitmapMemo = NULL;
	}
	if (this->m_pDcMemo) {
		delete this->m_pDcMemo;
		this->m_pDcMemo = NULL;
	}

	return true;
}
void CStaticImpedanceMapxj::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	if (!this->updateMEGdata()) {
		dc.TextOutW(10, 10, _T("No MEG data"));
		return;
	}
	if (this->m_pMegDataxj->m_bUsingDataTmp) {
		dc.TextOutW(10, 10, _T("MEG/EEG data processing in progress..."));
		return;
	}

	if (!this->_prepareDrawMemoContourMap(&dc)) return;

	if (m_pDcMemo) {
		CRect r;
		this->GetClientRect(&r);
		dc.BitBlt(0, 0, r.Width(), r.Height(), m_pDcMemo, 0, 0, SRCCOPY);
	}


}

int CStaticImpedanceMapxj::_prepareDrawMemoContourMap(CDC *pDC)
{
	if ((!m_pMDTrial) || (!pDC)) {
		return false;
	}

	if (!this->checkProjectSns2DPlane(this->m_nCntmapChnlType, false)) return false;


	if ((!this->m_pBitmapMemo) || (!this->m_pDcMemo)) {
		this->_cleanMemoDraw();//clean any way;
		this->GetClientRect(&this->m_rMemo);
		int w = m_rMemo.Width();// - m_nCntMapBorder;
		int h = m_rMemo.Height();// - m_nCntMapBorder;

		this->m_pBitmapMemo = new CBitmap();
		ASSERT(this->m_pBitmapMemo);
		this->m_pBitmapMemo->CreateCompatibleBitmap(pDC, w, h);

		this->m_pDcMemo = new CDC();
		ASSERT(this->m_pDcMemo);
		this->m_pDcMemo->CreateCompatibleDC(pDC);
		this->m_pDcMemo->SelectObject(m_pBitmapMemo);
	}

	//set color;
	switch (this->m_nColorScale) {

		default:
			this->m_clBkgrnd = RGB(0, 0, 0);
			this->m_clFrgrnd = RGB(255, 255, 255);
			this->m_clTxt = RGB(255, 255, 255);
	}

	int nMemW = this->m_rMemo.Width();
	int nMemH = this->m_rMemo.Height();
	this->m_pDcMemo->FillSolidRect(0, 0, nMemW, nMemH, m_clBkgrnd);//must have

	double wd = nMemW - m_nCntMapBorder;
	double hd = nMemH - m_nCntMapBorder;
	double nsW = m_dataGridRect.m_rngSnsrLoc2D.xe - m_dataGridRect.m_rngSnsrLoc2D.xb;
	double nsH = m_dataGridRect.m_rngSnsrLoc2D.ye - m_dataGridRect.m_rngSnsrLoc2D.yb;

	m_dCntmap2DrawZoomX = wd / nsW;
	m_dCntmap2DrawZoomY = hd / nsH;


	this->drawContourMapWaveform(m_pDcMemo, m_nCntMapBorder / 2, m_nCntMapBorder / 2, nMemW, nMemH, m_bRadiology);


	//remove the point;
	this->drawSensors(m_pDcMemo, m_bRadiology);
	this->drawSensorsName(m_pDcMemo, m_bRadiology);
	this->drawSelectChnlName(m_pDcMemo);
	this->drawSelectLatencyPoint(m_pDcMemo);
	this->drawHeadShape(m_pDcMemo);

	return true;
	//if(!this->m_pMDTrial->isSnsr2dPlaneDone()){
	//	if(this->m_bMapFramSizAutoFit){
	//		this->m_pMDTrial->projectMegMeasureSns3Dto2Dstd(this->m_dRawSnsrLoc2MapFramScale,true);
	//	}else{
	//		this->m_pMDTrial->getMeasureCoilADimension();
	//		if(this->m_pMDTrial->projectMegMeasureSns3Dto2Dpro(this->m_pMegDataxj->m_nTotalChnlParam,m_pMegDataxj->m_pnGoodChnl4AllTrials)){
	//			this->m_pMDTrial->scanMegMeasureSns2Dsz(this->m_nMapFrameSize);
	//			return true;
	//		}
	//	}
	//}

}

int CStaticImpedanceMapxj::setupCmFont(void)
{
	CFontDialog fontDlg;
	fontDlg.m_cf.rgbColors = this->m_clTxt;
	fontDlg.m_cf.iPointSize = this->m_nCmFontSize;
	fontDlg.m_cf.lpLogFont = &this->m_cmLF;//this->m_nFontSize;

	//fontDlg.m_nViewWaveLengthzStyleName = "Arrial";
	if (IDOK != fontDlg.DoModal()) {
		return false;
	}

	if (this->m_cmFont) {
		delete this->m_cmFont;
		this->m_cmFont = NULL;
	}

	LOGFONT lf;
	fontDlg.GetCurrentFont(&lf);
	this->m_cmFont = new CFont();
	this->m_cmFont->CreateFontIndirect(&lf);

	//set color;
	this->m_clTxt = fontDlg.GetColor();
	this->m_nCmFontSize = fontDlg.GetSize();
	this->m_cmLF = lf;

	return true;
}
int CStaticImpedanceMapxj::updateMap4SelectNewData(void)
{
	//switch (this->m_nContourMapMod) {
	//	case CNTMAP_MOD_LINE:
	//		this->cnt04SnsrWtData2GridData();
	//		//this->cnt05SmoothGridData();
	//		break;
	//	case CNTMAP_MOD_FIELD:
	//		this->cnt04SnsrWtData2GridData();
	//		//this->cnt05SmoothGridData();
	//		break;
	//	default:
	//		//do nothing?
	//		break;
	//}

	return true;
}

int CStaticImpedanceMapxj::drawHeadShape(CDC* pDC)
{
	if (!m_bShowHeadShape) return true;
	if (NULL == m_dataGridRect.m_pSnsrLocIndx2D) {
		this->initMapShow();
		if (!this->m_dataGridRect.m_pSnsrLocIndx2D) {
			return false;
		}
	}
	int nMemW = this->m_rMemo.Width();
	int nMemH = this->m_rMemo.Height();

	try {
		CPen whitePen(PS_SOLID, 1, m_clFrgrnd);//0xFF000000);
		CPen *pOldPen = (CPen *)pDC->SelectObject(&whitePen);

		SPointImp** pp = this->m_dataGridRect.m_ppCntSnsrLocMtx; if (!pp) return false;//new SnsrLocIndImp[nChl];
		int xy0 = m_nCntMapBorder / 2, nW = this->m_dataGridRect.m_nW, nH = this->m_dataGridRect.m_nH;

		//1. head frame ;
		if (this->m_bNoseUp) {
			pDC->Arc(xy0 + pp[0][0].x*m_dCntmap2DrawZoomX, (xy0 + pp[0][0].y *m_dCntmap2DrawZoomY),
					 xy0 + pp[nW - 1][nH - 1].x*m_dCntmap2DrawZoomX, (xy0 + pp[nW - 1][nH - 1].y *m_dCntmap2DrawZoomY),
					 xy0 + pp[0][0].x*m_dCntmap2DrawZoomX, (xy0 + pp[0][0].y *m_dCntmap2DrawZoomY),
					 xy0 + pp[0][0].x*m_dCntmap2DrawZoomX, (xy0 + pp[0][0].y *m_dCntmap2DrawZoomY));

			//2. noise;
			int NsSzR = (nW + nH) / 16; if (NsSzR < 2) NsSzR = 2;
			int centX = (xy0 + pp[0][0].x*m_dCntmap2DrawZoomX + xy0 + pp[nW - 1][nH - 1].x*m_dCntmap2DrawZoomX) / 2.0;
			int centY = ((xy0 + pp[nW - 1][nH - 1].y *m_dCntmap2DrawZoomY));//nose up
			int centY2 = ((xy0 + pp[0][0].y *m_dCntmap2DrawZoomY));  //nose down;
			pDC->MoveTo(centX, centY2);
			pDC->AngleArc(centX, centY2, NsSzR, 0, 180);
			//pDC->MoveTo(centX,centY2);
			//pDC->AngleArc(centX,centY2,NsSzR,180,180);


			//3. left  ear;
			centX = xy0 + pp[0][0].x*m_dCntmap2DrawZoomX;//-NsSzR;
			centY = (((xy0 + pp[0][0].y*m_dCntmap2DrawZoomY)) + ((xy0 + pp[nW - 1][nH - 1].y*m_dCntmap2DrawZoomY))) / 2.0;
			pDC->MoveTo(centX, centY);
			pDC->AngleArc(centX, centY, NsSzR, 90, 180);

			//4. right  ear;
			centX = xy0 + pp[nW - 1][nH - 1].x*m_dCntmap2DrawZoomX;
			pDC->MoveTo(centX, centY);
			pDC->AngleArc(centX, centY, NsSzR, -90, 180);
		} else {
			pDC->Arc(xy0 + pp[0][0].x*m_dCntmap2DrawZoomX, nMemH - (xy0 + pp[0][0].y *m_dCntmap2DrawZoomY),
					 xy0 + pp[nW - 1][nH - 1].x*m_dCntmap2DrawZoomX, nMemH - (xy0 + pp[nW - 1][nH - 1].y *m_dCntmap2DrawZoomY),
					 xy0 + pp[0][0].x*m_dCntmap2DrawZoomX, nMemH - (xy0 + pp[0][0].y *m_dCntmap2DrawZoomY),
					 xy0 + pp[0][0].x*m_dCntmap2DrawZoomX, nMemH - (xy0 + pp[0][0].y *m_dCntmap2DrawZoomY));

			//2. noise;
			int NsSzR = (nW + nH) / 16; if (NsSzR < 2) NsSzR = 2;
			int centX = (xy0 + pp[0][0].x*m_dCntmap2DrawZoomX + xy0 + pp[nW - 1][nH - 1].x*m_dCntmap2DrawZoomX) / 2.0;
			int centY = (nMemH - (xy0 + pp[nW - 1][nH - 1].y *m_dCntmap2DrawZoomY));//nose up
			int centY2 = (nMemH - (xy0 + pp[0][0].y *m_dCntmap2DrawZoomY));  //nose down;
			//pDC->MoveTo(centX,centY);
			//pDC->AngleArc(centX,centY,NsSzR,0,180);
			pDC->MoveTo(centX, centY2);
			pDC->AngleArc(centX, centY2, NsSzR, 180, 180);


			//3. left  ear;
			centX = xy0 + pp[0][0].x*m_dCntmap2DrawZoomX;//-NsSzR;
			centY = ((nMemH - (xy0 + pp[0][0].y*m_dCntmap2DrawZoomY)) + (nMemH - (xy0 + pp[nW - 1][nH - 1].y*m_dCntmap2DrawZoomY))) / 2.0;
			pDC->MoveTo(centX, centY);
			pDC->AngleArc(centX, centY, NsSzR, 90, 180);

			//4. right  ear;
			centX = xy0 + pp[nW - 1][nH - 1].x*m_dCntmap2DrawZoomX;
			pDC->MoveTo(centX, centY);
			pDC->AngleArc(centX, centY, NsSzR, -90, 180);
		}

		m_pDcMemo->SelectObject(pOldPen);
	} catch (...) {
		::AfxMessageBox(_T("Draw sensor error !"));
	}

	return true;
}


int CStaticImpedanceMapxj::drawSelectLatencyPoint(CDC* pDC)
{
	if (!this->m_bShowTimeInfo) return false;
	if (!this->updateMEGdata()) return false;
	if (!this->m_pMegDataxj) return false;

	__int64 sb = 0, se = 0;
	this->m_pMegDataxj->getSelect(sb, se);

	CString sF;
	if (sb >= se) {//one line;
		//draw latency ;
		double time = this->m_pMegDataxj->getLatency4ptSecond(se);
		if (time < 1) {//smaller than 1 second;
			time *= 1000;//millisecond;
			sF.Format(_T("%0.1fms(%I64d)"), time, se);
		} else {
			sF.Format(_T("%0.1fs(%I64d)"), time, se);//1000
		}

	} else {
		double t1 = m_pMegDataxj->getLatency4ptSecond(sb);
		double t2 = m_pMegDataxj->getLatency4ptSecond(se);
		double time = t2 - t1;
		if (time < 1) {//smaller than 1 second;
			t1 *= 1000;//millisecond;
			t2 *= 1000;//millisecond;
			time = t2 - t1;//millisecond;
			sF.Format(_T("%0.1f->%0.1f=%0.1fms (%I64d->%I64d=%I64d)"), t1, t2, time, sb, se, (se - sb));
		} else {
			sF.Format(_T("%0.1f->%0.1f=%0.1fs(%I64d->%I64d=%I64d)"), t1, t2, time, sb, se, (se - sb));
			//sF.Format(_T("%0.1fs"),(time));//1000
		}

	}
	CSize size;
	::GetTextExtentPoint32(pDC->m_hDC, sF, sF.GetLength(), &size);

	int nOldBM = pDC->SetBkMode(TRANSPARENT);
	COLORREF oldCT = pDC->SetTextColor(this->m_clTxt);
	CFont* pOldFT = pDC->SelectObject(m_cmFont);

	pDC->TextOut(1, this->m_rMemo.Height() - size.cy, sF);

	pDC->SetTextColor(oldCT);
	pDC->SetBkMode(nOldBM);
	pDC->SelectObject(pOldFT);

	return true;
}




int CStaticImpedanceMapxj::setUpSensorNameFont(void)
{
	CFontDialog fontDlg;
	fontDlg.m_cf.rgbColors = this->m_clTxt;
	fontDlg.m_cf.iPointSize = this->m_nCmFontSize;
	fontDlg.m_cf.lpLogFont = &this->m_cmLF;

	//fontDlg.m_nViewWaveLengthzStyleName = "Arrial";
	if (IDOK != fontDlg.DoModal()) {
		return false;
	}

	if (this->m_cmFont) {
		delete this->m_cmFont;
		this->m_cmFont = NULL;
	}

	LOGFONT lf;
	fontDlg.GetCurrentFont(&lf);
	this->m_cmFont = new CFont();
	this->m_cmFont->CreateFontIndirect(&lf);

	//set color;
	this->m_clTxt = fontDlg.GetColor();
	this->m_nCmFontSize = fontDlg.GetSize();
	this->m_cmLF = lf;

	return true;
}


int CStaticImpedanceMapxj::drawFieldColorScale(CDC* pDC)
{
	if (!this->m_bShowFieldColorScale) return false;
	if (NULL == pDC) return false;
	if (!this->updateMEGdata()) return false;

	CRect ro;
	this->GetClientRect(&ro);

	CRect r;
	r.left = ro.right - m_nCntMapBorder / 4;
	r.right = ro.right;
	r.top = ro.top;
	r.bottom = ro.bottom;
	//check parameters;
	CMeAcgChannelxj **ppMDCG = m_pMDTrial->getAllChannelPt();
	if (!ppMDCG) return false;
	if ((r.Width() <= 4) || (r.Height() <= 4)) {
		return false;
	}

	//draw information;
	COLORREF oldColor = pDC->SetTextColor(m_clTxt);
	COLORREF oldBg = pDC->SetBkColor(m_clBkgrnd);
	CFont *pFontOld = pDC->SelectObject(this->m_cmFont);//

	RGBQUAD *pclp, *pcln;
	UINT uRange = 0;//this->m_uSpctmColorRange;
	switch (this->m_nColorScale) {
		//case CNTMAP_CLSC_BW:
		//case CNTMAP_CLSC_512:
		//	uRange = 511;
		//	pclp = this->m_i2c.m_rgbq512;//m_i2c512;
		//	pcln = this->m_i2c.m_rgbq512N;//m_i2c512N;
		//	break;
		default://CNTMAP_CLSC_768:
			uRange = 767;
			pclp = this->m_i2c.m_Color768SAMH;
			pcln = this->m_i2c.m_Color768SAML;
			break;
	}
	int nScale = 20;
	nScale += nScale % 2;        //make sure it even;
	if (nScale < 6) nScale = 6; //temp;
	double dScaleFactor = double(uRange - 1) / nScale;
	__int64 block = (r.Height() - m_nCntMapBorder) / (2 * nScale);
	int middle = r.Height() / 2.0;
	int iColor;
	for (__int64 i = -nScale; i < nScale; i++) {
		if (i <= 0) {
			int index = abs(i);
			iColor = index*dScaleFactor;// corresponding to maxium
			if (iColor < 0) iColor = 0;//
			else if (iColor >= uRange) iColor = uRange - 1;
			COLORREF color(RGB(pcln[iColor].rgbRed, pcln[iColor].rgbGreen, pcln[iColor].rgbBlue));
			pDC->FillSolidRect(r.left, middle + index*block, r.Width(), block, color);
		} else {
			int index = i;
			iColor = index*dScaleFactor;//(uRange/hscale)*(i-hscale);//(nScale-i);
			if (iColor < 0) iColor = 0;//
			else if (iColor >= uRange) iColor = uRange - 1;//
			COLORREF color(RGB(pclp[iColor].rgbRed, pclp[iColor].rgbGreen, pclp[iColor].rgbBlue));
			pDC->FillSolidRect(r.left, middle - index*block, r.Width(), block, color);
		}
	}

	pDC->SetBkColor(oldBg);	//this color changes with the fillFolidRect;
	pDC->SetBkColor(oldBg);
	pDC->SetTextColor(oldColor);
	pDC->SelectObject(pFontOld);

	return true;
	

}
