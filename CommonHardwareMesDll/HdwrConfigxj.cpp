#include "stdafx.h"
#include "HdwrConfigxj.h"


CHdwrConfigxj::CHdwrConfigxj()
{
}


CHdwrConfigxj::~CHdwrConfigxj()
{
}


int CHdwrConfigxj::manageInitInfo(int nSet)
{
	if (m_sSectionHdwrModel.IsEmpty()) return false;

	CWinApp* pApp = AfxGetApp();
	if (!pApp) {
		AfxMessageBox(_T("Get App error!?"));
		return false;
	}
 	CString sDriverName = _T("DRIVER_NAME");
 	CString sDriverType = _T("DRIVER_TYPE");
  	CString sDriverUid = _T("DRIVER_UID");

 	CString sHdwrName = _T("HARDWARE_NAME");
 	CString sHdwrType = _T("HARDWARE_TYPE");
  	CString sHdwrUid = _T("HARDWARE_UID");
	CString sDefault;

	if (nSet) {

		//driver;
		if (!m_sDriverTypeName.IsEmpty()) {
			pApp->WriteProfileString(m_sSectionHdwrModel, sDriverName, m_sDriverTypeName);
 		}
		if ((m_nDriverType > ACQ_DRIVER_INVALIDE) && (m_nDriverType < ACQ_DRIVER_NOT_IMPLEMENT)) {
			pApp->WriteProfileInt(m_sSectionHdwrModel, sDriverType, (int) m_nDriverType);
			pApp->WriteProfileInt(m_sSectionHdwrModel, sDriverUid, m_nDriverID);
 		}


		//device;
		if (!m_sDeviceTypeName.IsEmpty()) {
			pApp->WriteProfileString(m_sSectionHdwrModel, sHdwrName, m_sDeviceTypeName);
 		}
		if ((m_nDeviceType > HDWR_MODE_INVALIDE) && (m_nDeviceType < HDWR_MODE_NOT_IMPLEMENT)) {
			pApp->WriteProfileInt(m_sSectionHdwrModel, sHdwrType, (int)m_nDeviceType);
			pApp->WriteProfileInt(m_sSectionHdwrModel, sHdwrUid, m_nDeviceID);
 		}
 
 		return 2;
	} else {

		//driver;
		m_sDriverTypeName = pApp->GetProfileString(m_sSectionHdwrModel, sDriverName, sDefault);
		m_nDriverType = (ACQ_DRIVER_TYP)pApp->GetProfileInt(m_sSectionHdwrModel, sDriverType, ACQ_DRIVER_INVALIDE);
		m_nDriverID = pApp->GetProfileInt(m_sSectionHdwrModel, sDriverUid, 0);

		//device;
		m_sDeviceTypeName = pApp->GetProfileString(m_sSectionHdwrModel, sHdwrName, sDefault);
		m_nDeviceType = (DEVICE_LINK_TYPE)pApp->GetProfileInt(m_sSectionHdwrModel, sHdwrType, HDWR_MODE_INVALIDE);
 		m_nDeviceID = pApp->GetProfileInt(m_sSectionHdwrModel, sHdwrUid, 0);

		//check
		if (m_sDriverTypeName.IsEmpty()) {
			TRACE("No driver name! \n"); // return false;
		}
		if ((m_nDriverType <= ACQ_DRIVER_INVALIDE) && (m_nDriverType >= ACQ_DRIVER_NOT_IMPLEMENT)) {
			TRACE("Driver type is not supported \n"); // return false;
		}

		if (m_sDeviceTypeName.IsEmpty()) {
			TRACE("No device type name! \n"); //return false;
		}
		if ((m_nDeviceType <= HDWR_MODE_INVALIDE) || (m_nDeviceType >= HDWR_MODE_NOT_IMPLEMENT)) {
			TRACE("Device type is not supported \n");// return false;
		}
		return 1;
	}

	return 0;

}


int CHdwrConfigxj::virtualDevice()
{
	m_sDriverTypeName.Empty();
	m_nDriverType = ACQ_DRIVER_VIRTUAL;
	m_nDeviceID = 0;


	m_sDeviceTypeName.Empty();
	m_nDeviceType = HDWR_VIRT_MEG19S2R;
	m_nDeviceID = 0;

	return true;
}


CHdwrConfigxj& CHdwrConfigxj::operator=(const CHdwrConfigxj& hdwrConfig)
{
	m_sSectionHdwrModel = hdwrConfig.m_sSectionHdwrModel;//this is set by each devicetype;

	m_sDriverTypeName = hdwrConfig.m_sDriverTypeName;
	m_nDriverType = hdwrConfig.m_nDriverType;
	m_nDriverID = hdwrConfig.m_nDriverID;

	m_sDeviceTypeName = hdwrConfig.m_sDeviceTypeName;
	 m_nDeviceType = hdwrConfig.m_nDeviceType;
	 m_nDeviceID = hdwrConfig.m_nDeviceID;

	//dynamic change during run time?
	m_bIsValid = hdwrConfig.m_bIsValid;
	m_bIsEnabled = hdwrConfig.m_bIsEnabled;

	return *this;
}
