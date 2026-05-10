#include "stdafx.h"
#include "MeAcqData08Show.h"


CMeAcqData08Show::CMeAcqData08Show()
{
}


CMeAcqData08Show::~CMeAcqData08Show()
{
}

int CMeAcqData08Show::setShowGroup4WordTrial(CString sMW, int nTrial, bool bAll)
{
	if (!this->m_ppTrialRecord) return false;
	if (nTrial == -1) {
		nTrial = this->m_nCurntTrial;
	}
	if (nTrial < 0) return false;
	if (nTrial >= this->m_nTotalTrial) return false;
	return this->setShowGroup4Word(sMW);
	//if(bAll){
	//	for(int t=0; t < this->m_nTotalTrial; t++){
	//		if(NULL == this->getTrialRecord(t)) continue;
	//		this->setShowGroup4Word(sMW);
	//	}
	//}else{
	//	if(nTrial == -1){
	//		nTrial = this->m_nCurntTrial;
	//	}
	//	if(nTrial < 0) return false;
	//	if(nTrial >= this->m_nTotalTrial) return false;
	//	this->setShowGroup4Word(sMW);
	//	//if(!this->m_ppTrialRecord[nTrial]) return false;
	//	//return this->m_ppTrialRecord[nTrial]->setShowGroup4Word(sMW);
	//}
	//return false;
}

int CMeAcqData08Show::setShowGroup4WordEeg(CString sMW, int nID)
{
	CMeAcqTrialxj* pTrl = this->getTrialRecord(); if (!pTrl) return false;
	this->checkInitChnlParam(pTrl);

	//only show MEG measuring good sensor;
	for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
		if (!pTrl->m_ppMDChannelxj[c]) continue;

		switch (nID) {
			case SHOW_EEG_ID_ALL:
				if (pTrl->m_ppMDChannelxj[c]->isEEGChannel()) {
					this->setShowChnl4Alltrials(c, true);
				} else {
					this->setShowChnl4Alltrials(c, false);
				}
				break;
			case SHOW_EEG_ID_SNS:
				if (pTrl->m_ppMDChannelxj[c]->isEEGMeasureChannel()) {
					this->setShowChnl4Alltrials(c, true);
				} else {
					this->setShowChnl4Alltrials(c, false);
				}
				break;
			case SHOW_EEG_ID_REF:
				if (pTrl->m_ppMDChannelxj[c]->isEEGReferenceChannel()) {
					this->setShowChnl4Alltrials(c, true);
				} else {
					this->setShowChnl4Alltrials(c, false);
				}
				break;
			case SHOW_EEG_ID_EKG:
				if (pTrl->m_ppMDChannelxj[c]->isEKGChannel()) {
					this->setShowChnl4Alltrials(c, true);
				} else {
					this->setShowChnl4Alltrials(c, false);
				}
				break;
			case SHOW_EEG_ID_iEEG:
				if (pTrl->m_ppMDChannelxj[c]->isIeegChannel()) {
					this->setShowChnl4Alltrials(c, true);
				} else {
					this->setShowChnl4Alltrials(c, false);
				}
				break;
			case SHOW_EEG_ID_SEEG:
				if (pTrl->m_ppMDChannelxj[c]->isSeegChannel()) {
					this->setShowChnl4Alltrials(c, true);
				} else {
					this->setShowChnl4Alltrials(c, false);
				}
				break;
			default:
				this->setShowChnl4Alltrials(c, true);

		}

	}

	return true;
}

CString CMeAcqData08Show::getLongestChannelName()
{
	if (this->m_nTotalTrial <= 0) return _T("Non");
	CMeAcqTrialxj *pCT = this->m_ppTrialRecord[this->m_nCurntTrial];//current trial;
	if (!pCT) return _T("Non");
	int cn = pCT->m_nTotalChannel;
	CString s = _T("Non");
	int nOld = s.GetLength();
	for (int c = 0; c < cn; c++) {
		if (!pCT->m_ppMDChannelxj[c])continue;
		if (!this->isShowChnl4Alltrials(c)) continue;//pCT->m_ppMDChannelxj[c]->m_bShow) continue;
		//if (pCT->m_ppMDChannelxj[c]->getSensorTypeName().GetLength() > nOld) {
		if (pCT->m_ppMDChannelxj[c]->m_sNameShow.GetLength() > nOld) {	
			s = pCT->m_ppMDChannelxj[c]->getSensorTypeName();
		}
	}
	return s;
}

//CMeAcqTrialxj* CMeAcqData08Show::getCurrentTrialRecord()
//{
//	if (this->m_nTotalTrial <= 0) return NULL;
//	if (!this->m_ppTrialRecord) return NULL;
//	return this->m_ppTrialRecord[this->m_nCurntTrial];//current trial;
//}


int CMeAcqData08Show::viewerAdd(CWnd* pViewer)
{
	//no add repeat
	int s = this->m_paViewers.GetSize();
	for (int i = 0; i < s; i++) {
		CWnd* pOld = (CWnd*)this->m_paViewers.GetAt(i);
		if (pOld) {
			if (pViewer == pOld) return 0;//alread have;
		}
	}

	this->m_paViewers.Add(pViewer);

	return s + 1;
}

