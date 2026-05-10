#include "stdafx.h"
#include "HdwrConfig.h"


CHdwrConfig::CHdwrConfig()
	: m_sDeviceTypeName(_T(""))
	, m_sDriverTypeName(_T(""))
	, m_nDriverType(ACQ_DRIVER_NOT_IMPLEMENT)
	, m_nDriverID(0)
{
	init();
}


CHdwrConfig::~CHdwrConfig()
{
}


int CHdwrConfig::init()
{
	m_sSectionHdwrModel.Empty();

	m_sDriverTypeName.Empty();
	m_nDriverType = ACQ_DRIVER_INVALIDE;
	m_nDeviceID = 0;


	m_sDeviceTypeName.Empty();
	m_nDeviceType = HDWR_MODE_INVALIDE;
	m_nDeviceID = 0;

	m_bIsValid = false;
	m_bIsEnabled = false;

	return true;
}


int CHdwrConfig::isDeviceValide()
{
	if ((HDWR_MODE_INVALIDE >= m_nDeviceType) ||
		(HDWR_MODE_NOT_IMPLEMENT <= m_nDeviceType)) {
		TRACE("Device '%s' is not supported!?", m_sDeviceTypeName);
		return false;
	}


	return true;
}


int CHdwrConfig::isDriverValide()
{
	if ((ACQ_DRIVER_INVALIDE >= m_nDriverType) ||
		(ACQ_DRIVER_NOT_IMPLEMENT <= m_nDriverType)) {
		TRACE("Driver'%s' is not supported!?", m_sDriverTypeName);
		return false;
	}

	return true;
}


int CHdwrConfig::isDriverDeviceValide()
{
	if (!isDriverValide()) return false;
	if (!isDeviceValide()) return false;
	switch (m_nDriverType) {
		case ACQ_DRIVER_VIRTUAL:
			if((m_nDeviceType >= HDWR_VIRT_MEG19S2R)
				   && (m_nDeviceType <= HDWR_VIRT_EEG19C2R)) {
				return true;
			}
			break;
		case ACQ_DRIVER_OPENBCICOM:
			if ((m_nDeviceType >= HDWR_COM_OPENBCI_CYTON)
				&& (m_nDeviceType <= HDWR_COM_OPENBCI_DAISY)) {
				return true;
			}
			break;
		case ACQ_DRIVER_OPENBCIWIFI:
			if ((m_nDeviceType >= HDWR_COM_OPENBCI_CYTON)
				&& (m_nDeviceType <= HDWR_COM_OPENBCI_DAISY)) {
				return true;
			}
			break;
		case ACQ_DRIVER_QUSPIN:
			if ((m_nDeviceType >= HDWR_COM_QUSPIN_MAGSNS)
				&& (m_nDeviceType <= HDWR_COM_QUSPIN_MAGSNS)) {
				return true;
			}
			break;
		default:
			return false;//shall not happen!
	}
	return false;
}
