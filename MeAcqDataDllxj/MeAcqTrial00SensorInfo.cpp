#include "stdafx.h"
#include "MeAcqTrial00SensorInfo.h"


CMeAcqTrial00SensorInfo::CMeAcqTrial00SensorInfo()
{
}


CMeAcqTrial00SensorInfo::~CMeAcqTrial00SensorInfo()
{
}

int CMeAcqTrial00SensorInfo::getChannelPos(int nChnl, double &fX, double &fY, double &fZ)
{
	fX = fY = fZ = 0;
	if (-1 == nChnl) {
		nChnl = this->m_nCurntChannel;
	}
	if ((nChnl < 0) || (nChnl >= this->m_nTotalChannel)) {
		return false;
	}
	CMEGSensorxj* pSns = m_ppMDChannelxj[nChnl]->getMEGSensorxj();
	if (pSns) {
		pSns->getSnsPos(-1, 0,fX, fY, fZ );// m_megCoilWork[0].getCoilPositionF(fX, fY, fZ);//(0,fX,fY,fZ);//getCoilPosition(0,x,y,z);
	}
	return true;

}
int CMeAcqTrial00SensorInfo::getChannelPsnDir(double &fX, double &fY, double &fZ, double &fDx, double &fDy, double &fDz, int nChnl)
{
	fX = fY = fZ = fDx = fDy = fDz = 0;
	if (-1 == nChnl) {
		nChnl = this->m_nCurntChannel;
	}
	if ((nChnl < 0) || (nChnl >= this->m_nTotalChannel)) {
		return false;
	}
	if (m_ppMDChannelxj[nChnl]->isMEGChannel()) {
		CMEGSensorxj* pSns = m_ppMDChannelxj[nChnl]->getMEGSensorxj();
		if (pSns) {
			pSns->getSnsPos(-1, 0, fX, fY, fZ);//m_megCoilWork[0].getCoilPositionF(fX, fY, fZ);
			pSns->getSnsNmlDir(-1, 0, fDx, fDy, fDz);//m_megCoilWork[0].getNmlDirXYZf(fDx, fDy, fDz);
			return true;
		}
	} else if (m_ppMDChannelxj[nChnl]->isEEGChannel()) {
		CEEGelectrodexj* pElectrode = m_ppMDChannelxj[nChnl]->getEegElectrode(false);
		if (pElectrode) {
			pElectrode->getElectrodePositionD(fX, fY, fZ);
			return true;
		}
	}


	//	TRACE(_T("sp:%d %f %f %f \n"), nChnl, fX,fY,fZ);

	return false;
}

int CMeAcqTrial00SensorInfo::getMeasureMegCoilADimension()
{
	if (!this->m_ppMDChannelxj) return false;
	if (m_nTotalChannel <= 1) return false;

	//find the max
	bool bFirst = true;
	double xmin = 0, xmax = 0, ymin = 0, ymax = 0, zmin = 0, zmax = 0;
	CMeAcgChannelxj **chdt = this->m_ppMDChannelxj;
	int nChannel = this->m_nTotalChannel;
	int nMegMeasure = 0;
	for (int c = 0; c < nChannel; c++) {
		if (!chdt[c]) continue;
		if (!chdt[c]->isMEGMeasureChannel()) continue;
		CMEGSensorxj* pSns = chdt[c]->getMEGSensorxj();
		if (!pSns) continue;

		double x, y, z;
		pSns->getSnsPos(-1, 0, x, y, z);//m_megCoilWork[0].getCoilPositionD(x, y, z);//tWkCoilPositionf(0,x,y,z);
		if (bFirst) {
			//location
			xmin = xmax = x;
			ymin = ymax = y;
			zmin = zmax = z;
			bFirst = false;
		} else {
			if (x < xmin) xmin = x;
			if (x > xmax) xmax = x;
			if (y < ymin) ymin = y;
			if (y > ymax) ymax = y;
			if (z < zmin) zmin = z;
			if (z > zmax) zmax = z;

		}
		nMegMeasure++;
	}
	//
	this->m_cntMap2DInfo4MEG.m_fMe3dCntMapXmax = xmax;
	this->m_cntMap2DInfo4MEG.m_fMe3dCntMapXmin = xmin;
	this->m_cntMap2DInfo4MEG.m_fMe3dCntMapYmax = ymax;
	this->m_cntMap2DInfo4MEG.m_fMe3dCntMapYmin = ymin;
	this->m_cntMap2DInfo4MEG.m_fMe3dCntMapZmax = zmax;
	this->m_cntMap2DInfo4MEG.m_fMe3dCntMapZmin = zmin;

	return nMegMeasure;
}