int CMeAcqData08Show::viewerRemove(CWnd* pViewer, bool bAll)
{
	if (bAll) {
		this->m_paViewers.RemoveAll();
		return 0;
	} else {
		//no add repeat
		int s = this->m_paViewers.GetSize();//.GetSize();
		for (int i = 0; i < s; i++) {
			CWnd* pOld = (CWnd*)this->m_paViewers.GetAt(i);
			if (pOld) {
				if (pViewer == pOld) {
					this->m_paViewers.RemoveAt(i);
					return this->m_paViewers.GetSize();
				}
			}
		}
	}
	return -1;//non
}

int CMeAcqData08Show::viewerInvalidate(bool bErase, CWnd* pViewer, bool bAll)
{
	//
	if (pViewer) {
		this->viewerAdd(pViewer);
	}
	//
	if (bAll) {
		int s = this->m_paViewers.GetSize();
		for (int i = 0; i < s; i++) {
			CWnd* pOld = (CWnd*)this->m_paViewers.GetAt(i);
			if ((pOld) && (pOld->m_hWnd) && (pOld->IsWindowVisible())) {
				pOld->Invalidate(bErase);
			}
		}
		return s;
	} else {
		int s = this->m_paViewers.GetSize();
		for (int i = 0; i < s; i++) {
			CWnd* pOld = (CWnd*)this->m_paViewers.GetAt(i);
			if ((pOld) && (pOld == pViewer)) {
				pOld->Invalidate(bErase);
				return true;
			}
		}
	}

	return false;
}

int CMeAcqData08Show::getShowVirtChnl(void)
{
	return this->m_bShowEegElectrodecOLOR;
}

int CMeAcqData08Show::setShowVirtChnl(bool bShowVirtChnl)
{
	this->m_bShowEegElectrodecOLOR = bShowVirtChnl;

	return true;
}
double CMeAcqData08Show::getShowZoomMEGSensor() const
{
	return this->m_fShowZoomMegSnsr;

}

double CMeAcqData08Show::getShowZoomTrig()
{
	return this->m_fShowZoomTrig;

}

double CMeAcqData08Show::getShowZoomMEGRef(void)
{
	return this->m_fShowZoomMegRefs;
}
double CMeAcqData08Show::getShowZoomEEGSensor(void)
{
	return this->m_fShowZoomEegSnsr;
}

double CMeAcqData08Show::getShowZoomEEGRef(void)
{
	return this->m_fShowZoomEegRef;
}


double CMeAcqData08Show::getShowZoomOthers(void)
{
	return this->m_fShowZoomOther;
}

int CMeAcqData08Show::setShowZoomMEGSensor(double fGain)
{
	this->m_fShowZoomMegSnsr = fGain;
	return true;
}

int CMeAcqData08Show::setShowZoomMEGRef(double fGain)
{
	this->m_fShowZoomMegRefs = fGain;
	return true;
}

int CMeAcqData08Show::setShowZoomEEGSensor(double fGain)
{

	this->m_fShowZoomEegSnsr = fGain;
	return true;
}

int CMeAcqData08Show::setShowZoomEEGRef(double fGain)
{
	this->m_fShowZoomEegRef = fGain;
	return true;
}

int CMeAcqData08Show::setShowZoomOthers(double fGain)
{
	this->m_fShowZoomOther = fGain;
	return true;
}

int CMeAcqData08Show::setShowZoomTrig(double fTG)
{
	this->m_fShowZoomTrig = fTG;

	return true;
}

int CMeAcqData08Show::setShowZoomChnlRecord(int nID, double fGain)
{
	if (!this->openTrialRecord(this->m_nCurntTrial)) {
		return false;
	}
	CMeAcqTrialxj* pTril = this->m_ppTrialRecord[this->m_nCurntTrial];
	if (pTril->m_nTotalChannel <= 0) return 0;
	if (!pTril->m_ppMDChannelxj) return 0;
	if (-1 == nID) {
		nID = pTril->m_nCurntChannel;
	}
	if (nID < 0) return 0;
	if (!pTril->m_ppMDChannelxj[nID]) return false;

	const int nType = pTril->m_ppMDChannelxj[nID]->getChannelType();

	if ((CHNL_TYPE_MEG_SNSR <= nType) && (CHNL_TYPE_MEG_SNSR3 >= nType)) {
		m_fShowZoomMegSnsr = fGain;
	}
	if ((CHNL_TYPE_STIM <= nType) && (CHNL_TYPE_STIM_DIGITAL >= nType)) {
		m_fShowZoomTrig = fGain;
	}
	if ((CHNL_TYPE_MEG_REF <= nType) && (CHNL_TYPE_MEG_REF3 >= nType)) {
		m_fShowZoomMegRefs = fGain;
	}
	if ((CHNL_TYPE_EEG_SNSR <= nType) && (CHNL_TYPE_EEG_BIPOLAR >= nType)) {
		m_fShowZoomEegSnsr = fGain;
	}
	if ((CHNL_TYPE_EEG_REF <= nType) && (CHNL_TYPE_EEG_REF >= nType)) {
		m_fShowZoomEegRef = fGain;
	}
	if ((CHNL_TYPE_ADC <= nType) && (CHNL_TYPE_ADC_VOLT >= nType)) {
		m_fShowZoomOther = fGain;
	}

	if ((CHNL_TYPE_ACCELERAT <= nType) && (CHNL_TYPE_ACCELERAT_FORWARD >= nType)) {
		m_fShowZoomAcclm = fGain;
	}

	if ((CHNL_TYPE_ACCELERAT <= nType) && (CHNL_TYPE_ACCELERAT_FORWARD >= nType)) {
		m_fShowZoomAcclm = fGain;
	}

	if (CHNL_TYPE_ANALOG == nType) {
		m_fShowZoomAnalog = fGain;
	}

	return true;
	/*if (CHNL_TYPE_VIRTUAL_EEG_CHNL == nType) {
		m_fShowZoomVcEeg = fGain;
	}
	if (CHNL_TYPE_VIRTUAL_MEG_SNSR == nType) {
		m_fShowZoomVcMeg = fGain;
	}
	if (CHNL_TYPE_VIRTUAL_SRC_SNSR == nType) {
		m_fShowZoomVcSrc = fGain;
	}
*/

}

