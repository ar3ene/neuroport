#include "stdafx.h"
#include "AcqDraw.h"


CAcqDraw::CAcqDraw()
	: m_uDisplayModeSpctm(SHOW_MODE_SPCT_CHNLONE)
 	, m_nOverlayType(SM_OVERLAY_ALLCHNLS)
	, m_nChnlGroup(SM_CHNL_GRP_ALL)
	, m_bFirstOverlapView(true)
	, m_bShowMarkLine(true)
	, m_bShowTrialInfo(true)
	, m_nScalNoteX(20)
	, m_nScaleNoteY(20)
	, m_bShowScaleNote(true)
	, m_nDrwEndSmpXTime(0)
	, m_bShowSelectTimeWndPeaks(true)
	, m_nDrwAbl2ViewSiz(0)
	, m_bFirstDrawAll(true)
	, m_nAcqRepeat4Draw(0)
	, m_nAcqPrcsPt(0)
	, m_nAcqDrawPt(0)
	, m_nAcqDrawMode(ACQDRAW_MODE_FAST)
	, m_bDrawFast4DenseSample(true)
	, m_bShowOverlayName(true)
	, m_bShowOverlayValue(false)
{
	this->m_nDrwBgnSmpXTime = 0;
	for (int i = 0; i < SHOW_COLUMN_MAX; i++) {
		m_nAcqDrawXold[i] = 0;
		m_nAcqDrawXnew[i] = 0;
	}
	m_nChnlOld = 0;
	m_pXyOld = NULL;
	//m_bHasOldDraw = true;
	m_szColumnValue.cx = DRAW_VALUE_SIZEX_MIN;
	m_szColumnValue.cy = 6;

	this->m_fTimeScaleX = 0.5;

	this->m_nBaseLineY = 300;
	this->m_nColumnOffSetX = 40;
	this->m_nColumnOffSetY = 20;

	this->m_nEndOffX = 6;
	this->m_nEndOffY = 20;
	this->m_nGridLineSmall = 20;
	this->m_nGridLineLarge = 100;
	this->m_nSelectB = m_nColumnOffSetX +1;
	this->m_nSelectE = m_nColumnOffSetX +1;
	this->m_bDrawTimeDmnScaleBarX = false;
	this->m_bDrawTimeDmnScaleBarY = false;
	this->m_bDrawBaseLine = true;
	this->m_bShowColumnChnlName = true;
	this->m_bShowColumnValue = true;

	//this->m_pAryMeDataSet = NULL;
	this->m_pMegData = NULL;
	this->m_pMDTrial = NULL;

	this->m_bAutoFitView = true;
	this->m_uDisplayMode = SHOW_MODE_COLUMN;

	this->m_nTotalShowChnl = 0;
	this->m_nCrntShowChnl = 0;

	this->m_penWvFmSlct.CreatePen(PS_SOLID, 1, RGB(255, 65, 0));
	this->m_penWvFmGood.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	this->m_penWvFmBad.CreatePen(PS_SOLID, 1, RGB(199, 21, 133));	 // medium violet red

	this->m_penBsln.CreatePen(PS_SOLID, 1, RGB(255, 125, 44));
	this->m_penGridLineLarge.CreatePen(PS_SOLID, 1, RGB(40, 116, 248));
	this->m_penGridLineSmall.CreatePen(PS_DOT, 1, RGB(80, 116, 248));
	this->m_penSelectLine.CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	this->m_penXYbar.CreatePen(PS_SOLID, 1, RGB(255, 20, 20));

	this->m_cBackGround = RGB(255, 255, 255);
	this->m_cText = RGB(0, 0, 0);
	this->m_cTextBk = RGB(255, 255, 255);
	this->m_fontTxt.CreatePointFont(100, _T("Arial"));

	this->m_bDrawBaseLine = true;
	this->m_bShowColumnChnlName = true;
	this->m_nDrawColumnOffY = 30;
	this->m_nDrawColumnNo = 3;

	this->m_penScaleNote.CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
}