int CMeAcqTrial00SensorInfo::getMeasureEegElctDimension()
{
	if (!this->m_ppMDChannelxj) return false;
	if (m_nTotalChannel <= 1) return false;

	//find the max
	bool bFirst = true;
	double xmin = 0, xmax = 0, ymin = 0, ymax = 0, zmin = 0, zmax = 0;
	CMeAcgChannelxj **chdt = this->m_ppMDChannelxj;
	int nChannel = this->m_nTotalChannel;
	int nEegMeasure = 0;
	for (int c = 0; c < nChannel; c++) {
		if (!chdt[c]) continue;
		if (!chdt[c]->isEEGMeasureChannel()) continue;
		CEEGelectrodexj* pElctd = chdt[c]->getEegElectrode(true);
		if (!pElctd) continue;

		double x, y, z;
		pElctd->getElectrodePositionD(x, y, z);
		if (bFirst) {
			//location
			xmin = xmax = x;
			ymin = ymax = y;
			zmin = zmax = z;
			bFirst = false;
		} else {
			if (x < xmin) xmin = x;
			if (x > xmax) xmax = x;
			if (y < ymin) ymin = y;
			if (y > ymax) ymax = y;
			if (z < zmin) zmin = z;
			if (z > zmax) zmax = z;

		}
		nEegMeasure++;
	}
	//
	this->m_cntMap2DInfo4EEG.m_fMe3dCntMapXmax = xmax;
	this->m_cntMap2DInfo4EEG.m_fMe3dCntMapXmin = xmin;
	this->m_cntMap2DInfo4EEG.m_fMe3dCntMapYmax = ymax;
	this->m_cntMap2DInfo4EEG.m_fMe3dCntMapYmin = ymin;
	this->m_cntMap2DInfo4EEG.m_fMe3dCntMapZmax = zmax;
	this->m_cntMap2DInfo4EEG.m_fMe3dCntMapZmin = zmin;

	return nEegMeasure;
}

int CMeAcqTrial00SensorInfo::getMeasureMegSnsrCntDmn(double& fSnsrCntx, double& fSnsrCnty, double& fSnsrCntz, double& dSnsrDmnX, double& dSnsrDmnY, double&dSnsrDmnZ)
{

	this->getMeasureMegCoilADimension();

	fSnsrCntx = (m_cntMap2DInfo4MEG.m_fMe3dCntMapXmax + m_cntMap2DInfo4MEG.m_fMe3dCntMapXmin) / 2.0;
	fSnsrCnty = (m_cntMap2DInfo4MEG.m_fMe3dCntMapYmax + m_cntMap2DInfo4MEG.m_fMe3dCntMapYmin) / 2.0;
	fSnsrCntz = (m_cntMap2DInfo4MEG.m_fMe3dCntMapZmax + m_cntMap2DInfo4MEG.m_fMe3dCntMapZmin) / 2.0;
	dSnsrDmnX = (m_cntMap2DInfo4MEG.m_fMe3dCntMapXmax - m_cntMap2DInfo4MEG.m_fMe3dCntMapXmin);
	dSnsrDmnY = (m_cntMap2DInfo4MEG.m_fMe3dCntMapYmax - m_cntMap2DInfo4MEG.m_fMe3dCntMapYmin);
	dSnsrDmnZ = (m_cntMap2DInfo4MEG.m_fMe3dCntMapZmax - m_cntMap2DInfo4MEG.m_fMe3dCntMapZmin);

	return true;
}