int CMeAcqData08Show::setShowZoomChnlMonitor(int nID, double fGain)
{
 
	CMeAcqTrialxj* pTril = m_pTrialAcq;
	if (pTril->m_nTotalChannel <= 0) return 0;
	if (!pTril->m_ppMDChannelxj) return 0;
	if (-1 == nID) {
		nID = pTril->m_nCurntChannel;
	}
	if (nID < 0) return 0;
	if (!pTril->m_ppMDChannelxj[nID]) return false;

	const int nType = pTril->m_ppMDChannelxj[nID]->getChannelType();

	if ((CHNL_TYPE_MEG_SNSR <= nType) && (CHNL_TYPE_MEG_SNSR3 >= nType)) {
		m_fShowZoomMegSnsr = fGain;
	}
	if ((CHNL_TYPE_STIM <= nType) && (CHNL_TYPE_STIM_DIGITAL >= nType)) {
		m_fShowZoomTrig = fGain;
	}
	if ((CHNL_TYPE_MEG_REF <= nType) && (CHNL_TYPE_MEG_REF3 >= nType)) {
		m_fShowZoomMegRefs = fGain;
	}
	if ((CHNL_TYPE_EEG_SNSR <= nType) && (CHNL_TYPE_EEG_BIPOLAR >= nType)) {
		m_fShowZoomEegSnsr = fGain;
	}
	if ((CHNL_TYPE_EEG_REF <= nType) && (CHNL_TYPE_EEG_REF >= nType)) {
		m_fShowZoomEegRef = fGain;
	}
	if ((CHNL_TYPE_ADC <= nType) && (CHNL_TYPE_ADC_VOLT >= nType)) {
		m_fShowZoomOther = fGain;
	}

	if ((CHNL_TYPE_ACCELERAT <= nType) && (CHNL_TYPE_ACCELERAT_FORWARD >= nType)) {
		m_fShowZoomAcclm = fGain;
	}

	if ((CHNL_TYPE_ACCELERAT <= nType) && (CHNL_TYPE_ACCELERAT_FORWARD >= nType)) {
		m_fShowZoomAcclm = fGain;
	}

	if (CHNL_TYPE_ANALOG == nType) {
		m_fShowZoomAnalog = fGain;
	}

	return true;
	/*if (CHNL_TYPE_VIRTUAL_EEG_CHNL == nType) {
		m_fShowZoomVcEeg = fGain;
	}
	if (CHNL_TYPE_VIRTUAL_MEG_SNSR == nType) {
		m_fShowZoomVcMeg = fGain;
	}
	if (CHNL_TYPE_VIRTUAL_SRC_SNSR == nType) {
		m_fShowZoomVcSrc = fGain;
	}
*/

}

double CMeAcqData08Show::getShowZoomChnlRecord(int nID)
{
	if (!this->openTrialRecord(this->m_nCurntTrial)) {
		return 1.0;
	}
	CMeAcqTrialxj* pTril = this->m_ppTrialRecord[this->m_nCurntTrial];
	if (pTril->m_nTotalChannel <= 0) return 1.0;
	if (!pTril->m_ppMDChannelxj) return 1.0;
	if (-1 == nID) {
		nID = pTril->m_nCurntChannel;
	}
	if (nID < 0) return 1.0;
	if (!pTril->m_ppMDChannelxj[nID]) return 1.0;

	const int nType = pTril->m_ppMDChannelxj[nID]->getChannelType();

	if ((CHNL_TYPE_MEG_SNSR <= nType) && (CHNL_TYPE_MCG_SNSR >= nType)) {
		return	m_fShowZoomMegSnsr;
	}
	if ((CHNL_TYPE_STIM <= nType) && (CHNL_TYPE_STIM_DIGITAL >= nType)) {
		return	m_fShowZoomTrig;
	}
	if ((CHNL_TYPE_MEG_REF <= nType) && (CHNL_TYPE_MCG_REF >= nType)) {
		return	m_fShowZoomMegRefs;
	}

	if ((CHNL_TYPE_EEG_SNSR <= nType) && (CHNL_TYPE_EEG_BIPOLAR >= nType)) {
		return	m_fShowZoomEegSnsr;
	}
	if ((CHNL_TYPE_EEG_REF <= nType) && (CHNL_TYPE_EEG_GRND >= nType)) {
		return	m_fShowZoomEegRef;
	}
	if ((CHNL_TYPE_EOG_CH <= nType) && (CHNL_TYPE_EEG_OVER_RANGE_FLAG >= nType)) {
		return	m_fShowZoomEegRef;
	}

	if ((CHNL_TYPE_ADC <= nType) && (CHNL_TYPE_ADC_VOLT >= nType)) {
		return	m_fShowZoomOther;
	}
	if ((CHNL_TYPE_ACCELERAT <= nType) && (CHNL_TYPE_ACCELERAT_FORWARD >= nType)) {
		return m_fShowZoomAcclm ;
	}

	if (CHNL_TYPE_ANALOG == nType) {
		return m_fShowZoomAnalog;
	}

	return m_fShowZoomOther;

	//if (CHNL_TYPE_VIRTUAL_EEG_CHNL == nType) {
	//	return	m_fShowZoomVcEeg;
	//}
	//if (CHNL_TYPE_VIRTUAL_MEG_SNSR == nType) {
	//	return	m_fShowZoomVcMeg;
	//}
	//if (CHNL_TYPE_VIRTUAL_SRC_SNSR == nType) {
	//	return	m_fShowZoomVcSrc;
	//}


}