CAcqDraw::~CAcqDraw()
{
}

int CAcqDraw::setNewChannelName(CString *pName)
{
	return true;
}

int CAcqDraw::getCurrentDrawChannelNo()
{
	/*
	int drawC = 0;
	for (int c=0;c< nChannel;c++) {//draw all channels;
	if(this->m_nViewWaveLengthhowGroup.getChannelFlag(c)) drawC++;
	}

	return drawC;
	*/
	if (!m_pMDTrial) return 0;
	int nTotalChannel = m_pMDTrial->m_nTotalChannel;
	if (nTotalChannel <= 0) return 0;
	CMeAcgChannelxj **ppMDCG = m_pMDTrial->m_ppMDChannelxj;
	if (!ppMDCG) return 0;

	int drawC = 0;
	for (int c = 0; c< nTotalChannel; c++) {//draw all channels;
		if (!ppMDCG[c]) continue;
		if (this->m_pMegData->isShowChnl4Alltrials(c)) drawC++;
	}

	return drawC;
}

int CAcqDraw::showChannel(CString sChanlName)
{
	if (!this->updateMEGData()) return false;
	CMeAcgChannelxj **ppMDCG = m_pMDTrial->getAllChannelPt();
	if (!ppMDCG) return false;
	const int nChannel = m_pMDTrial->getTotalChannel();
	int nDrawChnl = 0;
	for (int c = 0; c< nChannel; c++) {//draw all channels;
		if (!this->m_pMegData->isShowChnl4Alltrials(c)) continue;
		if (!this->m_pMegData->isGoodChnl4Alltrials(c)) continue;

		if (0 == sChanlName.Compare(ppMDCG[c]->m_sNameShow)) {
			this->m_nCrntShowChnl = nDrawChnl;
			m_pMDTrial->m_nCurntChannel = c;
			m_pMegData->setShowChnl4Alltrials(c, true);//ppMDCG[c]->m_bShow = true;;
		}
		nDrawChnl++;
	}

	return true;

	/*
	if(!this->m_psChanName) return false;
	if(!m_pMDTrial) return false;
	for(int i=0; i < this->m_nTotalChannel;i++){
	if(0 == sChanlName.Compare(m_psChanName[i])){
	this->m_nCrntChannel = i;
	m_pMDTrial->m_nCurntChannel = i;
	this->m_nViewWaveLengthhowGroup.setChannelFlag(i,true);
	}
	}
	*/
}

int CAcqDraw::setupFont(void)
{
	LOGFONT lfOd;
	m_fontTxt.GetLogFont(&lfOd);//

	CFontDialog fontDlg(&lfOd);
	fontDlg.m_cf.rgbColors = this->m_cText;
	//fontDlg.m_cf.iPointSize = lfOd.this->m_nFontSize;
	//fontDlg.m_cf.lpLogFont = &lfOd;//this->m_nFontSize;

	//fontDlg.m_nViewWaveLengthzStyleName = "Arrial";
	if (IDOK != fontDlg.DoModal()) {
		return false;
	}

	//if(this->m_pFontText){
	//	delete this->m_pFontText;
	//	this->m_pFontText = NULL;
	//}

	LOGFONT lf;
	memset(&lf, 0, sizeof(LOGFONT));
	fontDlg.GetCurrentFont(&lf);
	m_fontTxt.DeleteObject();
	m_fontTxt.CreateFontIndirectW(&lf);
	//this->m_pFontText = new CFont();
	//this->m_pFontText->CreateFontIndirect(&lf);

	//set color;
	this->m_cText = fontDlg.GetColor();
	//this->m_nFontSize = fontDlg.GetSize();
	//this->m_lf = lf;
}

int CAcqDraw::setDrawMEGData(CMeAcqDataxj* pAryMeds)
{
	this->m_pMegData = pAryMeds;
	return this->updateMEGData();
}

