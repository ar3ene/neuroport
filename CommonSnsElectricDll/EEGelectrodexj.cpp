#include "stdafx.h"
#include "EEGelectrodexj.h"
#include "DlgSnsElectrodGeom.h"

CEEGelectrodexj::CEEGelectrodexj(void)
{
}
CEEGelectrodexj::CEEGelectrodexj(const char* name, double theta, double phi)
{
	CEEGelectrode::CEEGelectrode(CString(name),theta,phi);
}
CEEGelectrodexj::~CEEGelectrodexj(void)
{
}

CEEGelectrodexj& CEEGelectrodexj::operator=(const CEEGelectrodexj& ei)
{
	m_nGeomType = ei.m_nGeomType;

	m_sHardwareName = ei.m_sHardwareName;
	m_sGivenName=ei.m_sGivenName;
	m_sReferenceName = ei.m_sReferenceName;

	m_dEEGImpedance=ei.m_dEEGImpedance;
	m_nPin=ei.m_nPin;
	m_nElectrodeType = ei.m_nElectrodeType;
	m_nChannelType = ei.m_nChannelType;

	m_bSetName = ei.m_bSetName;
	m_bSetLocation = ei.m_bSetLocation;

	for(int i=0; i < 4; i++){
		m_dPos4[i] =  ei.m_dPos4[i];
		m_dOrn4[i] =  ei.m_dOrn4[i];
		m_dLocalSphere4[i] = ei.m_dLocalSphere4[i];
	}

	m_dTheta = ei.m_dTheta;
	m_dPhi = ei.m_dPhi;

	m_nIeegGridStripID = ei.m_nIeegGridStripID;
	m_nSeegProbeID = ei.m_nSeegProbeID;
	m_nConnectID = ei.m_nConnectID;

	return *this;
}


int CEEGelectrodexj::setupElectrode()
{
	//show window for editing
	CDlgSnsElectrodGeom msopm;
	msopm.m_pElectrode = this;
	if (IDOK == msopm.DoModal()) {

		return true;
	}
	return false;

}