double CMeAcqData08Show::getShowZoomChnlMonit(int nID)
{
 
	CMeAcqTrialxj* pTril = m_pTrialAcq;
	if (pTril->m_nTotalChannel <= 0) return 1.0;
	if (!pTril->m_ppMDChannelxj) return 1.0;
	if (-1 == nID) {
		nID = pTril->m_nCurntChannel;
	}
	if (nID < 0) return 1.0;
	if (!pTril->m_ppMDChannelxj[nID]) return 1.0;

	const int nType = pTril->m_ppMDChannelxj[nID]->getChannelType();

	if ((CHNL_TYPE_MEG_SNSR <= nType) && (CHNL_TYPE_MCG_SNSR >= nType)) {
		return	m_fShowZoomMegSnsr;
	}
	if ((CHNL_TYPE_STIM <= nType) && (CHNL_TYPE_STIM_DIGITAL >= nType)) {
		return	m_fShowZoomTrig;
	}
	if ((CHNL_TYPE_MEG_REF <= nType) && (CHNL_TYPE_MCG_REF >= nType)) {
		return	m_fShowZoomMegRefs;
	}

	if ((CHNL_TYPE_EEG_SNSR <= nType) && (CHNL_TYPE_EEG_BIPOLAR >= nType)) {
		return	m_fShowZoomEegSnsr;
	}
	if ((CHNL_TYPE_EEG_REF <= nType) && (CHNL_TYPE_EEG_GRND >= nType)) {
		return	m_fShowZoomEegRef;
	}
	if ((CHNL_TYPE_EOG_CH <= nType) && (CHNL_TYPE_EEG_OVER_RANGE_FLAG >= nType)) {
		return	m_fShowZoomEegRef;
	}

	if ((CHNL_TYPE_ADC <= nType) && (CHNL_TYPE_ADC_VOLT >= nType)) {
		return	m_fShowZoomOther;
	}
	if ((CHNL_TYPE_ACCELERAT <= nType) && (CHNL_TYPE_ACCELERAT_FORWARD >= nType)) {
		return m_fShowZoomAcclm ;
	}

	if (CHNL_TYPE_ANALOG == nType) {
		return m_fShowZoomAnalog;
	}

	return m_fShowZoomOther;

	//if (CHNL_TYPE_VIRTUAL_EEG_CHNL == nType) {
	//	return	m_fShowZoomVcEeg;
	//}
	//if (CHNL_TYPE_VIRTUAL_MEG_SNSR == nType) {
	//	return	m_fShowZoomVcMeg;
	//}
	//if (CHNL_TYPE_VIRTUAL_SRC_SNSR == nType) {
	//	return	m_fShowZoomVcSrc;
	//}


}

double CMeAcqData08Show::getShowTimeScaleX(void)
{
	return this->m_dShowTimeScaleX;
}

int CMeAcqData08Show::setShowTimeScaleX(double dTimeScale)
{
	this->m_dShowTimeScaleX = fabs(dTimeScale);//make sure it is positive;

	return true;
}

int CMeAcqData08Show::set2DSensorColorBrush(CDC* pDC, CBrush* pBrush, const double v)
{
	if (!m_bShowSensorColor) {
		return false;
	}

	if (v >  m_fCntMapMegThresholdP) {
		int id = (v - m_fCntMapMegThresholdP) / m_fContMapMegRatioP;//*m_fContMapRatioP;	201008
		//int id = ::abs(int((chdt[c]->m_pData[nS])/m_fContMapRatioP));
		if (id >  510) id = 510;
		if (id < 0) id = 0;
		if (pBrush->CreateSolidBrush(this->m_i2cGL.m_C510P[id])) {
			;
			pDC->SelectObject(pBrush);
		}
		//TRACE("Sensor:%d %f %f %f \n",id, m_i2cGL.m_ppf512P[id][0],m_i2cGL.m_ppf512P[id][1],m_i2cGL.m_ppf512P[id][2]);
		//TRACE("Sensor:%d %d %d \n", UINT(m_i2cGL.m_ppf512P[id][0]*255.0),UINT(m_i2cGL.m_ppf512P[id][1]*255.0),UINT(m_i2cGL.m_ppf512P[id][2]*255.0));
		return 2;
	} else if (v <  m_fCntMapMegThresholdN) {
		int id = fabs((m_fCntMapMegThresholdN - v) / m_fContMapMegRatioN);// *m_fContMapRatioN);
		//int id = ::abs(int((chdt[c]->m_pData[nS])/dRatioMin));
		if (id >  510) id = 510;
		if (id < 0) id = 0;
		if (pBrush->CreateSolidBrush(m_i2cGL.m_C510N[id])) {
			pDC->SelectObject(pBrush);
		}

		return 1;
		//TRACE("N:%d(%d) %d %d (%f %f %f %f)\n", nChannel,c, nS, id,rc[0],rc[1],rc[2],rc[3]);
	} else {
		if (pBrush->CreateSolidBrush(m_i2cGL.m_C510P[0])) {
			pDC->SelectObject(pBrush);
		}
		return 0;
	}
	return -1;
}

