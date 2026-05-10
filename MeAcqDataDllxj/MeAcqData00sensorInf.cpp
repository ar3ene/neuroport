#include "stdafx.h"
#include "MeAcqData00sensorInf.h"


CMeAcqData00sensorInf::CMeAcqData00sensorInf()
{
}


CMeAcqData00sensorInf::~CMeAcqData00sensorInf()
{
}


int CMeAcqData00sensorInf::updateCoilADimension(int nTrial)
{
	if (-1 == nTrial) {//update all;
		for (int i = 0; i < m_nTotalTrial; i++) {
			if (m_ppTrialRecord[i]) {
				this->m_ppTrialRecord[i]->getMeasureMegCoilADimension();
			}
		}
	} else {
		if (nTrial < 0) return false;
		if (nTrial >= this->m_nTotalTrial) return false;
		if (m_ppTrialRecord[nTrial]) {
			this->m_ppTrialRecord[nTrial]->getMeasureMegCoilADimension();
		}
	}
	return true;
}

int CMeAcqData00sensorInf::replaceDataChannlName(CString sOld, CString sNew, int nChnl, bool bRaw)
{
	int nTrl = 0;
	int ir = 0;
	for (int i = 0; i < this->m_nTotalTrial; i++) {
		if (this->m_ppTrialRecord[i]) {
			ir += this->m_ppTrialRecord[i]->replaceDataChannlName(sOld, sNew, nChnl, bRaw);
			nTrl++;
		}
	}
	return ir;
}


int CMeAcqData00sensorInf::initSensorInfo(int nSnsHdwType, int chnl, int nSnsrTypeIndex, int nOriginalRunNum, int nGradOrderNo, double dProperGain, double dQGain, double dIoGain, double dIoOffset)
{
	ASSERT(chnl >= 0);
	//ASSERT(chnl < this->m_nChannel);
	//all trial;
	for (int i = 0; i < m_nTotalTrial; i++) {
		if (m_ppTrialRecord[i]) {
			ASSERT(this->m_ppTrialRecord[i]->m_ppMDChannelxj[chnl]);
			this->m_ppTrialRecord[i]->m_ppMDChannelxj[chnl]->initSensorInfo(nSnsHdwType, nSnsrTypeIndex, nOriginalRunNum, nGradOrderNo, dProperGain, dQGain, dIoGain, dIoOffset);
		}
	}


	return true;
}



int CMeAcqData00sensorInf::getChannelPos(int nTrial, int nChnl, double &fX, double &fY, double &fZ)
{
	if ((nTrial < -1) || (nTrial >= this->m_nTotalTrial)) {
		return false;
	}

	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	this->m_ppTrialRecord[nTrial]->getChannelPos(nChnl, fX, fY, fZ);


	return true;
}

CMEGSensorxj* CMeAcqData00sensorInf::getMEGSensorxj(int nChnl, int nTrial)
{
	if ((nTrial < -1) || (nTrial >= this->m_nTotalTrial)) {
		return	NULL;
	}

	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}

	if (this->m_ppTrialRecord[nTrial]) {
		return this->m_ppTrialRecord[nTrial]->getMEGTrialSensorxj(nChnl);//(nChnl, fX,fY,fZ);
	}

	return NULL;
}

int CMeAcqData00sensorInf::setMEGSensorParameter(CMEGSensorxj* pMEGSensorxj, int nChnl, int nTrial, bool bAllTrials)
{
	if (bAllTrials) {
		for (int t = 0; t < this->m_nTotalTrial; t++) {
			if (this->m_ppTrialRecord[t]) {
				this->m_ppTrialRecord[t]->setMEGSensorParameter(pMEGSensorxj, nChnl);
			}
		}
	} else {
		if ((nTrial < -1) || (nTrial >= this->m_nTotalTrial)) {
			return	false;
		}

		if (-1 == nTrial) {
			nTrial = this->m_nCurntTrial;
		}

		if (this->m_ppTrialRecord[nTrial]) {
			return this->m_ppTrialRecord[nTrial]->setMEGSensorParameter(pMEGSensorxj, nChnl);//(nChnl, fX,fY,fZ);
		}
	}
	return false;
}