int CMeAcqTrial00SensorInfo::getMeasureEegElctCntDmn(double& fSnsrCntx, double& fSnsrCnty, double& fSnsrCntz, double& dSnsrDmnX, double& dSnsrDmnY, double&dSnsrDmnZ)
{

	this->getMeasureEegElctDimension();// getMeasureMegCoilADimension();

	fSnsrCntx = (m_cntMap2DInfo4EEG.m_fMe3dCntMapXmax + m_cntMap2DInfo4EEG.m_fMe3dCntMapXmin) / 2.0;
	fSnsrCnty = (m_cntMap2DInfo4EEG.m_fMe3dCntMapYmax + m_cntMap2DInfo4EEG.m_fMe3dCntMapYmin) / 2.0;
	fSnsrCntz = (m_cntMap2DInfo4EEG.m_fMe3dCntMapZmax + m_cntMap2DInfo4EEG.m_fMe3dCntMapZmin) / 2.0;

	dSnsrDmnX = (m_cntMap2DInfo4EEG.m_fMe3dCntMapXmax - m_cntMap2DInfo4EEG.m_fMe3dCntMapXmin);
	dSnsrDmnY = (m_cntMap2DInfo4EEG.m_fMe3dCntMapYmax - m_cntMap2DInfo4EEG.m_fMe3dCntMapYmin);
	dSnsrDmnZ = (m_cntMap2DInfo4EEG.m_fMe3dCntMapZmax - m_cntMap2DInfo4EEG.m_fMe3dCntMapZmin);

	double dHeadSzDiameter = max(dSnsrDmnX, dSnsrDmnY); //(dSnsrDmnX > dSnsrDmnY) ? dSnsrDmnX : dSnsrDmnY;
	dHeadSzDiameter = max(dHeadSzDiameter, dSnsrDmnZ);

	if ((dHeadSzDiameter < 1) || (dHeadSzDiameter > 210)) { // 140
		CString s;
		s.Format(_T("Electrode array size may be out of range in typical EEG %f (1-210 mm)! Continue?"), dHeadSzDiameter);
		if (IDNO == AfxMessageBox(s, MB_YESNO)) {
			return false;
		}
	}
	return true;
	/*
	The spatial location of EEG electrodes: locating the best-fitting sphere relative to cortical anatomy.
	For each subject's electrode locations a best-fitting sphere was determined (79-87 mm radius, 6% average error).
	diameter = 158-- 174;

	Inches	Centimeters	Fitted	Easy Fit	Sized Stretch Fit	Stretch Fit/Adjustable				diameter
	21 1/4	54	6 3/4	Small (S)	Small/Medium (S/M)												17.18873385
	21 5/8	55	6 7/8																				17.50704374
	22	55.9	7	Medium (M)		One Size Fits Most												17.79352264
	22 3/8	56.8	7/1/2008		Medium/Large (M/L)												18.08000154
	22 3/4	57.8	7/1/2004	Large (L)															18.39831142
	23 1/8	58.7	7 3/8																			18.68479032
	23 1/2	59.7	7 1/2	XL	Large/XL (L/XL)														19.00310021
	23 7/8	60.6	7 5/8																			19.2895791
	24 1/4	61.6	7 3/4	XXL						19.60788899
	24 5/8	62.5	7 7/8							19.89436789
	25	63.5	8							20.21267777


	Head Circumference		Children's Hat Size
	Inches	Centimeters	Fitted	Easy Fitted	Stretch Fitted	Kids
	18 1/2	47				Infant				14.96056465
	19	48	6	XSM						15.27887454
	19 3/8	49.2	6 1/8	S			Toddler			15.6608464
	19 3/4	50.2	6 1/4		S/M					15.97915629
	20 1/8	51	6 3/8	M				Child		16.2338042
	20 1/2	52	6 1/2							16.55211408
	20 7/8	53	6 5/8	L	L/X				Youth	16.87042397
	21 1/4	54	6 3/4							17.18873385
	21 5/8	55	6 7/8	XL						17.50704374
	22	55.9	7							17.79352264

	*/
}

int CMeAcqTrial00SensorInfo::replaceDataChannlName(CString sOld, CString sNew, int nChnl, bool bRaw)
{
	if ((nChnl < 0) || (nChnl >= this->m_nTotalChannel)) {
		return -1;
	}
	if (!m_ppMDChannelxj) return -1;
	if (!m_ppMDChannelxj[nChnl]) return -1;
	return this->m_ppMDChannelxj[nChnl]->replaceDataChannlName(sOld, sNew, bRaw);
	/*return false;

	if(this->m_ppMDChannelxj[iC]->m_name.IsEmpty()) return "Unknown";
	return this->m_ppMDChannelxj[iC]->m_name;*/
}


CMEGSensorxj* CMeAcqTrial00SensorInfo::getMEGTrialSensorxj(int nChnl)
{
	if (-1 == nChnl) {
		nChnl = this->m_nCurntChannel;
	}
	if (nChnl < 0) return NULL;
	if (nChnl >= this->m_nTotalChannel) return NULL;
	if (!this->m_ppMDChannelxj) return NULL;
	return  this->m_ppMDChannelxj[nChnl]->getMEGSensorxj();

}