int CMeAcqData08Show::set2DSensorColorPen(CDC* pDC, CPen* pPen, const double v)
{
	if (!m_bShowSensorColor) {
		return false;
	}

	if (v >  m_fCntMapMegThresholdP) {
		int id = (v - m_fCntMapMegThresholdP)*m_fContMapMegRatioP;
		//int id = ::abs(int((chdt[c]->m_pData[nS])/m_fContMapRatioP));
		if (id >  510) id = 510;
		if (id < 0) id = 0;
		if (pPen->CreatePen(PS_SOLID, 1, this->m_i2cGL.m_C510P[id])) {
			;
			pDC->SelectObject(pPen);
		}
		//TRACE("Sensor:%d %f %f %f \n",id, m_i2cGL.m_ppf512P[id][0],m_i2cGL.m_ppf512P[id][1],m_i2cGL.m_ppf512P[id][2]);
		//TRACE("Sensor:%d %d %d \n", UINT(m_i2cGL.m_ppf512P[id][0]*255.0),UINT(m_i2cGL.m_ppf512P[id][1]*255.0),UINT(m_i2cGL.m_ppf512P[id][2]*255.0));
		return 2;
	} else if (v <  m_fCntMapMegThresholdN) {
		int id = (m_fCntMapMegThresholdN - v)*m_fContMapMegRatioN;
		//int id = ::abs(int((chdt[c]->m_pData[nS])/dRatioMin));
		if (id >  510) id = 510;
		if (id < 0) id = 0;
		if (pPen->CreatePen(PS_SOLID, 1, m_i2cGL.m_C510N[id])) {
			pDC->SelectObject(pPen);
		}

		return 1;
		//TRACE("N:%d(%d) %d %d (%f %f %f %f)\n", nChannel,c, nS, id,rc[0],rc[1],rc[2],rc[3]);
	} else {
		if (pPen->CreatePen(PS_SOLID, 1, m_i2cGL.m_C510P[0])) {
			pDC->SelectObject(pPen);
		}
		return 0;
	}
	return -1;
}

int CMeAcqData08Show::set2DElectrodeColorBrush(CDC* pDC, CBrush* pBrush, const double v)
{
	if (!m_bShowSensorColor) {
		return false;
	}

	if (v >  m_fCntMapEegThresholdP) {
		int id = (v - m_fCntMapEegThresholdP) / m_fContMapEegRatioP;//*m_fContMapRatioP;	201008
		//int id = ::abs(int((chdt[c]->m_pData[nS])/m_fContMapRatioP));
		if (id >  510) id = 510;
		if (id < 0) id = 0;
		if (pBrush->CreateSolidBrush(this->m_i2cGL.m_C510P[id])) {
			;
			pDC->SelectObject(pBrush);
		}
		//TRACE("Sensor:%d %f %f %f \n",id, m_i2cGL.m_ppf512P[id][0],m_i2cGL.m_ppf512P[id][1],m_i2cGL.m_ppf512P[id][2]);
		//TRACE("Sensor:%d %d %d \n", UINT(m_i2cGL.m_ppf512P[id][0]*255.0),UINT(m_i2cGL.m_ppf512P[id][1]*255.0),UINT(m_i2cGL.m_ppf512P[id][2]*255.0));
		return 2;
	} else if (v <  m_fCntMapEegThresholdN) {
		int id = fabs((m_fCntMapEegThresholdN - v) / m_fContMapEegRatioN);// *m_fContMapRatioN);
		//int id = ::abs(int((chdt[c]->m_pData[nS])/dRatioMin));
		if (id >  510) id = 510;
		if (id < 0) id = 0;
		if (pBrush->CreateSolidBrush(m_i2cGL.m_C510N[id])) {
			pDC->SelectObject(pBrush);
		}

		return 1;
		//TRACE("N:%d(%d) %d %d (%f %f %f %f)\n", nChannel,c, nS, id,rc[0],rc[1],rc[2],rc[3]);
	} else {
		if (pBrush->CreateSolidBrush(m_i2cGL.m_C510P[0])) {
			pDC->SelectObject(pBrush);
		}
		return 0;
	}
	return -1;
}

