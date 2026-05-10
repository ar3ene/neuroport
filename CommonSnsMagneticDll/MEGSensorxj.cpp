#include "stdafx.h"
#include "megsensorxj.h"
#include "DlgMegSnsOpmSetup.h"

CMEGSensorxj::CMEGSensorxj(void)
{
}

CMEGSensorxj::~CMEGSensorxj(void)
{
}

CMEGSensorxj& CMEGSensorxj::operator =(const CMEGSensorxj &snsr)
{
	m_nGeomType = snsr.m_nGeomType;

	this->m_nBkup = snsr.m_nBkup;
	this->m_sNameRaw = snsr.m_sNameRaw;
	this->m_sNameShow = snsr.m_sNameShow;
	this->m_sNameType = snsr.m_sNameType;

	this->m_nChannelType = snsr.m_nChannelType;
	this->m_nSnsrType = snsr.m_nSnsrType;
	this->m_nSnsrIndex = snsr.m_nSnsrIndex; //type id;

	for(int i=0; i < 4; i++){
		this->m_dPos4[i] = snsr.m_dPos4[i];//sensor location is allocated for use;
		this->m_dOrn4[i] = snsr.m_dOrn4[i];//sensor orientation is allocated for use;
		this->m_dLocalSphere4[i] = snsr.m_dLocalSphere4[i];	// local sphere origin for sensor for source estimation;
 	}

	this->m_bW12Evaluat = snsr.m_bW12Evaluat;
	this->m_nW12Pts =  snsr.m_nW12Pts;
	this->m_nIntOrder = snsr.m_nIntOrder;
	for (int i = 0; i < 12; i++) {
		this->m_dW12[i] =  snsr.m_dW12[i];
	}

	//hardware
	m_nHdwMode = snsr.m_nHdwMode;
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (snsr.m_hdwMode.pSquid) {
				if (!m_hdwMode.pSquid) {
					m_hdwMode.pSquid = new CMegSquidxj();
				}
				if (m_hdwMode.pSquid) {
					(*m_hdwMode.pSquid) = (*snsr.m_hdwMode.pSquid);
				}
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (snsr.m_hdwMode.pOpm) {
				if (!m_hdwMode.pOpm) {
					m_hdwMode.pOpm = new CMegOpmxj();
				}
				if (m_hdwMode.pOpm) {
					(*m_hdwMode.pOpm) = (*snsr.m_hdwMode.pOpm);
				}
			}
			break;
		default:
			TRACE("Not supported sensor hardware!? \n");
 	}


	return *this;
}

int CMEGSensorxj::setSensorParameters(CMEGSensorxj* pMEGSensorxj)
{
	if(!pMEGSensorxj) return false;
	*this = (*pMEGSensorxj);

	m_nHdwMode = pMEGSensorxj->m_nHdwMode;
	switch (m_nHdwMode) {
		case MESNS_HDW_MODE_SQUID:
			if (pMEGSensorxj->m_hdwMode.pSquid) {
				if (!m_hdwMode.pSquid) {
					m_hdwMode.pSquid = new CMegSquidxj();
				}
				if (m_hdwMode.pSquid) {
					(*m_hdwMode.pSquid) = (*pMEGSensorxj->m_hdwMode.pSquid);
				}
			}
			break;
		case MESNS_HDW_MODE_OPM:
			if (pMEGSensorxj->m_hdwMode.pOpm) {
				if (!m_hdwMode.pOpm) {
					m_hdwMode.pOpm = new CMegOpmxj();
				}
				if (m_hdwMode.pOpm) {
					(*m_hdwMode.pOpm) = (*pMEGSensorxj->m_hdwMode.pOpm);
				}
			}
			break;
		default:
			TRACE("Not supported sensor hardware!? \n");
	}

 	return true;


 //	for(int i=0; i < MAX_COILS4SQUIDSNS; i++){
 //		this->m_megCoilWork[i] = pMEGSensorxj->m_megCoilHead[i];// coil turn issues;
	//	this->m_megCoilWork[i].orient2DirXYZW_VctXYRD();
	//	//TRACE(_T("%d %f \n"), this->m_megCoilWork[i].m_nNumTurns,this->m_megCoilWork[i].m_dArea);
	//}


}


int CMEGSensorxj::setupSensorOpm()
{
	//check init
	if (MESNS_HDW_MODE_SQUID == m_nHdwMode) {
		if (IDYES == AfxMessageBox(_T("Only OPM editable! Delete the SQUID mode?"), MB_YESNO)) {
			if (m_hdwMode.pSquid) {
				delete m_hdwMode.pSquid;
				m_hdwMode.pSquid = NULL;
			}
		} else {
			return false;
		}
 	}
 
	if (!m_hdwMode.pOpm) {
		m_hdwMode.pOpm = new CMegOpmxj();
		if (!m_hdwMode.pOpm) {
			AfxMessageBox(_T("Making OPM Sensor error"));
			return false;
		}
	}

	if (m_hdwMode.pOpm->m_nTotalOpms < 1) {
		m_hdwMode.pOpm->checkInitVapors(1);
	}

	m_nHdwMode = MESNS_HDW_MODE_OPM;
 
	//show window for editing
	CDlgMegSnsOpmSetup msopm;
	msopm.m_pMEGSensor = this;
	if (IDOK == msopm.DoModal()) {

		return true;
	}

	return false;
}