int CMeAcqTrial00SensorInfo::setMEGSensorAll(CMEGSensorxj* pMEGSensorxj, int nChnl)
{
	if (!pMEGSensorxj) return false;
	if (-1 == nChnl) {
		nChnl = this->m_nCurntChannel;
	}
	if (nChnl < 0) return false;
	if (nChnl >= this->m_nTotalChannel) return false;
	if (!this->m_ppMDChannelxj) return false;
	if (!this->m_ppMDChannelxj[nChnl]) return false;
	if (!this->m_ppMDChannelxj[nChnl]->isMEGChannel()) return false;
	if (!this->m_ppMDChannelxj[nChnl]->m_Geom.pMsns) {
		this->m_ppMDChannelxj[nChnl]->m_Geom.pMsns = new CMEGSensorxj();
		if (!this->m_ppMDChannelxj[nChnl]->m_Geom.pMsns) {
			return false;
		}
	}
	CMEGSensorxj* pMSns = (CMEGSensorxj*) this->m_ppMDChannelxj[nChnl]->m_Geom.pMsns;
	if (!pMSns) return false;
	*pMSns =  (*pMEGSensorxj);
	//*this->m_ppMDChannelxj[nChnl]->m_Geom.pMsns = (*pMEGSensorxj);

	return true;
}

int CMeAcqTrial00SensorInfo::setMEGSensorParameter(CMEGSensorxj* pMEGSensorxj, int nChnl)
{
	if (!pMEGSensorxj) return false;
	if (-1 == nChnl) {
		nChnl = this->m_nCurntChannel;
	}
	if (nChnl < 0) return false;
	if (nChnl >= this->m_nTotalChannel) return false;
	if (!this->m_ppMDChannelxj) return false;
	if (!this->m_ppMDChannelxj[nChnl]) return false;
	this->m_ppMDChannelxj[nChnl]->m_nChannelType = pMEGSensorxj->m_nChannelType;

	if ((pMEGSensorxj->m_nChannelType >= CHNL_TYPE_MEG_REF) && (pMEGSensorxj->m_nChannelType <= CHNL_TYPE_MEG_RESET)) {
		if (!this->m_ppMDChannelxj[nChnl]->m_Geom.pMsns) {
			this->m_ppMDChannelxj[nChnl]->m_Geom.pMsns = new CMEGSensorxj();
			if (!this->m_ppMDChannelxj[nChnl]->m_Geom.pMsns) {
				return false;
			}
		}
		CMEGSensorxj* pMSns = (CMEGSensorxj*) this->m_ppMDChannelxj[nChnl]->m_Geom.pMsns;
		if (!pMSns) return false;
		*pMSns = (*pMEGSensorxj);

		pMSns->setCoilsHead2work();//initialize it;
		m_ppMDChannelxj[nChnl]->m_nGeomType = GEOM_MEG_SNSR;
		return true;

	} else if ((pMEGSensorxj->m_nChannelType >= CHNL_TYPE_EEG_REF) && (pMEGSensorxj->m_nChannelType <= CHNL_TYPE_EEG_OVER_RANGE_FLAG)) {

		if (!this->m_ppMDChannelxj[nChnl]->m_Geom.pEetd) {
			this->m_ppMDChannelxj[nChnl]->m_Geom.pEetd = new CEEGelectrodexj();
			if (!this->m_ppMDChannelxj[nChnl]->m_Geom.pEetd) {
				return false;
			}
		}
		CEEGelectrodexj* pEetd = (CEEGelectrodexj*) this->m_ppMDChannelxj[nChnl]->m_Geom.pEetd;
		if (!pEetd) return false;
		for (int i = 0; i < 4; i++) {
			pEetd->m_dPos4[i] = pMEGSensorxj->m_dPos4[i];
			pEetd->m_dOrn4[i] = pMEGSensorxj->m_dOrn4[i];
		}
		m_ppMDChannelxj[nChnl]->m_nGeomType = GEOM_EEG_ELTD;
		return true;

	} else if ((pMEGSensorxj->m_nChannelType >= CHNL_TYPE_STIM) && (pMEGSensorxj->m_nChannelType <= CHNL_TYPE_STIM_DIGITAL)) {
		if (!this->m_ppMDChannelxj[nChnl]->m_Geom.pStimTrig) {
			this->m_ppMDChannelxj[nChnl]->m_Geom.pStimTrig = new CStimTrigxj();
			if (!this->m_ppMDChannelxj[nChnl]->m_Geom.pStimTrig) {
				return false;
			}
		}
		CStimTrigxj* pStim = (CStimTrigxj*) this->m_ppMDChannelxj[nChnl]->m_Geom.pStimTrig;
		if (!pStim) return false;
		pStim->m_sName = pMEGSensorxj->m_sNameRaw;
		m_ppMDChannelxj[nChnl]->m_nGeomType = GEOM_STIM_TRIG;
			return true;
	} else { //miscelleous;
		if (!this->m_ppMDChannelxj[nChnl]->m_Geom.pMisc) {
			this->m_ppMDChannelxj[nChnl]->m_Geom.pMisc = new CMisceSnsrxj();
			if (!this->m_ppMDChannelxj[nChnl]->m_Geom.pMisc ) {
				return false;
			}
		}
		CMisceSnsrxj* pMisc = (CMisceSnsrxj*) this->m_ppMDChannelxj[nChnl]->m_Geom.pMisc;
		if (!pMisc) return false;
 
		pMisc->m_sName = pMEGSensorxj->m_sNameRaw;
		m_ppMDChannelxj[nChnl]->m_nGeomType = GEOM_MSC_INFO;
		return true;

	}
	ASSERT(false);

	return false;
}