int CMeAcqData08Show::set2DElectrodeColorPen(CDC* pDC, CPen* pPen, const double v)
{
	if (!m_bShowSensorColor) {
		return false;
	}

	if (v >  m_fCntMapEegThresholdP) {
		int id = (v - m_fCntMapEegThresholdP)*m_fContMapEegRatioP;
		//int id = ::abs(int((chdt[c]->m_pData[nS])/m_fContMapRatioP));
		if (id >  510) id = 510;
		if (id < 0) id = 0;
		if (pPen->CreatePen(PS_SOLID, 1, this->m_i2cGL.m_C510P[id])) {
			;
			pDC->SelectObject(pPen);
		}
		//TRACE("Sensor:%d %f %f %f \n",id, m_i2cGL.m_ppf512P[id][0],m_i2cGL.m_ppf512P[id][1],m_i2cGL.m_ppf512P[id][2]);
		//TRACE("Sensor:%d %d %d \n", UINT(m_i2cGL.m_ppf512P[id][0]*255.0),UINT(m_i2cGL.m_ppf512P[id][1]*255.0),UINT(m_i2cGL.m_ppf512P[id][2]*255.0));
		return 2;
	} else if (v <  m_fCntMapEegThresholdN) {
		int id = (m_fCntMapEegThresholdN - v)*m_fContMapEegRatioN;
		//int id = ::abs(int((chdt[c]->m_pData[nS])/dRatioMin));
		if (id >  510) id = 510;
		if (id < 0) id = 0;
		if (pPen->CreatePen(PS_SOLID, 1, m_i2cGL.m_C510N[id])) {
			pDC->SelectObject(pPen);
		}

		return 1;
		//TRACE("N:%d(%d) %d %d (%f %f %f %f)\n", nChannel,c, nS, id,rc[0],rc[1],rc[2],rc[3]);
	} else {
		if (pPen->CreatePen(PS_SOLID, 1, m_i2cGL.m_C510P[0])) {
			pDC->SelectObject(pPen);
		}
		return 0;
	}
	return -1;
}


int CMeAcqData08Show::setShowGroup4Word(CString sMW)
{
	CMeAcqTrialxj* pTrl = this->getTrialRecord(); if (!pTrl) return false;
	this->checkInitChnlParam(pTrl);

	//only show MEG measuring good sensor;
	for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
		if (!pTrl->m_ppMDChannelxj[c]) continue;
		if (!pTrl->m_ppMDChannelxj[c]->isMEGMeasureChannel()) {
			this->setShowChnl4Alltrials(c, false);//this->m_ppMDChannelxj[c]->m_bShow = false;
			continue;
		}
		if (-1 == pTrl->m_ppMDChannelxj[c]->m_sNameShow.Find(sMW)) {
			this->setShowChnl4Alltrials(c, false);//pTrl->m_ppMDChannelxj[c]->m_bShow = false;
		} else {
			this->setShowChnl4Alltrials(c, true);//pTrl->m_ppMDChannelxj[c]->m_bShow = true;
		}
	}

	return true;
}

int CMeAcqData08Show::setShowChannelType(int nChnlType, int bShowRef)
{
 	CMeAcqTrialxj* pTrl = this->getTrialRecord(); if (!pTrl) return false;
	this->checkInitChnlParam(pTrl);

	//only show channel type;
	for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
		if (!pTrl->m_ppMDChannelxj[c]) continue;

		if (bShowRef) {
			switch (nChnlType) {
				case SHOW_CHNL_TYPE_MEG:
					if (pTrl->m_ppMDChannelxj[c]->isMEGChannel()) {
						this->setShowChnl4Alltrials(c, true);
					} else {
						this->setShowChnl4Alltrials(c, false);
					}
					break;
				case SHOW_CHNL_TYPE_EEG:
					if (pTrl->m_ppMDChannelxj[c]->isEEGChannel()) {
						this->setShowChnl4Alltrials(c, true);
					} else {
						this->setShowChnl4Alltrials(c, false);
					}
					break;
				case SHOW_CHNL_TYPE_TRIG:
					if (pTrl->m_ppMDChannelxj[c]->isTriggerChannel()) {
						this->setShowChnl4Alltrials(c, true);
					} else {
						this->setShowChnl4Alltrials(c, false);
					}
					break;
				default:
					;
			}
		} else {
			switch (nChnlType) {
				case SHOW_CHNL_TYPE_MEG:
					if (pTrl->m_ppMDChannelxj[c]->isMEGMeasureChannel()) {
						this->setShowChnl4Alltrials(c, true);
					} else {
						this->setShowChnl4Alltrials(c, false);
					}
					break;
				case SHOW_CHNL_TYPE_EEG:
					if (pTrl->m_ppMDChannelxj[c]->isEEGMeasureChannel()) {
						this->setShowChnl4Alltrials(c, true);
					} else {
						this->setShowChnl4Alltrials(c, false);
					}
					break;
				case SHOW_CHNL_TYPE_TRIG:
					if (pTrl->m_ppMDChannelxj[c]->isTriggerChannel()) {
						this->setShowChnl4Alltrials(c, true);
					} else {
						this->setShowChnl4Alltrials(c, false);
					}
					break;
				default:
					;
			}
		}

 	}

	return true;
}
int CMeAcqData08Show::setShowMEGMeasureChannel(void)
{
	CMeAcqTrialxj* pTrl = this->getTrialRecord(); if (!pTrl) return false;
	this->checkInitChnlParam(pTrl);

	int nShow = 0;
	for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
		if (pTrl->m_ppMDChannelxj[c]) {
			if (pTrl->m_ppMDChannelxj[c]->isMEGMeasureChannel()) {
				this->setShowChnl4Alltrials(c, true);
				nShow++;
			} else {
				this->setShowChnl4Alltrials(c, false);//this->setShowthis->m_ppMDChannelxj[c]->m_bShow = true;
			}
		}
	}

	//check to see if showing EEG measure;
	if (nShow <= 0) { //EEG data;
		if (IDNO == AfxMessageBox(_T("No MEG measure channels, show EEG?"))) {
			return false;
		} else {
			nShow = 0;
			for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
				if (pTrl->m_ppMDChannelxj[c]) {
					if (pTrl->m_ppMDChannelxj[c]->isEEGMeasureChannel()) {
						this->setShowChnl4Alltrials(c, true);
						nShow++;
					} else {
						this->setShowChnl4Alltrials(c, false);//this->setShowthis->m_ppMDChannelxj[c]->m_bShow = true;
					}
				}
			}
		}
	} else {
		return true;
	}


	//check to see if show 	any MEG/EEG channel;
	if (nShow <= 0) { //EEG data;
		if (IDNO == AfxMessageBox(_T("No MEG/EEG measure channels, show all MEG/EEG?"))) {
			return false;
		} else {
			nShow = 0;
			for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
				if (pTrl->m_ppMDChannelxj[c]) {
					if (pTrl->m_ppMDChannelxj[c]->isMEG_EEG_Channel()) {
						this->setShowChnl4Alltrials(c, true);
						nShow++;
					} else {
						this->setShowChnl4Alltrials(c, false);//this->setShowthis->m_ppMDChannelxj[c]->m_bShow = true;
					}
				}
			}
		}
	} else {
		return true;
	}


	//
	//check to see if show 	any MEG/EEG channel;
	if (nShow <= 0) { //EEG data;
		if (IDNO == AfxMessageBox(_T("No MEG/EEG channels, show all channels?"))) {
			return false;
		} else {
			nShow = 0;
			for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
				if (pTrl->m_ppMDChannelxj[c]) {
					this->setShowChnl4Alltrials(c, true);
					nShow++;
				}
			}
		}
	} else {
		return true;
	}


	//final check;
	if (nShow <= 0) {
		AfxMessageBox(_T("No channel to show"));
	}

	return false;
}

