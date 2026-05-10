// StaticImpedanceMap.cpp : implementation file
//

#include "stdafx.h"
#include "StaticImpedanceMap.h"


// CStaticImpedanceMap

IMPLEMENT_DYNAMIC(CStaticImpedanceMap, CStatic)

CStaticImpedanceMap::CStaticImpedanceMap()
: m_nPadCntmap4Snsr(2)
, m_nContourMapMod(0) //CNTMAP_MOD_FIELD)
, m_nGridDataSmoothWndSz(10)
, m_dCntMapLineStep(10.0)
, m_nCntMapLineLevel(16)
, m_bCntMapInterpolation(true)
, m_bNoseUp(TRUE)
, m_bShowTimeInfo(true)
, m_ptMouseDown(0)
, m_nSensorWide(1)
, m_nWorkMode(CNTMAP_WORKMODE_VIEW)

, m_nSnsNameSpatialColor(0)
, m_nSnsNameLength(CMSNSNAME_RIGHT4)
, m_bShowFieldColorScale(true)
, m_bShowWaveForm(0)
, m_nMapFrameSize(100)
, m_bMapFramSizAutoFit(0)
, m_bAnimating(false)
, m_nAnimatSpeed(100)
, m_bShowHeadShape(true)
, m_nCntmapChnlType(CONTOURMAP_CHNL_TYPE_EEG_SNS)
, m_bEllipseClip(true)
, m_bcheckSearchRadius4Smooth(false)
, m_dSearchRadiusMini4Smooth(18.0)
, m_bWaveFromSensor(false)
, m_dZoomYamplitude(0.001)
, m_dZoomXtime(1.0)
, m_nSelectB(0)
, m_nSelectE(20)
, m_pDlgDevice(NULL)
, m_pViewer(NULL)
, m_nCheckProjectSns2DPlane(false)
{
	this->m_bShowSensor = true;
	this->m_bShowLabel = true;
	this->m_bRadiology = false;
	this->m_bAutoFit = true;
	this->m_dRawSnsrLoc2MapFramScale = 2;//3;//1;
	this->m_dCntmap2DrawZoomX = 1.0;
	this->m_dCntmap2DrawZoomY = 1.0;
	this->m_dGridDataView = 449;
	//this->m_dDataViewL = -449;
	this->m_nCntMapBorder = 120;

	this->m_nColorScale = 1;// CNTMAP_CLSC_512;//corresponding to the color scale;

 	this->m_pMegDataxj = NULL;
	this->m_pMDTrial = NULL;

	this->m_pDcMemo = NULL;
	this->m_pBitmapMemo = NULL;
	this->m_rMemo.SetRectEmpty();

	this->m_clBkgrnd = RGB(0, 0, 0);
	this->m_clFrgrnd = RGB(255, 255, 255);
	this->m_clTxt = RGB(255, 255, 255);

}

CStaticImpedanceMap::~CStaticImpedanceMap()
{
}


BEGIN_MESSAGE_MAP(CStaticImpedanceMap, CStatic)
END_MESSAGE_MAP()





int CStaticImpedanceMap::setMegData(CMeAcqDataxj* pMegData, CMeAcqTrialxj* pTrial)
{
	if (pMegData) {
		this->m_pMegDataxj = pMegData;
	}
	if (pTrial) {
		this->m_pMDTrial = pTrial;
	}

	return false;
}

int CStaticImpedanceMap::checkMEGdata(void)
{
	if (!this->updateMEGdata()) {
		::AfxMessageBox(_T("There is no MEG data!"));
		return false;
	}
	return true;
}


int CStaticImpedanceMap::isInsideEllipse(double ex, double ey, double w, double h, double px, double py)
{
	//Determine and normalize quadrant.
	double dx = fabs(ex - px);
	double dy = fabs(ey - py);

	//Shortcut
	if (dx > w / 2 || dy > h / 2) {
		return false;
	}

	//Calculate the semi-latus rectum of the ellipse at the given point
	double l = sqrt((double)((1 - ((dx*dx) / (w*w))) * (h*h)));

	return dy < l;

}


int CStaticImpedanceMap::updateMEGdata(void)
{
	if (!m_pMDTrial) {
		if (this->m_pMegDataxj) {
			this->m_pMDTrial = this->m_pMegDataxj->m_pTrialAcq;// getTrialxj();
			if (!this->m_pMDTrial) return false;
		}
	}

	return true;
}