int CMeAcqTrial00SensorInfo::setMEGSensorName(CString& sRaw, CString& sShow, int nChnl)
{
	if (-1 == nChnl) {
		nChnl = this->m_nCurntChannel;
	}
	if (nChnl < 0) return false;
	if (nChnl >= this->m_nTotalChannel) return false;
	if (!this->m_ppMDChannelxj) return false;

	this->m_ppMDChannelxj[nChnl]->m_sNameRaw = sRaw;
	this->m_ppMDChannelxj[nChnl]->m_sNameShow = sShow;

	return true;
}




double CMeAcqTrial00SensorInfo::getReferenceSensorGain(CString sSnsrName)
{
	int nChannel = this->m_nTotalChannel;
	for (int c = 0; c < nChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		CString sName = m_ppMDChannelxj[c]->m_sNameShow;//m_snsr.getSensorName();
		if (-1 != sSnsrName.Find(sName)) {//find it;
			//if(!this->m_ppMDChannelxj[c]->getMEGSensorxj(false)) continue;
			if (!this->m_ppMDChannelxj[c]->getMEGSensorxj()) continue;
			return this->m_ppMDChannelxj[c]->getMEGSensorxj()->sensorGain();
			//return true;
		}
	}
	return false;
}

CMeAcgChannelxj* CMeAcqTrial00SensorInfo::getChannelPt4Name(CString sSensorName)
{
	int nChannel = this->m_nTotalChannel;
	for (int c = 0; c < nChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		CString sSnsrName = m_ppMDChannelxj[c]->m_sNameShow;//m_snsr.getSensorName();
		//if(-1 != m_ppMDChannelxj[c]->getSensorTypeName().Find(sSnsrName)){//find it;
		if (-1 != sSensorName.Find(sSnsrName)) {//find it;
			return this->m_ppMDChannelxj[c];
		}
	}

	return NULL;
}

int CMeAcqTrial00SensorInfo::findSensorGradOrderNo(CString sSensorName)
{
	int nChannel = this->m_nTotalChannel;
	for (int c = 0; c < nChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		CString sSnsrName = m_ppMDChannelxj[c]->m_sNameShow;//m_snsr.getSensorName();
		//TRACE(_T("%s -> %s \n"), sSnsrName,sSensorName);
		//if(-1 != sSnsrName.Find(sSensorName)){//find it;
		if (-1 != sSensorName.Find(sSnsrName)) {//find it;
			CMEGSensorxj* pSns = m_ppMDChannelxj[c]->getMEGSensorxj();
			if (pSns) {
				pSns->getGradOrderNo();
			}
		}
	}

	return -1;
}

CMeAcgChannelxj* CMeAcqTrial00SensorInfo::findChannel4SensorName(CString sSensorName)
{
	int nChannel = this->m_nTotalChannel;
	for (int c = 0; c < nChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		CString sSnsrName = m_ppMDChannelxj[c]->m_sNameShow;//m_snsr.getSensorName();
		//TRACE(_T("%s -> %s \n"), sSnsrName,sSensorName);
		//if(-1 != sSnsrName.Find(sSensorName)){//find it;
		if (-1 != sSensorName.Find(sSnsrName)) {//find it;
			return this->m_ppMDChannelxj[c];//->m_snsr.getGradOrderNo();
		}
	}

	return NULL;
}