double* CMeAcqData08Show::getRecordTrlChnlDataWave(int nChnl, bool bShowOnly)
{
	if (nChnl < 0) return NULL;
	CMeAcqTrialxj* pTrl = this->getTrialRecord(); if (!pTrl) return false;

	//physcal sensor;
	if (nChnl < pTrl->m_nTotalChannel) {//physical sensor;
		if ((pTrl->m_nTotalChannel > 0) && (pTrl->m_ppMDChannelxj)) {
			if (pTrl->m_ppMDChannelxj[nChnl]) {
				if (bShowOnly) {
					if (this->isShowChnl4Alltrials(nChnl)) {//m_ppMDChannelxj[nChnl]->m_bShow){
						return pTrl->m_ppMDChannelxj[nChnl]->m_pData;
					}
				} else {
					return pTrl->m_ppMDChannelxj[nChnl]->m_pData;
				}

			}
		}
	}
	return NULL;
}

double* CMeAcqData08Show::getMonitTrlChnlDataWave(int nChnl, bool bShowOnly)
{
	if (nChnl < 0) return NULL;
	CMeAcqTrialxj* pTrl = m_pTrialAcq;// this->getTrialRecord(); 
	if (!pTrl) return false;

	//physcal sensor;
	if (nChnl < pTrl->m_nTotalChannel) {//physical sensor;
		if ((pTrl->m_nTotalChannel > 0) && (pTrl->m_ppMDChannelxj)) {
			if (pTrl->m_ppMDChannelxj[nChnl]) {
				if (bShowOnly) {
					if (this->isShowChnl4Alltrials(nChnl)) {//m_ppMDChannelxj[nChnl]->m_bShow){
						return pTrl->m_ppMDChannelxj[nChnl]->m_pData;
					}
				} else {
					return pTrl->m_ppMDChannelxj[nChnl]->m_pData;
				}

			}
		}
	}
	return NULL;
}


CString CMeAcqData08Show::getChnlNameRecord(int nChnl, bool bShowOnly)
{
	CString sName;//(_T("None"));
	CMeAcqTrialxj* pTrl = this->getTrialRecord(); if (!pTrl) return sName;
	if (nChnl < 0) return sName;

	//physcal sensor;
	if (nChnl < pTrl->m_nTotalChannel) {//physical sensor;
		if ((pTrl->m_nTotalChannel > 0) && (pTrl->m_ppMDChannelxj)) {
			if (pTrl->m_ppMDChannelxj[nChnl]) {
				if (bShowOnly) {
					if (isShowChnl4Alltrials(nChnl)) {
						return pTrl->m_ppMDChannelxj[nChnl]->getSensorTypeName();
					}
				} else {
					return pTrl->m_ppMDChannelxj[nChnl]->getSensorTypeName();
				}
			}
		}
	}

	return sName;
}

CString CMeAcqData08Show::getChnlNameMonit(int nChnl, bool bShowOnly)
{
	CString sName;//(_T("None"));
	CMeAcqTrialxj* pTrl = m_pTrialAcq; 
	if (!pTrl) return sName;
	if (nChnl < 0) return sName;

	//physcal sensor;
	if (nChnl < pTrl->m_nTotalChannel) {//physical sensor;
		if ((pTrl->m_nTotalChannel > 0) && (pTrl->m_ppMDChannelxj)) {
			if (pTrl->m_ppMDChannelxj[nChnl]) {
				if (bShowOnly) {
					if (isShowChnl4Alltrials(nChnl)) {
						return pTrl->m_ppMDChannelxj[nChnl]->getSensorTypeName();
					}
				} else {
					return pTrl->m_ppMDChannelxj[nChnl]->getSensorTypeName();
				}
			}
		}
	}

	return sName;
}