int CMeAcqData00sensorInf::setMEGSensorName(CString& sRaw, CString& sShow, int nChnl, int nTrial, bool bAllTrials)
{
	if (bAllTrials) {
		for (int t = 0; t < this->m_nTotalTrial; t++) {
			if (this->m_ppTrialRecord[t]) {
				this->m_ppTrialRecord[t]->setMEGSensorName(sRaw, sShow, nChnl);
			}
		}
	} else {
		if ((nTrial < -1) || (nTrial >= this->m_nTotalTrial)) {
			return	false;
		}

		if (-1 == nTrial) {
			nTrial = this->m_nCurntTrial;
		}

		if (this->m_ppTrialRecord[nTrial]) {
			return this->m_ppTrialRecord[nTrial]->setMEGSensorName(sRaw, sShow, nChnl);
		}
	}
	return false;
}

int CMeAcqData00sensorInf::setMEGSensorAll(CMEGSensorxj* pMEGSensorxj, int nChnl, int nTrial, bool bAllTrials)
{
	if (bAllTrials) {
		for (int t = 0; t < this->m_nTotalTrial; t++) {
			if (this->m_ppTrialRecord[t]) {
				this->m_ppTrialRecord[t]->setMEGSensorAll(pMEGSensorxj, nChnl);
			}
		}
	} else {
		if ((nTrial < -1) || (nTrial >= this->m_nTotalTrial)) {
			return	false;
		}

		if (-1 == nTrial) {
			nTrial = this->m_nCurntTrial;
		}

		if (this->m_ppTrialRecord[nTrial]) {
			return this->m_ppTrialRecord[nTrial]->setMEGSensorAll(pMEGSensorxj, nChnl);
		}
	}
	return false;
}

