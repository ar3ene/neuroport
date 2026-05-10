#include "stdafx.h"
#include "MeAcqData01Localize01Meg.h"


CMeAcqData01Localize01Meg::CMeAcqData01Localize01Meg()
{
}


CMeAcqData01Localize01Meg::~CMeAcqData01Localize01Meg()
{
}


CFiducialxj* CMeAcqData01Localize01Meg::getFidWorkMeg(void)
{
	return &this->m_hdLocatMeg.m_wkFidsHead;
}


CFiducialxj* CMeAcqData01Localize01Meg::getFidDewarStd(void)
{
	return &this->m_hdLocatMeg.m_stdFidsDewar;
}
CFiducialxj* CMeAcqData01Localize01Meg::getFidDewarMsr(void)
{
	return &this->m_hdLocatMeg.m_msrFidsDewar;
}
CFiducialxj* CMeAcqData01Localize01Meg::getFidHeadMsr(void)
{
	return &this->m_hdLocatMeg.m_msrFidsHead;
}
int CMeAcqData01Localize01Meg::initDefaultHeadLocalizationParams(void)
{
	return this->m_hdLocatMeg.initDefaultHeadLocalParams();
}

CString CMeAcqData01Localize01Meg::headCoilChannelName(int coil, int index)
{
	//stringstream 				chanName;
	//   	
	//chanName.str( "" );
	//   	
	// 	if ( coil < 8 && index < 9 )
	//  	{
	//  		chanName << "HLC";
	//  		chanName.width(3);
	//  		chanName.fill('0');
	//  		chanName << coil;
	//  		chanName << index;
	//  	}
	//  	
	// 	return chanName.str();

	return _T("Unknown");
}

CHeadLocalizationxj* CMeAcqData01Localize01Meg::getHeadLocationDataset(void)
{
	return &this->m_hdLocatMeg;
}

int CMeAcqData01Localize01Meg::setFidHeadMeasure2work(void)
{
	this->m_hdLocatMeg.m_wkFidsHead = m_hdLocatMeg.m_msrFidsHead;

	return true;
}

int CMeAcqData01Localize01Meg::setFidDewarMeasure2work(void)
{
	this->m_hdLocatMeg.m_wkFidsHead = m_hdLocatMeg.m_msrFidsDewar;

	return true;
}

int CMeAcqData01Localize01Meg::setFidDewarStandard2work(void)
{
	this->m_hdLocatMeg.m_wkFidsHead = m_hdLocatMeg.m_stdFidsDewar;

	return true;
}