int CAcqDraw::updateMEGData(void)
{

	if (!this->m_pMDTrial) {
 		if (this->m_pMegData) {
			this->m_pMDTrial = this->m_pMegData->m_pTrialAcq;// getTrialxj();
		}
	}
	if (!m_pMDTrial) return false;

	return true;
}

int CAcqDraw::getDisplayColumn(void)
{
	return m_nDrawColumnNo;
	//switch(this->m_uDisplayMode){
	//case SHOW_MODE_OVERLAY:
	//	return this->m_nOverlayType+1;
	//		break;
	//default:
	//}
}

int CAcqDraw::setDisplayColumn(int nClmn)
{
	if (nClmn < 1) nClmn = 1;
	if (nClmn > SM_COLUMN_NUM_MAX) nClmn = SM_COLUMN_NUM_MAX;
	return this->m_nDrawColumnNo = nClmn;
	//switch(this->m_uDisplayMode){
	//case SHOW_MODE_OVERLAY:
	//	if(nClmn < 1) nClmn = 1;
	//	if(nClmn > 3) nClmn = 3;
	//	return this->m_nOverlayType = nClmn-1;
	//	break;
	//default:
	//	if(nClmn < 1) nClmn = 1;
	//	if(nClmn > 6) nClmn = 6;
	//	return this->m_nDrawColumnNo = nClmn;
	//}
}
int CAcqDraw::getOverlayType(void)
{
	return this->m_nOverlayType;
}

int CAcqDraw::setOverlayType(int nOverlayType)
{
	if (nOverlayType < SM_OVERLAY_ALLCHNLS) nOverlayType = SM_OVERLAY_ALLCHNLS;
	if (nOverlayType > SM_OVERLAY_LFTRITFRNTBCK) nOverlayType = SM_OVERLAY_LFTRITFRNTBCK;
	this->m_nOverlayType = nOverlayType;

	return this->m_nOverlayType;
}

int CAcqDraw::setDisplayMode(UINT uMode)
{

	switch (uMode) {
		case SHOW_MODE_OVERLAY:
			this->m_uDisplayMode = uMode;
			return true;
		case SHOW_MODE_COLUMN:
			this->m_uDisplayMode = uMode;
			return true;
		case SHOW_MODE_OVLY_CLN:
			this->m_uDisplayMode = uMode;
			return true;
		default:
			::AfxMessageBox(_T("Set wrong display mode!"));
	}
	return false;
}

__int64 CAcqDraw::addDrawBeginSampleIDXTime(__int64 id)
{
	if (!this->updateMEGData()) return false;

	__int64 ad = (id / this->m_fTimeScaleX);
	if (ad == 0) {
		if (id > 0) ad = 1;
		else if (id < 0) ad = -1;
	}
	__int64 n = m_nDrwBgnSmpXTime + ad;
	/*
	if(n < 1){
	TRACE(_T("%d \n"), n);
	}
	*/
	__int64 sample = this->m_pMegData->getTotalSample();//alway double
	if (n >= sample) this->m_nDrwBgnSmpXTime = sample - 1;
	else if (n < 0) this->m_nDrwBgnSmpXTime = 0;
	else this->m_nDrwBgnSmpXTime = n;


	return m_nDrwBgnSmpXTime;
}

int CAcqDraw::getDrawBeginSampleIDX()
{
	return this->m_nDrwBgnSmpXTime;
}

int CAcqDraw::setDrawBeginSampleIDX(__int64 id)
{
	if (!this->updateMEGData()) return false;

	this->m_nDrwBgnSmpXTime = id;

	if (this->m_nDrwBgnSmpXTime < 0) this->m_nDrwBgnSmpXTime = 0;

	int ts = this->m_pMegData->getTotalSample();
	if (this->m_nDrwBgnSmpXTime >= ts) this->m_nDrwBgnSmpXTime = ts - 1;

	return m_nDrwBgnSmpXTime;
}