int CMeAcqTrial00SensorInfo::getChannelID4Name(CString sSensorName)
{
	int nChannel = this->m_nTotalChannel;
	for (int c = 0; c < nChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		CString sSnsrName = m_ppMDChannelxj[c]->m_sNameShow;//m_snsr.getSensorName();
		//TRACE(_T("%s -> %s \n"), sSnsrName,sSensorName);
		//if(-1 != sSnsrName.Find(sSensorName)){//find it;
		if (-1 != sSensorName.Find(sSnsrName)) {//find it;
			return  c;//this->m_ppMDChannelxj[c];//->m_snsr.getGradOrderNo();
		}
	}

	return -1;
}

int CMeAcqTrial00SensorInfo::isMEGChannel(int nID)//, bool bExcludeBadchannel)
{
	if (m_nTotalChannel <= 0) return false;
	if (!m_ppMDChannelxj) return false;
	if (nID == -1) {
		nID = this->m_nCurntChannel;
	}
	if (nID < 0) return false;// nID = 0;
	if (nID >= m_nTotalChannel) return false;// nID =

	return m_ppMDChannelxj[nID]->isMEGChannel();
	//this is compatible to:  getTotalMEGChannel(void)
	//if(bExcludeBadchannel){
	//	if(!this->m_ppMDChannelxj[nID]->m_bGoodChannel) false;
	//}

	//if((CHNL_TYPE_MEG_REF <= this->m_ppMDChannelxj[nID]->m_nChannelType) &&
	//	(CHNL_TYPE_MEG_RESET >=  this->m_ppMDChannelxj[nID]->m_nChannelType)){
	//		return true;
	//}

	//return false;
}


int CMeAcqTrial00SensorInfo::isEEGChannel(int nID)//, bool bExcludeBadchannel)
{
	if (m_nTotalChannel <= 0) return false;
	if (!m_ppMDChannelxj) return false;
	if (nID == -1) {
		nID = this->m_nCurntChannel;
	}
	if (nID < 0) return false;// nID = 0;
	if (nID >= m_nTotalChannel) return false;// nID =

	return m_ppMDChannelxj[nID]->isEEGChannel();
	//this is compatible to:  getTotalMEGChannel(void)
	//if(bExcludeBadchannel){
	//	if(!this->m_ppMDChannelxj[nID]->m_bGoodChannel) false;
	//}

	//if((CHNL_TYPE_MEG_REF <= this->m_ppMDChannelxj[nID]->m_nChannelType) &&
	//	(CHNL_TYPE_MEG_RESET >=  this->m_ppMDChannelxj[nID]->m_nChannelType)){
	//		return true;
	//}

	return false;
}

int CMeAcqTrial00SensorInfo::setEegElectrodePosStd(BOOL bsilent, int nType)
{
	CMeAcgChannelxj **ppChnl = this->m_ppMDChannelxj;
	if (!ppChnl) return false;
	int nTotal = 0;
	for (int i = 0; i < m_nTotalChannel; i++) {
		if (!ppChnl[i])	return false;
		if (!ppChnl[i]->isEEGChannel()) continue;
		CEEGelectrodexj* pElectrode = ppChnl[i]->getEegElectrode(false);
		if (!pElectrode) return false;
		if (!pElectrode->m_bSetName) {
			pElectrode->m_sGivenName = ppChnl[i]->m_sNameShow;
			pElectrode->m_bSetName = true;
		}

		int nFind = -1;
		switch (nType) {
			case  ELECTRODE_POSITION_TYPE_ME56:
				nFind = pElectrode->findPosMe();
				break;
			default:
				nFind = pElectrode->findPosEasyCap74();
		}

		//process results;
		if (-1 == nFind) {
			nFind = pElectrode->findAll();
		}
		if (-1 == nFind) {
			CString s;
			s.Format(_T("Find standard position for %s error"), pElectrode->m_sGivenName);
			if (!bsilent) {
				AfxMessageBox(s);
			} else {
				TRACE(s + _T("\n"));
			}
		} else {
			ppChnl[i]->setChannelType(pElectrode->m_nElectrodeType);
			pElectrode->m_bSetLocation = true;
			nTotal++;
		}
	}

	return nTotal;
}