int CStaticImpedanceMap::setSensorSize(int nSize)
{
	this->m_nSizeSensor = nSize;
	if (this->m_nSizeSensor < 1) {
		this->m_nSizeSensor = 1;
	}

	return m_nSizeSensor;
}


int CStaticImpedanceMap::checkProjectSns2DPlane(int nCntMpChnlType, BOOL bReCmpt)
{
	if (-1 == nCntMpChnlType) {
		nCntMpChnlType = m_nCntmapChnlType;
	}
	switch (nCntMpChnlType) {
		case CONTOURMAP_CHNL_TYPE_MEG_SNS:
			if ((bReCmpt) || (!this->m_pMDTrial->isMegSnsr2dPlaneDone())) {
				if (this->m_bMapFramSizAutoFit) {
					if (!this->m_pMDTrial->projectMegMeasureSns3Dto2Dstd(this->m_dRawSnsrLoc2MapFramScale, true)) return false;
				} else {
					if (this->m_pMDTrial->getMeasureMegCoilADimension() <= 0) return false;// getMegMeasureCoilADimension();
					if (this->m_pMDTrial->projectMegMeasureSns3Dto2Dpro(this->m_pMegDataxj->m_nTotalChnlParam, m_pMegDataxj->m_pnGoodChnl4AllTrials)) {
						this->m_pMDTrial->scanMegMeasureSns2Dsz(this->m_nMapFrameSize);
						m_nCheckProjectSns2DPlane = true;
					}
				}
			}
			break;
		case CONTOURMAP_CHNL_TYPE_EEG_SNS:
			if ((bReCmpt) || (!this->m_pMDTrial->isEegElectrod2dPlaneDone())) {//isEegSnsr2dPlaneDone()){
				if (this->m_bMapFramSizAutoFit) {
					if (!this->m_pMDTrial->projectEegMeasureElectrode3Dto2Dstd(this->m_dRawSnsrLoc2MapFramScale, true)) return false;
				} else {
					if (this->m_pMDTrial->getMeasureEegElctDimension() <= 0) {
						return false;
					}
					if (this->m_pMDTrial->projectEegMeasureSns3Dto2Dpro(this->m_pMegDataxj->m_nTotalChnlParam, m_pMegDataxj->m_pnGoodChnl4AllTrials)) {
						this->m_pMDTrial->scanEegMeasureSns2Dsz(this->m_nMapFrameSize);
						m_nCheckProjectSns2DPlane = true;
					}
				}
			}
			break;
		default:
			AfxMessageBox(_T("Contourmap Channel Type Error!?"));
			return false;
	}

	return true;
}




int CStaticImpedanceMap::initMapShow()
{
	if (!this->m_pMDTrial) {
		return false;
	}
	if (!this->cnt01Flatten3DSnsrLocTo2D(this->m_nCntmapChnlType)) {
		return false;
	}

	//by default the width and height of sensor in center meter is the width of the buffer;
	int nW = int((m_dataGridRect.m_rngSnsrLoc2D.xe - m_dataGridRect.m_rngSnsrLoc2D.xb)) + 2 * m_nPadCntmap4Snsr;
	int nH = int((m_dataGridRect.m_rngSnsrLoc2D.ye - m_dataGridRect.m_rngSnsrLoc2D.yb)) + 2 * m_nPadCntmap4Snsr;

	if (this->m_bAutoFit) {
		if (m_nCntMapLineLevel < 2) m_nCntMapLineLevel = 2;
		this->m_dCntMapLineStep = (this->m_dataGridRect.m_dGrdAbsMax - this->m_dGridDataView) / m_nCntMapLineLevel;
	}

	return true;
	//if (!this->cnt02MakeSnsrLocMatrix(nW, nH, m_nPadCntmap4Snsr)) {	//nW, nH
	//	return false;
	//}

	//if (!this->cnt03GetSnsrWt4GridMatrix(m_bCntMapInterpolation)) {
	//	return false;
	//}
	//if (!this->cnt04SnsrWtData2GridData()) {
	//	return false;
	//}
	//if(!this->cnt05SmoothGridData()){
	//	return false;
	//}


}