__int64 CAcqDraw::addBaseLineY(__int64 nNewY)
{
	this->m_nBaseLineY += nNewY;

	return this->m_nBaseLineY;
}


COLORREF CAcqDraw::colorHalf(const COLORREF color)
{
	COLORREF newC;
	int r = GetRValue(color) / 2.0;
	int g = GetGValue(color) / 2.0;
	int b = GetBValue(color) / 2.0;

	return RGB(r, g, b);
}

COLORREF CAcqDraw::colorHalfS(const COLORREF color)
{
	COLORREF newC;
	int r = GetRValue(color);
	if (r < 65) {
		r = 255 - r;
	} else {
		r = r - 65;
	}
	CORRECTRGB(r);

	int g = GetGValue(color) / 2.0;
	if (g < 65) {
		g = 255 - g;
	} else {
		g = g - 65;
	}
	CORRECTRGB(g);


	int b = GetBValue(color) / 2.0;
	if (b < 65) {
		b = 255 - b;
	} else {
		b = b - 65;
	}
	CORRECTRGB(b);

	return RGB(r, g, b);
}

int CAcqDraw::halfPenColor(CPen& pen, CPen& hP)
{
	LOGPEN* logpen=NULL;
	pen.GetLogPen(logpen);

	LOGPEN lpn = *logpen;

	COLORREF colorT = logpen->lopnColor;
	lpn.lopnColor = this->colorHalfS(colorT);

	hP.DeleteObject();
	hP.CreatePenIndirect(&lpn);

	return true;
}


int CAcqDraw::checkInitColumn4Chnl(int nChnl)
{
	m_nDrawColumnNo = nChnl / DEFAULT_CHNL4COLUMN;
	if (m_nDrawColumnNo < SHOW_COLUMN_MIN) m_nDrawColumnNo = SHOW_COLUMN_MIN;
	if (m_nDrawColumnNo > SHOW_COLUMN_MAX) m_nDrawColumnNo = SHOW_COLUMN_MAX;

	return m_nDrawColumnNo;
}

int CAcqDraw::setChannelNameOffSet(CDC* pDC, CRect r)
{
	if ((!pDC) || (!updateMEGData())) return false;
	if (!m_pMegData) return false;

	//adjust offset;
	SIZE size, sizeMax;
	CMeAcgChannelxj** ppC = m_pMDTrial->getAllChannelPt(); if (!ppC) return false;
	int nTc = m_pMDTrial->getTotalChannel();
	int n1 = 0;
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//
	for (int c = 0; c < nTc; c++) {
		if (!ppC[c])continue;
		if (!m_pMegData->isShowChnl4Alltrials(c)) continue; 

		if (0 == n1) {
			sizeMax = size = pDC->GetTextExtent(ppC[c]->m_sNameShow);  
		} else {
			 size = pDC->GetTextExtent(ppC[c]->m_sNameShow);  
			 if (size.cx > sizeMax.cx) sizeMax.cx = size.cx;
 		}
		n1++;
 	}
	pDC->SelectObject(pFontOld);
	TRACE("AcqDraw offsetx:%I64d %d \n", m_nColumnOffSetX, size.cx);


	m_szColumnChnlName = sizeMax;
	m_nColumnOffSetX = sizeMax.cx + 3;
	m_nColumnOffSetY = sizeMax.cy;//

	return true;
	
	/*
	CString typicalName = m_pMegData->getLongestChannelName();//"ABC123";
	typicalName.MakeUpper();
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//
	size = pDC->GetTextExtent(typicalName); //GetOutputTextExtent
	pDC->SelectObject(pFontOld);

	//::GetTextExtentPoint32(pDC->m_hDC, typicalName, typicalName.GetLength(), &size);
	//if (size.cx > r.Width() / 4) size.cx = r.Width() / 4;
	//if (size.cx < 8) size.cx = 8;
	TRACE("AcqDraw offsetx:%I64d %d \n", m_nColumnOffSetX, size.cx);

	m_szColumnChnlName = size;
	m_nColumnOffSetX = size.cx;//+3;
	m_nColumnOffSetY = size.cy;//

	return true;	
	
	*/

}