bool CMeAcqData00sensorInf::getShow4SensorType01(int nSensorType)
{
	switch (nSensorType) {
		case CHNL_TYPE_MEG_SNSR:
		case CHNL_TYPE_MEG_SNSR1:
		case CHNL_TYPE_MEG_SNSR2:
		case CHNL_TYPE_MEG_SNSR3:
		case CHNL_TYPE_EEG_REF:
		case CHNL_TYPE_EEG_SNSR:
		case CHNL_TYPE_EEG_BIPOLAR:
		case CHNL_TYPE_STIM:
			return true;
		default:
			return false;
	}
}
//
//int CMeAcqData00sensorInf::setGradient2NonSlow(void)
//{
//	///***** all measuring sensors return to raw data by adding the Sigma***************************//
//	//Mj(raw) = Mj(3rd) + Sigm (Ri x cRij x gRi/gMj);
//	for (int t = 0; t < this->m_nTotalTrial; t++) {
//		if (this->m_ppTrialRecord[t]) {
//			int nTC = this->m_ppTrialRecord[t]->getTotalChannel();
//			for (int c = 0; c < nTC; c++) {
//				if (!this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]) continue;
//				if (!this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]->isMEGMeasureChannel()) continue;
//				CMEGSensorxj* pSnsr = this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]->getMEGSensorxj();
//				if (!pSnsr) continue;
//				//int nGradN = pSnsr->getGradOrderNo();
//				//if(nGradient == nGradN) continue;
//				CCoefficientDataxj* pC = this->m_MEGRecordInfoxj.m_SensorCoefficientxj.getSensorCoefRecord(pSnsr->getSensorName(), pSnsr->getGradOrderNo(), pSnsr->getRealIdealCoefMode(), pSnsr->getAdaptiveBalance());
//				if (!pC) continue;
//				//if(pC->m_uCoefType == nGradN) continue;
//				double gMj = pSnsr->sensorGain();
//				CMeAcgChannelxj* pChnlM = this->m_ppTrialRecord[t]->m_ppMDChannelxj[c];
//				for (__int64 s = 0; s < pChnlM->m_i64TotalSamples; s++) {
//					double sgm = 0;
//					for (int ced = 0; ced < pC->m_nTotalCoefData; ced++) {
//						double cRij = pC->m_dCoefs_list[ced];
//						double gRi = this->m_ppTrialRecord[t]->getReferenceSensorGain(pC->m_sSensor_list[ced]);
//						CMeAcgChannelxj* pChnlR = this->m_ppTrialRecord[t]->getChannelPt4Name(pC->m_sSensor_list[ced]);
//						double Ri = pChnlR->m_pData[s];
//						sgm += (Ri * cRij * gRi / gMj);
//					}
//					//Mj(raw) = Mj(3rd) + Sigm (Ri x cRij x gRi/gMj);
//					pChnlM->m_pData[s] = pChnlM->m_pData[s] + sgm;
//					TRACE(_T("%f \n"), pChnlM->m_pData[s]);
//				}
//			}
//		}
//	}
//
//	return true;
//}
//
//int CMeAcqData00sensorInf::setGradientNoiseReductionSlow(int nGradient, bool bRealCoefMode, bool bAdaptiveBalance)
//{
//	if ((nGradient < 0) || (nGradient > 3)) return false;
//	//Mj(3rd) = Mj(raw) - Sigm (Ri x cRij x gRi/gMj);
//
//	//first return to raw data without 3rd Gradient Noise Cancellation;
//	this->setGradient2Non();
//
//	//set to new gradiant by substracting the Sigma;
//	for (int t = 0; t < this->m_nTotalTrial; t++) {
//		if (this->m_ppTrialRecord[t]) {
//			int nTC = this->m_ppTrialRecord[t]->getTotalChannel();
//			for (int c = 0; c < nTC; c++) {
//				if (!this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]) continue;
//				if (!this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]->isMEGMeasureChannel()) continue;
//				CMEGSensorxj* pSnsr = this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]->getMEGSensorxj();
//				if (!pSnsr) continue;
//				CCoefficientDataxj* pC = this->m_MEGRecordInfoxj.m_SensorCoefficientxj.getSensorCoefRecord(pSnsr->getSensorName(), nGradient, bRealCoefMode, bAdaptiveBalance);
//				if (!pC) continue;
//				//pSnsr->getRealIdealCoefMode(),pSnsr->getAdaptiveBalance());
//				double gMj = pSnsr->sensorGain();
//				CMeAcgChannelxj* pChnlM = this->m_ppTrialRecord[t]->m_ppMDChannelxj[c];
//				for (__int64 s = 0; s < pChnlM->m_i64TotalSamples; s++) {
//					double sgm = 0;
//					for (int ced = 0; ced < pC->m_nTotalCoefData; ced++) {
//						double cRij = pC->m_dCoefs_list[ced];
//						double gRi = this->m_ppTrialRecord[t]->getReferenceSensorGain(pC->m_sSensor_list[ced]);
//						CMeAcgChannelxj* pChnlR = this->m_ppTrialRecord[t]->getChannelPt4Name(pC->m_sSensor_list[ced]);
//						double Ri = pChnlR->m_pData[s];
//						sgm += (Ri * cRij * gRi / gMj);
//					}
//					//Mj(raw) = Mj(3rd) - Sigm (Ri x cRij x gRi/gMj);
//					//TRACE(_T("%f "), pChnlM->m_pData[s]);
//					pChnlM->m_pData[s] = pChnlM->m_pData[s] - sgm;
//					//TRACE(_T("%f \n"), pChnlM->m_pData[s]);
//				}
//				//keep the information;
//				pSnsr->setGradOrderNo(nGradient);
//				pSnsr->setRealIdealCoefMode(bRealCoefMode);
//				pSnsr->setAdaptiveBalance(bAdaptiveBalance);
//			}
//		}
//	}
//	//
//	return true;
//}
//
//int CMeAcqData00sensorInf::setGradient2Non(void)
//{
//	///***** all measuring sensors return to raw data by adding the Sigma***************************//
//	//Mj(raw) = Mj(3rd) + Sigm (Ri x cRij x gRi/gMj);
//	double	SgmA[MEG_MAX_BALANCING];
//	CMeAcgChannelxj* pChnlR[MEG_MAX_BALANCING];
//
//	for (int t = 0; t < this->m_nTotalTrial; t++) {
//		if (this->m_ppTrialRecord[t]) {
//			int nTC = this->m_ppTrialRecord[t]->getTotalChannel();
//			for (int c = 0; c < nTC; c++) {
//				if (!this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]) continue;
//				if (!this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]->isMEGMeasureChannel()) continue;
//				CMEGSensorxj* pSnsr = this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]->getMEGSensorxj();
//				if (!pSnsr) continue;
//				//int nGradN = pSnsr->getGradOrderNo();
//				//if(nGradient == nGradN) continue;
//				CCoefficientDataxj* pC = this->m_MEGRecordInfoxj.m_SensorCoefficientxj.getSensorCoefRecord(pSnsr->getSensorName(), pSnsr->getGradOrderNo(), pSnsr->getRealIdealCoefMode(), pSnsr->getAdaptiveBalance());
//				if (!pC) continue;
//				//if(pC->m_uCoefType == nGradN) continue;
//				double gMj = pSnsr->sensorGain();
//				for (int ced = 0; ced < pC->m_nTotalCoefData; ced++) {
//					double cRij = pC->m_dCoefs_list[ced];
//					double gRi = this->m_ppTrialRecord[t]->getReferenceSensorGain(pC->m_sSensor_list[ced]);
//					SgmA[ced] = cRij * gRi / gMj;
//					pChnlR[ced] = this->m_ppTrialRecord[t]->getChannelPt4Name(pC->m_sSensor_list[ced]);
//					//sgm += (Ri * );
//				}
//
//				CMeAcgChannelxj* pChnlM = this->m_ppTrialRecord[t]->m_ppMDChannelxj[c];
//				for (__int64 s = 0; s < pChnlM->m_i64TotalSamples; s++) {
//					double sgm = 0;
//					for (int ced = 0; ced < pC->m_nTotalCoefData; ced++) {
//						//double Ri = pChnlR[ced]->m_pData[s];
//						if ((pChnlR[ced]) && (pChnlR[ced]->m_pData)) {
//							sgm += (pChnlR[ced]->m_pData[s] * SgmA[ced]);
//						}
//					}
//					//Mj(raw) = Mj(3rd) + Sigm (Ri x cRij x gRi/gMj);
//					pChnlM->m_pData[s] = pChnlM->m_pData[s] + sgm;
//					//TRACE(_T("%f \n"), pChnlM->m_pData[s]);
//				}
//			}
//		}
//	}
//
//	return true;
//}
//
//int CMeAcqData00sensorInf::setGradientNoiseReduction(int nGradient, bool bRealCoefMode, bool bAdaptiveBalance)
//{
//	if ((nGradient < 0) || (nGradient > 3)) return false;
//	//Mj(3rd) = Mj(raw) - Sigm (Ri x cRij x gRi/gMj);
//
//	//first return to raw data without 3rd Gradient Noise Cancellation;
//	this->setGradient2Non();
//
//	//set to new gradiant by substracting the Sigma;
//	double	SgmA[MEG_MAX_BALANCING];
//	CMeAcgChannelxj* pChnlR[MEG_MAX_BALANCING];
//	for (int t = 0; t < this->m_nTotalTrial; t++) {
//		if (this->m_ppTrialRecord[t]) {
//			int nTC = this->m_ppTrialRecord[t]->getTotalChannel();
//			for (int c = 0; c < nTC; c++) {
//				if (!this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]) continue;
//				//if(!this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]->isMEGMeasureChannel()) continue;
//				CMEGSensorxj* pSnsr = this->m_ppTrialRecord[t]->m_ppMDChannelxj[c]->getMEGSensorxj();
//				if (!pSnsr) continue;
//				CCoefficientDataxj* pC = this->m_MEGRecordInfoxj.m_SensorCoefficientxj.getSensorCoefRecord(pSnsr->getSensorName(), nGradient, bRealCoefMode, bAdaptiveBalance);
//				if (!pC) continue;
//				//TRACE(_T("%s \n"), pSnsr->getSensorName());
//				double gMj = pSnsr->sensorGain();
//				for (int ced = 0; ced < pC->m_nTotalCoefData; ced++) {
//					double cRij = pC->m_dCoefs_list[ced];
//					double gRi = this->m_ppTrialRecord[t]->getReferenceSensorGain(pC->m_sSensor_list[ced]);
//					SgmA[ced] = cRij * gRi / gMj;//CoefOfRefInTesla = CoefOfRefInPhi0 * gainOfRef /gainOfSensor;
//					pChnlR[ced] = this->m_ppTrialRecord[t]->getChannelPt4Name(pC->m_sSensor_list[ced]);
//					//TRACE(_T("sgmA%f %f %f \n"), cRij, gRi,gMj);
//				}
//				CMeAcgChannelxj* pChnlM = this->m_ppTrialRecord[t]->m_ppMDChannelxj[c];
//				for (__int64 s = 0; s < pChnlM->m_i64TotalSamples; s++) {
//					double sgm = 0;
//					for (int ced = 0; ced < pC->m_nTotalCoefData; ced++) {
//						if ((pChnlR[ced]) && (pChnlR[ced]->m_pData)) {
//							sgm += (pChnlR[ced]->m_pData[s] * SgmA[ced]);
//						}
//					}
//					//Mj(raw) = Mj(3rd) - Sigm (Ri x cRij x gRi/gMj);
//					//TRACE(_T("%f "), pChnlM->m_pData[s]);
//					pChnlM->m_pData[s] = pChnlM->m_pData[s] - sgm;
//					//TRACE(_T("%f \n"), pChnlM->m_pData[s]);
//					// TRACE(_T("%f \n"), sgm);
//				}
//				//keep the information;
//				pSnsr->setGradOrderNo(nGradient);
//				pSnsr->setRealIdealCoefMode(bRealCoefMode);
//				pSnsr->setAdaptiveBalance(bAdaptiveBalance);
//			}
//		}
//	}
//	//
//	return true;
//}
int CMeAcqData00sensorInf::findSensorGradOrderNo(CString sSensorName, int nTrial)
{
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	if (!this->m_ppTrialRecord) return -1;
	if (!this->m_ppTrialRecord[nTrial]) return -1;

	return this->m_ppTrialRecord[nTrial]->findSensorGradOrderNo(sSensorName);
	//return 0;
}