int CStaticImpedanceMap::cnt01Flatten3DSnsrLocTo2D(int nCntmapChnlType)
{
 
	if (!m_pMDTrial) {
		::AfxMessageBox(_T("There is no MEG data!"));
		return false;
	}

	if (!this->checkProjectSns2DPlane(nCntmapChnlType, !m_nCheckProjectSns2DPlane)) return false;


	const int nChl = this->m_pMDTrial->getTotalChannel();
	SnsrLocIndImp* pSLI = this->m_dataGridRect.checkInitSnsrLoc2D(nChl);
	if (!pSLI) return false;

	CMeAcgChannelxj **ppChl = this->m_pMDTrial->getAllChannelPt();
	double  f2DXmin = DBL_MAX, f2DXmax = DBL_MIN, f2DYmin = DBL_MAX, f2DYmax = DBL_MIN;
	bool bFirst = true;
	int nSelectChl = 0;
	for (int c = 0; c < nChl; c++) {//show measuring, good MEG sensors;
		if (!ppChl[c]) continue;
		if (!this->m_pMegDataxj->isGoodChnl4Alltrials(c)) continue; //exclude the bad channel;	

		//if(!this->m_pMegDataxj->isShowChnl4Alltrials(c)) continue;
		switch (nCntmapChnlType) {
			case CONTOURMAP_CHNL_TYPE_MEG_SNS:
				if (!ppChl[c]->isMEGMeasureChannel()) continue;
				pSLI[nSelectChl].x = ppChl[c]->m_dMegCntMap2Dx;//x2d; 
				pSLI[nSelectChl].y = ppChl[c]->m_dMegCntMap2Dy;//y2d;
				break;
			case CONTOURMAP_CHNL_TYPE_EEG_SNS:
				if (!ppChl[c]->isEEGMeasureChannel()) continue;
				pSLI[nSelectChl].x = ppChl[c]->m_dEegCntMap2Dx;//x2d; 
				pSLI[nSelectChl].y = ppChl[c]->m_dEegCntMap2Dy;//y2d;
				break;
			default:
				AfxMessageBox(_T("Contourmap Channel Type Error!?"));
				return false;
		}



		pSLI[nSelectChl].nChnlID = c;
		if (bFirst) {
			f2DXmin = pSLI[nSelectChl].x;
			f2DXmax = pSLI[nSelectChl].x;
			f2DYmin = pSLI[nSelectChl].y;
			f2DYmax = pSLI[nSelectChl].y;
			bFirst = false;
		} else {
			if (pSLI[nSelectChl].x < f2DXmin) f2DXmin = pSLI[nSelectChl].x;
			if (pSLI[nSelectChl].x > f2DXmax) f2DXmax = pSLI[nSelectChl].x;
			if (pSLI[nSelectChl].y < f2DYmin) f2DYmin = pSLI[nSelectChl].y;
			if (pSLI[nSelectChl].y > f2DYmax) f2DYmax = pSLI[nSelectChl].y;
		}
		nSelectChl++;
	}
	this->m_dataGridRect.m_nCntSnsr2DNumb = nSelectChl;
	this->m_dataGridRect.m_pSnsrLocIndx2D = pSLI;

	this->m_dataGridRect.m_rngSnsrLoc2D.xb = f2DXmin;
	this->m_dataGridRect.m_rngSnsrLoc2D.xe = f2DXmax;
	this->m_dataGridRect.m_rngSnsrLoc2D.yb = f2DYmin;
	this->m_dataGridRect.m_rngSnsrLoc2D.ye = f2DYmax;

	this->m_dataGridRect.m_dRawSnsLoc2CntMapZoom = 1 / this->m_dRawSnsrLoc2MapFramScale;

	//check size;
	int nW = f2DXmax - f2DXmin;
	int nH = f2DYmax - f2DYmin;
	if ((nW <= 0) || (nH <= 0)) {
		CString s;
		switch (nCntmapChnlType) {
			case CONTOURMAP_CHNL_TYPE_MEG_SNS:
				s.Format(_T("MEG sensor position error: WxH(%d x %d)"), nW, nH);
				break;
			case CONTOURMAP_CHNL_TYPE_EEG_SNS:
				s.Format(_T("EEG electrode position error: WxH(%d x %d), please setup the position correctly!"), nW, nH);
				break;
			default:
				return false;
		}
		AfxMessageBox(s);
		return false;
	}

	return true;
}


int CStaticImpedanceMap::cleanGridData()
{
	this->m_dataGridRect.cleanDataGridRect();
	this->m_dataGridRect.cleanSnsrLoc2D();

	return true;
}