int CAcqDraw::setDataValueLength(CDC* pDC, CRect r)
{
	if ((!pDC) || (!updateMEGData())) return false;
	if (!m_pMegData) return false;

	//adjust offset;
	SIZE size, sizeMax;
	const int nTotalChnl = m_pMDTrial->getTotalChannel();

	int n1 = 0;
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//
	CString sv;
	for (int c = 0; c< nTotalChnl; c++) {//draw all channels;
		if (!this->m_pMegData->getChnlShow_PhycVirt(c)) continue;//getChnlName_PhycVirt(c,true);
		sv = this->m_pMegData->getSelectDataValueUnitMonit(c, -1, -1, m_bShowSelectTimeWndPeaks);


		if (0 == n1) {
			sizeMax = size = pDC->GetTextExtent(sv);
		} else {
			size = pDC->GetTextExtent(sv);
			 if (size.cx > sizeMax.cx) sizeMax.cx = size.cx;
 		}
		n1++;
 	}
	pDC->SelectObject(pFontOld);
	//TRACE("AcqDraw offsetx:%I64d %d \n", m_nColumnOffSetX, size.cx);


	m_szColumnValue = sizeMax;
	m_szColumnValue.cx += DRAW_VALUE_SPACE_MIN;
 
	return true;
 

}

int CAcqDraw::checkDrawParam4SmpRateViewRect(double dSr, CRect r)
{
	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY://1 column;
			{

			}
			break;
		case SHOW_MODE_COLUMN: //1-7 columns;
			{

			}
			break;
		case SHOW_MODE_OVLY_CLN:
			{

			}
			break;
		default:
			ASSERT(false);

	}

	return true;
}

int CAcqDraw::acqReady4draw()
{
	 m_nDrwBgnSmpXTime = 0;
 	 m_nAcqRepeat4Draw =0; //data acqusition points ( should > 0, < maximum)
	m_nAcqPrcsPt = 0; //data acqusition points ( should > 0, < maximum)
	m_nAcqDrawPt = 0; //data acqusition points ( should > 0, < maximum)
	for (int i = 0; i < SHOW_COLUMN_MAX; i++) {
		m_nAcqDrawXold[i] = 0;
		m_nAcqDrawXnew[i] = 0;
	}
	
	if (m_pXyOld) {
		for (int c = 0; c < m_nChnlOld; c++) {
			m_pXyOld[c].reset();  
		}
	}

	return true;
}

int CAcqDraw::acqResetDrawPts(int nX, int bOffset, CRect r)
{

	if (m_nDrawColumnNo >= SHOW_COLUMN_MAX)m_nDrawColumnNo = SHOW_COLUMN_MAX - 1;

	for (int nClm = 0; nClm <= m_nDrawColumnNo; nClm++) {
		if (bOffset) {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm] = r.left + m_nColumnOffSetX + (m_nColumnBlockW + m_nColumnOffSetX + m_nEndOffX)*nClm;
			//TRACE(_T("acq draw end:%d clmn:%d  x:%d \n"), bEndDraw, nClm, m_nAcqDrawXold[nClm]);
		} else {
			m_nAcqDrawXold[nClm] = m_nAcqDrawXnew[nClm] = 0;
			//TRACE(_T("acq draw reset:%d clmn:%d  x:%d \n"),bReachEnd, nClm, m_nAcqDrawXold[nClm]);
		}
	}
	if (m_pXyOld) {
		for (int c = 0; c < m_nChnlOld; c++) {
			m_pXyOld[c].reset();
		}
	}
	return true;
}

int CAcqDraw::acqEnDdraw()
{
	m_pMegData = NULL;
	m_pMDTrial = NULL;

	acqReady4draw();
 
	return true;
}