CMeAcgChannelxj* CMeAcqData00sensorInf::findChannel4SensorName(CString sSensorName, int nTrial)
{
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	if (!this->m_ppTrialRecord) return NULL;
	if (!this->m_ppTrialRecord[nTrial]) return NULL;

	return this->m_ppTrialRecord[nTrial]->findChannel4SensorName(sSensorName);
}

BOOL CMeAcqData00sensorInf::getShowSensor2DOverlap(void)
{
	return this->m_bShowSensor2DOverlay;
}

BOOL CMeAcqData00sensorInf::getShowMEGSensor(void)
{
	return this->m_bShowMEGSensor;
}

BOOL CMeAcqData00sensorInf::getShowMEGSensorActive(void)
{
	return this->m_bShowSensorColor;
}
int CMeAcqData00sensorInf::setShowSensor2DOverlap(bool bOverlap)
{
	this->m_bShowSensor2DOverlay = bOverlap;
	return true;
}

int CMeAcqData00sensorInf::getSensorSize2D(void)
{
	return m_nSensorSize2D;
}
//
//CIndex2ColorOpenGLxj* CMeAcqData00sensorInf::getIndex2ColorOpenGL(void)
//{
//	return &this->m_i2cGL;
//}

int CMeAcqData00sensorInf::getSnsDimension(double& Xmin, double& Xmax, double& Ymin, double& Ymax, double& Zmin, double& Zmax, bool bCheck)
{
	CMeAcqTrialxj* pTrl = this->getTrialRecord(-1);
	if (!pTrl) return false;
	if (bCheck) {
		if (!pTrl->getMeasureMegCoilADimension()) return false;
	}

	Xmin = pTrl->m_cntMap2DInfo4MEG.m_fMe3dCntMapXmin;
	Xmax = pTrl->m_cntMap2DInfo4MEG.m_fMe3dCntMapXmax;
	Ymin = pTrl->m_cntMap2DInfo4MEG.m_fMe3dCntMapYmin;
	Ymax = pTrl->m_cntMap2DInfo4MEG.m_fMe3dCntMapYmax;
	Zmin = pTrl->m_cntMap2DInfo4MEG.m_fMe3dCntMapZmin;
	Zmax = pTrl->m_cntMap2DInfo4MEG.m_fMe3dCntMapZmax;

	return true;
}
//
//int CMeAcqData00sensorInf::setChannelGood4Name(CString sName, bool bState)
//{
//	int nChannel = this->m_nTotalChannel;
//	for(int c=0; c < nChannel; c++){
//		if(-1 != m_ppMDChannelxj[c]->getSensorTypeName().Find(sName)){//find it;
//			this->m_ppMDChannelxj[c]->m_bGoodChannel = bState;
//			return true;
//		}
//	}
//	return false;
//}

int CMeAcqData00sensorInf::removeSpaceInChannelName(int bAllTrials)
{
	if (!m_ppTrialRecord) return false;
	if (m_nCurntTrial < 0) m_nCurntTrial = 0;
	if (m_nCurntTrial >= m_nTotalTrial) m_nCurntTrial = m_nTotalTrial - 1;

	if (bAllTrials) {

		for (int t = 0; t < m_nTotalTrial; t++) {
			CMeAcqTrialxj* pTrl = this->m_ppTrialRecord[t];
			if (!pTrl) return false;

			for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
				pTrl->m_ppMDChannelxj[c]->m_sNameShow.TrimLeft();
				pTrl->m_ppMDChannelxj[c]->m_sNameShow.TrimRight();
			}
		}

	} else {
		CMeAcqTrialxj* pTrl = this->m_ppTrialRecord[m_nCurntTrial];
		if (!pTrl) return false;

		for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
			pTrl->m_ppMDChannelxj[c]->m_sNameShow.TrimLeft();
			pTrl->m_ppMDChannelxj[c]->m_sNameShow.TrimRight();
		}

	}

	return true;
}