bool CMeAcqData08Show::getChnlShow_PhycVirt(int nChnl)
{

	if (nChnl < 0) return false;
	CMeAcqTrialxj* pTrl = this->getTrialRecord(); if (!pTrl) return false;

	//physcal sensor;
	if (nChnl < pTrl->m_nTotalChannel) {//physical sensor;
		if ((pTrl->m_nTotalChannel > 0) && (pTrl->m_ppMDChannelxj)) {
			if (pTrl->m_ppMDChannelxj[nChnl]) {
				return isShowChnl4Alltrials(nChnl);//this->is(m_ppMDChannelxj[nChnl]->m_bShow) ;
			}
		}
	}
	return false;
}

//int CMeAcqData08Show::setChnlShow_PhycVirt(int nChnl, bool bShow)
//{
//
//	if(nChnl < 0) return false;
//	CMeAcqTrialxj* pTrl = this->getTrialRecord(); if(!pTrl) return false;
//
//	//physcal sensor;
//	if(nChnl < pTrl->m_nTotalChannel){//physical sensor;
//		if((pTrl->m_nTotalChannel > 0) && (pTrl->m_ppMDChannelxj)){
//			if(pTrl->m_ppMDChannelxj[nChnl]){
//				return isShowChnl4Alltrials(nChnl);//this->is(m_ppMDChannelxj[nChnl]->m_bShow) ;
//			}
//		}
//	}
//
//	return false;
//
//}

int CMeAcqData08Show::setMEGSensorShow(bool bShow, int nChannel)
{
	CMeAcqTrialxj* pTrl = this->getTrialRecord(); if (!pTrl) return false;
	if (-1 == nChannel) {
		nChannel = pTrl->m_nCurntChannel;
	}
	if (nChannel < 0) return false;
	if (nChannel >= pTrl->m_nTotalChannel) return false;
	if (!pTrl->m_ppMDChannelxj) return false;

	this->setShowChnl4Alltrials(nChannel, bShow);//pTrl->m_ppMDChannelxj[nChannel]->m_bShow = bShow;

	return true;
}

int CMeAcqData08Show::zoomAllChnlShow(double dZoom)
{

	this->m_fShowZoomMegSnsr *= dZoom;
	this->m_fShowZoomMegRefs *= dZoom;
	this->m_fShowZoomEegSnsr *= dZoom;
	this->m_fShowZoomEegRef *= dZoom;
	this->m_fShowZoomAcclm *= dZoom;
	this->m_fShowZoomAnalog *= dZoom;
 	this->m_fShowZoomTrig *= dZoom;
	this->m_fShowZoomOther *= dZoom;

	return true;
	//this->m_fShowZoomVcMeg *= dZoom;
	//this->m_fShowZoomVcEeg *= dZoom;
	//this->m_fShowZoomVcSrc *= dZoom;


}


double CMeAcqData08Show::getShowZoomUsed()
{
	if (!this->openTrialRecord(this->m_nCurntTrial)) {
		return false;
	}
	CMeAcqTrialxj* pTril = this->m_ppTrialRecord[this->m_nCurntTrial];
	if (pTril->m_nTotalChannel <= 0) return 0;
	if (!pTril->m_ppMDChannelxj) return 0;

	//order: MEG, EEG, others
	BOOL bMegRef = false, bEEGSns = false, bEEGRef = false, bTrig = false, bOther = false;
	for (int c = 0; c < pTril->m_nTotalChannel; c++) {
		if (!pTril->m_ppMDChannelxj[c]) continue;
		if (c < m_nTotalChnlParam) {
			if (!m_pnShowChnl4AllTrials[c]) continue;  //
		}

		const int nType = pTril->m_ppMDChannelxj[c]->getChannelType();

		if ((CHNL_TYPE_MEG_SNSR <= nType) && (CHNL_TYPE_MEG_SNSR3 >= nType)) {
			return	m_fShowZoomMegSnsr;
		}
		if ((CHNL_TYPE_MEG_REF <= nType) && (CHNL_TYPE_MEG_REF3 >= nType)) {
			bMegRef = true;
		}

		if ((CHNL_TYPE_EEG_SNSR <= nType) && (CHNL_TYPE_EEG_BIPOLAR >= nType)) {
			bEEGSns = true;
		}
		if ((CHNL_TYPE_EEG_REF <= nType) && (CHNL_TYPE_EEG_REF >= nType)) {
			bEEGRef = true;
		}

		if ((CHNL_TYPE_STIM <= nType) && (CHNL_TYPE_STIM_DIGITAL >= nType)) {
			bTrig = true;
		}

		if ((CHNL_TYPE_ADC <= nType) && (CHNL_TYPE_ADC_VOLT >= nType)) {
			bOther = true;
		}

		//if (CHNL_TYPE_VIRTUAL_EEG_CHNL == nType) {
		//	return	m_fShowZoomVcEeg;
		//}
		//if (CHNL_TYPE_VIRTUAL_MEG_SNSR == nType) {
		//	return	m_fShowZoomVcMeg;
		//}
		//if (CHNL_TYPE_VIRTUAL_SRC_SNSR == nType) {
		//	return	m_fShowZoomVcSrc;
		//}

	}

	if (bMegRef) return m_fShowZoomMegRefs;
	if (bEEGSns) return m_fShowZoomEegSnsr;
	if (bEEGRef) return m_fShowZoomEegRef;
	if (bTrig) return m_fShowZoomTrig;
	if (bOther) return m_fShowZoomOther;

	return 1.0;
}