int CMeAcqData01Localize01Meg::setSnsFidDewar2work(int nTrial, bool bAllTril)
{
	//the sensors do not have standard position, just use dewar 
	if (bAllTril) {
		for (int t = 0; t < this->m_nTotalTrial; t++) {
			CMeAcqTrialxj* pTril = this->getTrialRecord(t);
			if (!pTril) continue;
			int nTC = pTril->getTotalChannel();
			CMeAcgChannelxj **chdt = pTril->getAllChannelPt();
			for (int c = 0; c < nTC; c++) {
				if (!chdt[c]) continue;
				CMEGSensorxj* pSns = chdt[c]->getMEGSensorxj();
				if (!pSns) continue;
				pSns->setCoilsDewar2work();
			}
		}
		this->setFidDewarStandard2work();
	} else {
		if (-1 == nTrial) {
			nTrial = this->m_nCurntTrial;
		}
		CMeAcqTrialxj* pTril = this->getTrialRecord(nTrial);
		if (!pTril) return false;
		int nTC = pTril->getTotalChannel();
		CMeAcgChannelxj **chdt = pTril->getAllChannelPt();
		for (int c = 0; c < nTC; c++) {
			if (!chdt[c]) continue;
			CMEGSensorxj* pSns = chdt[c]->getMEGSensorxj();
			if (!pSns) continue;
			pSns->setCoilsDewar2work();
		}
		this->setFidDewarStandard2work();
	}

	return true;
}
int CMeAcqData01Localize01Meg::setSnsFidDewarStd2work(int nTrial, bool bAllTril)
{
	//set coil;
	if (bAllTril) {
		for (int t = 0; t < this->m_nTotalTrial; t++) {
			CMeAcqTrialxj* pTril = this->getTrialRecord(t);
			if (!pTril) continue;
			int nTC = pTril->getTotalChannel();
			CMeAcgChannelxj **chdt = pTril->getAllChannelPt();
			for (int c = 0; c < nTC; c++) {
				if (!chdt[c]) continue;
				CMEGSensorxj* pSns = chdt[c]->getMEGSensorxj();
				if (!pSns) continue;
				pSns->setCoilsDewar2work();
			}
		}
		this->setFidDewarMeasure2work();
	} else {
		if (-1 == nTrial) {
			nTrial = this->m_nCurntTrial;
		}
		CMeAcqTrialxj* pTril = this->getTrialRecord(nTrial);
		if (!pTril) return false;
		int nTC = pTril->getTotalChannel();
		CMeAcgChannelxj **chdt = pTril->getAllChannelPt();
		for (int c = 0; c < nTC; c++) {
			if (!chdt[c]) continue;
			CMEGSensorxj* pSns = chdt[c]->getMEGSensorxj();
			if (!pSns) continue;
			pSns->setCoilsDewar2work();
		}
		this->setFidDewarMeasure2work();
	}

	return true;
}
int CMeAcqData01Localize01Meg::setSnsFidHead2work(int nTrial, bool bAllTril)
{
	if (bAllTril) {
		for (int t = 0; t < this->m_nTotalTrial; t++) {
			CMeAcqTrialxj* pTril = this->getTrialRecord(t);
			if (!pTril) continue;
			int nTC = pTril->getTotalChannel();
			CMeAcgChannelxj **chdt = pTril->getAllChannelPt();
			for (int c = 0; c < nTC; c++) {
				if (!chdt[c]) continue;
				CMEGSensorxj* pSns = chdt[c]->getMEGSensorxj();
				if (!pSns) continue;
				pSns->setCoilsHead2work();
				pSns->sensorGain();
			}
		}
		this->setFidHeadMeasure2work();
	} else {
		if (-1 == nTrial) {
			nTrial = this->m_nCurntTrial;
		}
		CMeAcqTrialxj* pTril = this->getTrialRecord(nTrial);
		if (!pTril) return false;
		int nTC = pTril->getTotalChannel();
		CMeAcgChannelxj **chdt = pTril->getAllChannelPt();
		for (int c = 0; c < nTC; c++) {
			if (!chdt[c]) continue;
			CMEGSensorxj* pSns = chdt[c]->getMEGSensorxj();
			if (!pSns) continue;
			pSns->setCoilsHead2work();
			pSns->sensorGain();
		}
		this->setFidHeadMeasure2work();
	}

	return true;
}

int CMeAcqData01Localize01Meg::resetROIDewar(void)
{

	this->m_dROIdewar[0] = -90;
	this->m_dROIdewar[1] = 90;
	this->m_dROIdewar[2] = 20;
	this->m_dROIdewar[3] = 120;
	this->m_dROIdewar[4] = -100;
	this->m_dROIdewar[5] = 100;

	return true;
}

int CMeAcqData01Localize01Meg::setROIDewar(double x1, double x2, double y1, double y2, double z1, double z2)
{
	this->m_dROIdewar[0] = x1;
	this->m_dROIdewar[1] = x2;
	this->m_dROIdewar[2] = y1;
	this->m_dROIdewar[3] = y2;
	this->m_dROIdewar[4] = z1;
	this->m_dROIdewar[5] = z2;
	this->m_dROIdewar[6] = m_dROIdewar[1] - m_dROIdewar[0];
	this->m_dROIdewar[7] = m_dROIdewar[3] - m_dROIdewar[2];
	this->m_dROIdewar[8] = m_dROIdewar[5] - m_dROIdewar[4];

	return true;
}

int CMeAcqData01Localize01Meg::getROIDewar(double& x1, double& x2, double& y1, double& y2, double& z1, double& z2)
{

	x1 = this->m_dROIdewar[0];
	x2 = this->m_dROIdewar[1];
	y1 = this->m_dROIdewar[2];
	y2 = this->m_dROIdewar[3];
	z1 = this->m_dROIdewar[4];
	z2 = this->m_dROIdewar[5];

	return true;
}

int CMeAcqData01Localize01Meg::resetSnsFidCoordinate2work(int nTrial, bool bAllTrl)
{
	switch (this->m_hdLocatMeg.m_nFidWorkMode) {
		case FIDWORK_STD:
			return this->setSnsFidDewarStd2work(nTrial, bAllTrl);
			break;
		case FIDWORK_DEWAR:
			return this->setSnsFidDewar2work(nTrial, bAllTrl);
			break;
		case FIDWORK_HEAD:
			return this->setSnsFidHead2work(nTrial, bAllTrl);
			break;
		default:
			ASSERT(false);
			return false;
	}
	return true;
}
