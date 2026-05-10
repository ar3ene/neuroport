// CDlgMeAcq03Hardware.cpp : implementation file
//

#include "pch.h"
#include "MeAcq.h"
#include "CDlgMeAcq03Hardware.h"
#include "afxdialogex.h"


// CDlgMeAcq03Hardware dialog

IMPLEMENT_DYNAMIC(CDlgMeAcq03Hardware, CDlgMeAcq02Process)

CDlgMeAcq03Hardware::CDlgMeAcq03Hardware(CWnd* pParent /*=nullptr*/)
	: CDlgMeAcq02Process(pParent) //(IDD_MEACQX, pParent)
{

}

CDlgMeAcq03Hardware::~CDlgMeAcq03Hardware()
{
}

void CDlgMeAcq03Hardware::DoDataExchange(CDataExchange* pDX)
{
	CDlgMeAcq02Process::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgMeAcq03Hardware, CDlgMeAcq02Process)
	ON_COMMAND(ID_HARDWARE_CHANNELMANAGER, &CDlgMeAcq03Hardware::OnHardwareChannelmanager)
	ON_COMMAND(ID_VIRTUALSYSTEM_OPM21CMEGSYSTEM, &CDlgMeAcq03Hardware::OnVirtualsystemOpm21cmegsystem)
	ON_COMMAND(ID_VIRTUALSYSTEM_WIRELESS21CEEGSYSTEM, &CDlgMeAcq03Hardware::OnVirtualsystemWireless21ceegsystem)
	ON_COMMAND(ID_VIEW_SETUPSIMULATIONSIGNAL, &CDlgMeAcq03Hardware::OnViewSetupsimulationsignal)

	ON_COMMAND(ID_OPENBCI_CYTON, &CDlgMeAcq03Hardware::OnOpenbciCyton)
	ON_COMMAND(ID_OPENBCI_DAISY, &CDlgMeAcq03Hardware::OnOpenbciDaisy)
	ON_COMMAND(ID_OPENBCI_SETUPOPENBCIDAISY, &CDlgMeAcq03Hardware::OnOpenbciSetupopenbciDaisy)
	ON_COMMAND(ID_HARDWARE_SERIALPORTMANAGER, &CDlgMeAcq03Hardware::OnHardwareSerialportmanager)
	ON_COMMAND(ID_CONNECT_SHOWSERIALPORTMANAGER, &CDlgMeAcq03Hardware::OnConnectShowserialportmanager)
	ON_COMMAND(ID_QUSPIN_QZFMSENSORARRAY, &CDlgMeAcq03Hardware::OnQuspinQzfmsensorarray)
	ON_COMMAND(ID_QUSPIN_SETUPQZFMMAGNETOMETERS, &CDlgMeAcq03Hardware::OnQuspinSetupqzfmmagnetometers)
	ON_COMMAND(ID_DEVICES_SEARCHHARDWAREINBACKGROUND, &CDlgMeAcq03Hardware::OnDevicesSearchhardwareinbackground)
	ON_COMMAND(ID_OPENBCI_SETUP8CHANNELCYTON, &CDlgMeAcq03Hardware::OnOpenbciSetup8channelcyton)
	ON_COMMAND(ID_OPENBCI_CYTON8WEEGSYSTEM, &CDlgMeAcq03Hardware::OnOpenbciCyton8weegsystem)
	ON_COMMAND(ID_OPENBCI_SETUPCYTON8WEEGSYSTEM, &CDlgMeAcq03Hardware::OnOpenbciSetupcyton8weegsystem)
	ON_COMMAND(ID_OPENBCI_DAISY16WEEGSYSTEM, &CDlgMeAcq03Hardware::OnOpenbciDaisy16weegsystem)
	ON_COMMAND(ID_OPENBCI_SETUPDAISY16WEEGSYSTEM, &CDlgMeAcq03Hardware::OnOpenbciSetupdaisy16weegsystem)
	ON_COMMAND(ID_NATIONALINSTRUMENTS_NI9205DAQ, &CDlgMeAcq03Hardware::OnNationalinstrumentsEegUnipolar32)
	ON_COMMAND(ID_NATIONALINSTRUMENTS_SETUPNIDEVICES, &CDlgMeAcq03Hardware::OnNationalinstrumentsSetupNiDeviceEeg32)
	ON_COMMAND(ID_NATIONALINSTRUMENTS_EEGBIPOLAR16, &CDlgMeAcq03Hardware::OnNationalinstrumentsEegbipolar16)
	ON_COMMAND(ID_NATIONALINSTRUMENTS_SETUPNIDEVICEFOREEG16, &CDlgMeAcq03Hardware::OnNationalinstrumentsSetupnideviceforeeg16)
	ON_COMMAND(ID_NATIONALINSTRUMENTS_MEG32, &CDlgMeAcq03Hardware::OnNationalinstrumentsMeg32)
	ON_COMMAND(ID_NATIONALINSTRUMENTS_SETUPNIDEVICEFORMEG32, &CDlgMeAcq03Hardware::OnNationalinstrumentsSetupnideviceformeg32)
	ON_COMMAND(ID_NATIONALINSTRUMENTS_MEG16, &CDlgMeAcq03Hardware::OnNationalinstrumentsMeg16)
	ON_COMMAND(ID_NATIONALINSTRUMENTS_SETUPNIDEVICEFORMEG16, &CDlgMeAcq03Hardware::OnNationalinstrumentsSetupnideviceformeg16)
	ON_COMMAND(ID_NBCIBO_SENSORARRAY, &CDlgMeAcq03Hardware::OnNbciboSensorarray)
	ON_COMMAND(ID_NBCIBO_SETUPMAGNETOMETERS, &CDlgMeAcq03Hardware::OnNbciboSetupmagnetometers)

END_MESSAGE_MAP()



void CDlgMeAcq03Hardware::OnDevicesSearchhardwareinbackground()
{
	//need these to solve the problems in creating dialog in background thread
	//CAcqDriverxj::setInfoErr(_T("QuSpinZFMs \n\n"));
	//CAcqDriverxj::setInfoStatus(_T("QuSpinZFMs \n\n"));
	//CAcqDriverxj::setSnsData(_T("QuSpinZFMs \n\n"));
	//CAcqDriverxj::showError();
	//CAcqDriverxj::showStatus();
	//CAcqDriverxj::setSnsData(_T("QuSpinZFMs \n\n"));

	//autoDetectHdwr();//m_staticAcqView.

	//m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	//m_staticAcqView.Invalidate();

	/*
	There is problem to search hardware in background because the setup dialog
	*/
}


void CDlgMeAcq03Hardware::OnHardwareChannelmanager()
{
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("No CFaceMeAcq?!"));
		return;	 //only use the passed face;
	}
	if (!m_staticAcqView.checkInitAcgSns()) return;

	m_staticAcqView.m_pFaceMeAcqxj->setupChnl(&m_staticAcqView, this);

	//if (m_pDlgSetupAcq->m_nTrialPoints < ACQ_SAMPL) m_pDlgSetupAcq->m_nTrialPoints = ACQ_SAMPL;
	//m_staticAcqView.checkInitDataTmp4Acq(m_staticAcqView.m_pHdwInfo, m_pDlgSetupAcq->m_nTrial, m_pDlgSetupAcq->m_nTrialPoints);

}

int CDlgMeAcq03Hardware::ready4SelectHdwr()
{

	if (!m_staticAcqView.checkInitConfigHdwrUser()) {
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Creating hardware config file failed!"));
			return false;
		}
	}

	return true;
}

int CDlgMeAcq03Hardware::resetHardware()
{

	if (!m_staticAcqView.findConnectHdwr()) {
		AfxMessageBox(_T("starting hardware (device) error!?"));
		return false;
	}
	if (!m_staticAcqView.checkInitAcgSns()) {
		AfxMessageBox(_T("Creating sensor geometry error!?"));
		return false;
	}
	if (!m_staticAcqView.checkInitDataTmp4Acq(false)) {	 //just setup monitor trial
		AfxMessageBox(_T("Allocating MEG/EEG data error!?"));
		return false;
	}

	return true;
}

void CDlgMeAcq03Hardware::OnHardwareSerialportmanager()
{
	CWaitCursor wc;

	if (m_staticAcqView.checkInitFaceSerialPort()) {
		CMegSerialPortxj* pSp = m_staticAcqView.m_pFaceserialPort->showDlgSerialPortManagerMC(this);
		if (pSp) {
			if (!m_staticAcqView.connectCom2device(pSp)) {
				return;
			}
		} else {
			AfxMessageBox(_T("No Serial port for connecting!"));
		}
	}
}

void CDlgMeAcq03Hardware::OnConnectShowserialportmanager()
{
	CWaitCursor wc;

	if (m_staticAcqView.checkInitFaceSerialPort()) {
		CDialog* pDlg = m_staticAcqView.m_pFaceserialPort->showDlgSerialPortManagerS(this);
		if (!pDlg) {
			AfxMessageBox(_T("Show dialog error?!"));
		}
	}
}


void CDlgMeAcq03Hardware::OnVirtualsystemOpm21cmegsystem()
{
	CWaitCursor wc;
	if (!ready4SelectHdwr()) return;
	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_VIRTUAL];
	pHcfg->m_nDriverType = ACQ_DRIVER_VIRTUAL;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_VIRT_MEG19S2R];
	pHcfg->m_nDeviceType = HDWR_VIRT_MEG19S2R;


	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}


}


void CDlgMeAcq03Hardware::OnVirtualsystemWireless21ceegsystem()
{
	CWaitCursor wc;

	if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_VIRTUAL];
	pHcfg->m_nDriverType = ACQ_DRIVER_VIRTUAL;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_VIRT_EEG19C2R];
	pHcfg->m_nDeviceType = HDWR_VIRT_EEG19C2R;

	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}

}

void CDlgMeAcq03Hardware::OnViewSetupsimulationsignal()
{
	//check condition to ensure there are data for the setup
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}
	if (!m_staticAcqView.m_pHdwrConfigUser) {
		OnVirtualsystemOpm21cmegsystem();
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Cannot find configuration information!?"));
			return;
		}
	}
	if (ACQ_DRIVER_VIRTUAL != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
		OnVirtualsystemOpm21cmegsystem();
		if (ACQ_DRIVER_VIRTUAL != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
			AfxMessageBox(_T("Current device driver is not virtual system!?"));
			return;
		}
	}

	m_staticAcqView.m_pFaceMeAcqxj->setupDevices(m_staticAcqView.m_pHdwrConfigUser, m_staticAcqView.m_pFaceserialPort, m_staticAcqView.m_pMegData);//only visiable during acq
}


void CDlgMeAcq03Hardware::OnOpenbciCyton()
{
	CWaitCursor wc;

	if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_OPENBCICOM];
	pHcfg->m_nDriverType = ACQ_DRIVER_OPENBCICOM;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_COM_OPENBCI_CYTON];
	pHcfg->m_nDeviceType = HDWR_COM_OPENBCI_CYTON;

	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}
}

void CDlgMeAcq03Hardware::OnOpenbciSetup8channelcyton()
{
	CWaitCursor wc;
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}
	if (!m_staticAcqView.m_pHdwrConfigUser) {
		OnOpenbciCyton();
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Cannot find configuration information!?"));
			return;
		}
	}
	if (ACQ_DRIVER_OPENBCICOM != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
		OnOpenbciCyton();
		if (ACQ_DRIVER_OPENBCICOM != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
			AfxMessageBox(_T("Current device driver is not virtual system!?"));
			return;
		}
	}

	//ready for setup
	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_OPENBCICOM];
	pHcfg->m_nDriverType = ACQ_DRIVER_OPENBCICOM;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_COM_OPENBCI_CYTON];
	pHcfg->m_nDeviceType = HDWR_COM_OPENBCI_CYTON;

	if (m_staticAcqView.m_pFaceMeAcqxj) {
		m_staticAcqView.checkInitFaceSerialPort();
		//m_staticAcqView.checkInitDataTmp4Acq();
		if (m_staticAcqView.m_pHdwrConfigUser) {
			m_staticAcqView.m_pHdwrConfigUser->m_nDriverType = ACQ_DRIVER_OPENBCICOM;
			m_staticAcqView.m_pFaceMeAcqxj->setupDevices(m_staticAcqView.m_pHdwrConfigUser, m_staticAcqView.m_pFaceserialPort, m_staticAcqView.m_pMegData);//only visiable during acq
		}
	}
	m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	m_staticAcqView.Invalidate();

}


void CDlgMeAcq03Hardware::OnOpenbciDaisy()
{
	CWaitCursor wc;

	if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_OPENBCICOM];
	pHcfg->m_nDriverType = ACQ_DRIVER_OPENBCICOM;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_COM_OPENBCI_DAISY];
	pHcfg->m_nDeviceType = HDWR_COM_OPENBCI_DAISY;

	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}
}


void CDlgMeAcq03Hardware::OnOpenbciSetupopenbciDaisy()
{
	CWaitCursor wc;

	//check condition to ensure there are data for the setup
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}
	if (!m_staticAcqView.m_pHdwrConfigUser) {
		OnOpenbciDaisy();
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Cannot find configuration information!?"));
			return;
		}
	}
	if (ACQ_DRIVER_OPENBCICOM != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
		OnOpenbciDaisy();
		if (ACQ_DRIVER_OPENBCICOM != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
			AfxMessageBox(_T("Current device driver is not virtual system!?"));
			return;
		}
	}

	//ready to setup
	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_OPENBCICOM];
	pHcfg->m_nDriverType = ACQ_DRIVER_OPENBCICOM;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_COM_OPENBCI_DAISY];
	pHcfg->m_nDeviceType = HDWR_COM_OPENBCI_DAISY;

	if (m_staticAcqView.m_pFaceMeAcqxj) {
		m_staticAcqView.checkInitFaceSerialPort();
		//m_staticAcqView.checkInitDataTmp4Acq();
		if (m_staticAcqView.m_pHdwrConfigUser) {
			m_staticAcqView.m_pHdwrConfigUser->m_nDriverType = ACQ_DRIVER_OPENBCICOM;
			m_staticAcqView.m_pFaceMeAcqxj->setupDevices(m_staticAcqView.m_pHdwrConfigUser, m_staticAcqView.m_pFaceserialPort, m_staticAcqView.m_pMegData);//only visiable during acq
		}
	}

	m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	m_staticAcqView.Invalidate();

}


void CDlgMeAcq03Hardware::OnQuspinQzfmsensorarray()
{
	CWaitCursor wc;

	if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_QUSPIN];
	pHcfg->m_nDriverType = ACQ_DRIVER_QUSPIN;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_COM_QUSPIN_MAGSNS];
	pHcfg->m_nDeviceType = HDWR_COM_QUSPIN_MAGSNS;

	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}
}


void CDlgMeAcq03Hardware::OnQuspinSetupqzfmmagnetometers()
{
	//check condition to ensure there are data for the setup
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}
	if (!m_staticAcqView.m_pHdwrConfigUser) {
		OnQuspinQzfmsensorarray();
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Cannot find configuration information!?"));
			return;
		}
	}
	if (ACQ_DRIVER_QUSPIN != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
		OnQuspinQzfmsensorarray();
		if (ACQ_DRIVER_QUSPIN != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
			AfxMessageBox(_T("Current device driver is not virtual system!?"));
			return;
		}
	}


	if (m_staticAcqView.m_pFaceMeAcqxj) {
		if (m_staticAcqView.m_pHdwrConfigUser) {
			m_staticAcqView.m_pHdwrConfigUser->m_nDriverType = ACQ_DRIVER_QUSPIN;
			m_staticAcqView.m_pFaceMeAcqxj->setupDevices(m_staticAcqView.m_pHdwrConfigUser, m_staticAcqView.m_pFaceserialPort, m_staticAcqView.m_pMegData);
		}
	}

	m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	m_staticAcqView.Invalidate();

}


void CDlgMeAcq03Hardware::OnOpenbciCyton8weegsystem()
{
	CWaitCursor wc;

	if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_OPENBCIWIFI];
	pHcfg->m_nDriverType = ACQ_DRIVER_OPENBCIWIFI;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_WIFI_OPENBCI_CYTON];
	pHcfg->m_nDeviceType = HDWR_WIFI_OPENBCI_CYTON;

	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}
}


void CDlgMeAcq03Hardware::OnOpenbciSetupcyton8weegsystem()
{
	CWaitCursor wc;
	//check condition to ensure there are data for the setup
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}
	if (!m_staticAcqView.m_pHdwrConfigUser) {
		OnOpenbciCyton8weegsystem();
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Cannot find configuration information!?"));
			return;
		}
	}
	if (ACQ_DRIVER_OPENBCIWIFI != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
		OnOpenbciCyton8weegsystem();
		if (ACQ_DRIVER_OPENBCIWIFI != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
			AfxMessageBox(_T("Current device driver is not virtual system!?"));
			return;
		}
	}
	//if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_OPENBCIWIFI];
	pHcfg->m_nDriverType = ACQ_DRIVER_OPENBCIWIFI;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_WIFI_OPENBCI_CYTON];
	pHcfg->m_nDeviceType = HDWR_WIFI_OPENBCI_CYTON;

	if (m_staticAcqView.m_pFaceMeAcqxj) {
		//m_staticAcqView.checkInitFaceSerialPort();
		//m_staticAcqView.checkInitDataTmp4Acq();
		if (m_staticAcqView.m_pHdwrConfigUser) {
			m_staticAcqView.m_pHdwrConfigUser->m_nDriverType = ACQ_DRIVER_OPENBCIWIFI;
			m_staticAcqView.m_pFaceMeAcqxj->setupDevices(m_staticAcqView.m_pHdwrConfigUser, m_staticAcqView.m_pFaceserialPort, m_staticAcqView.m_pMegData);//only visiable during acq
		}
	}
	m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	m_staticAcqView.Invalidate();
}


void CDlgMeAcq03Hardware::OnOpenbciDaisy16weegsystem()
{
	if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_OPENBCIWIFI];
	pHcfg->m_nDriverType = ACQ_DRIVER_OPENBCIWIFI;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_WIFI_OPENBCI_DAISY];
	pHcfg->m_nDeviceType = HDWR_WIFI_OPENBCI_DAISY;

	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}
}


void CDlgMeAcq03Hardware::OnOpenbciSetupdaisy16weegsystem()
{
	CWaitCursor wc;
	//check condition to ensure there are data for the setup
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}
	if (!m_staticAcqView.m_pHdwrConfigUser) {
		OnOpenbciDaisy16weegsystem();
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Cannot find configuration information!?"));
			return;
		}
	}
	if (ACQ_DRIVER_OPENBCIWIFI != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
		OnOpenbciDaisy16weegsystem();
		if (ACQ_DRIVER_OPENBCIWIFI != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
			AfxMessageBox(_T("Current device driver is not virtual system!?"));
			return;
		}
	}
	//if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_OPENBCIWIFI];
	pHcfg->m_nDriverType = ACQ_DRIVER_OPENBCIWIFI;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_WIFI_OPENBCI_DAISY];
	pHcfg->m_nDeviceType = HDWR_WIFI_OPENBCI_DAISY;

	if (m_staticAcqView.m_pFaceMeAcqxj) {
		m_staticAcqView.checkInitFaceSerialPort();
		//m_staticAcqView.checkInitDataTmp4Acq();
		if (m_staticAcqView.m_pHdwrConfigUser) {
			m_staticAcqView.m_pHdwrConfigUser->m_nDriverType = ACQ_DRIVER_OPENBCIWIFI;
			m_staticAcqView.m_pFaceMeAcqxj->setupDevices(m_staticAcqView.m_pHdwrConfigUser, m_staticAcqView.m_pFaceserialPort, m_staticAcqView.m_pMegData);//only visiable during acq
		}
	}
	m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	m_staticAcqView.Invalidate();
}


void CDlgMeAcq03Hardware::OnNationalinstrumentsEegUnipolar32()
{
	if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_NI9205cDAQ9171];
	pHcfg->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_NI9205cDAQ9171_SINGL2COM32EEG];
	pHcfg->m_nDeviceType = HDWR_NI9205cDAQ9171_SINGL2COM32EEG;

	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}
}


void CDlgMeAcq03Hardware::OnNationalinstrumentsSetupNiDeviceEeg32()
{
	CWaitCursor wc;
	//check condition to ensure there are data for the setup
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}
	if (!m_staticAcqView.m_pHdwrConfigUser) {
		OnNationalinstrumentsEegUnipolar32();
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Cannot find configuration information!?"));
			return;
		}
	}
	if (ACQ_DRIVER_NI9205cDAQ9171 != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
		OnNationalinstrumentsEegUnipolar32();
		if (ACQ_DRIVER_NI9205cDAQ9171 != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
			AfxMessageBox(_T("Current device driver is not virtual system!?"));
			return;
		}
	}
	//if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_NI9205cDAQ9171];
	pHcfg->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_NI9205cDAQ9171_SINGL2COM32EEG];
	pHcfg->m_nDeviceType = HDWR_NI9205cDAQ9171_SINGL2COM32EEG;

	if (m_staticAcqView.m_pFaceMeAcqxj) {
		m_staticAcqView.checkInitFaceSerialPort();
		//m_staticAcqView.checkInitDataTmp4Acq();
		if (m_staticAcqView.m_pHdwrConfigUser) {
			m_staticAcqView.m_pHdwrConfigUser->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;
			m_staticAcqView.m_pFaceMeAcqxj->setupDevices(m_staticAcqView.m_pHdwrConfigUser, m_staticAcqView.m_pFaceserialPort, m_staticAcqView.m_pMegData);//only visiable during acq
		}
	}
	m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	m_staticAcqView.Invalidate();
}


void CDlgMeAcq03Hardware::OnNationalinstrumentsEegbipolar16()
{
	if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_NI9205cDAQ9171];
	pHcfg->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_NI9205cDAQ9171_PAIR4DIFF16EEG];
	pHcfg->m_nDeviceType = HDWR_NI9205cDAQ9171_PAIR4DIFF16EEG;

	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}
}


void CDlgMeAcq03Hardware::OnNationalinstrumentsSetupnideviceforeeg16()
{
	CWaitCursor wc;
	//check condition to ensure there are data for the setup
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}
	if (!m_staticAcqView.m_pHdwrConfigUser) {
		OnNationalinstrumentsEegbipolar16();
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Cannot find configuration information!?"));
			return;
		}
	}
	if (ACQ_DRIVER_NI9205cDAQ9171 != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
		OnNationalinstrumentsEegbipolar16();
		if (ACQ_DRIVER_NI9205cDAQ9171 != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
			AfxMessageBox(_T("Current device driver is not virtual system!?"));
			return;
		}
	}
	//if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_NI9205cDAQ9171];
	pHcfg->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_NI9205cDAQ9171_PAIR4DIFF16EEG];
	pHcfg->m_nDeviceType = HDWR_NI9205cDAQ9171_PAIR4DIFF16EEG;

	if (m_staticAcqView.m_pFaceMeAcqxj) {
		m_staticAcqView.checkInitFaceSerialPort();
		//m_staticAcqView.checkInitDataTmp4Acq();
		if (m_staticAcqView.m_pHdwrConfigUser) {
			m_staticAcqView.m_pHdwrConfigUser->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;
			m_staticAcqView.m_pFaceMeAcqxj->setupDevices(m_staticAcqView.m_pHdwrConfigUser, m_staticAcqView.m_pFaceserialPort, m_staticAcqView.m_pMegData);//only visiable during acq
		}
	}
	m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	m_staticAcqView.Invalidate();

}


void CDlgMeAcq03Hardware::OnNationalinstrumentsMeg32()
{
	if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_NI9205cDAQ9171];
	pHcfg->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_NI9205cDAQ9171_SINGL2COM32MEG];
	pHcfg->m_nDeviceType = HDWR_NI9205cDAQ9171_SINGL2COM32MEG;

	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}
}


void CDlgMeAcq03Hardware::OnNationalinstrumentsSetupnideviceformeg32()
{
	CWaitCursor wc;
	//check condition to ensure there are data for the setup
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}
	if (!m_staticAcqView.m_pHdwrConfigUser) {
		OnNationalinstrumentsMeg32();
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Cannot find configuration information!?"));
			return;
		}
	}
	if (ACQ_DRIVER_NI9205cDAQ9171 != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
		OnNationalinstrumentsMeg32();
		if (ACQ_DRIVER_NI9205cDAQ9171 != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
			AfxMessageBox(_T("Current device driver is not virtual system!?"));
			return;
		}
	}
	//if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_NI9205cDAQ9171];
	pHcfg->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_NI9205cDAQ9171_SINGL2COM32MEG];
	pHcfg->m_nDeviceType = HDWR_NI9205cDAQ9171_SINGL2COM32MEG;

	if (m_staticAcqView.m_pFaceMeAcqxj) {
		m_staticAcqView.checkInitFaceSerialPort();
		//m_staticAcqView.checkInitDataTmp4Acq();
		if (m_staticAcqView.m_pHdwrConfigUser) {
			m_staticAcqView.m_pHdwrConfigUser->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;
			m_staticAcqView.m_pFaceMeAcqxj->setupDevices(m_staticAcqView.m_pHdwrConfigUser, m_staticAcqView.m_pFaceserialPort, m_staticAcqView.m_pMegData);//only visiable during acq
		}
	}
	m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	m_staticAcqView.Invalidate();
}


void CDlgMeAcq03Hardware::OnNationalinstrumentsMeg16()
{
	if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_NI9205cDAQ9171];
	pHcfg->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_NI9205cDAQ9171_PAIR4DIFF16MEG];
	pHcfg->m_nDeviceType = HDWR_NI9205cDAQ9171_PAIR4DIFF16MEG;

	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}
}


void CDlgMeAcq03Hardware::OnNationalinstrumentsSetupnideviceformeg16()
{
	CWaitCursor wc;
	//check condition to ensure there are data for the setup
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}
	if (!m_staticAcqView.m_pHdwrConfigUser) {
		OnNationalinstrumentsMeg16();
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Cannot find configuration information!?"));
			return;
		}
	}
	if (ACQ_DRIVER_NI9205cDAQ9171 != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
		OnNationalinstrumentsMeg16();
		if (ACQ_DRIVER_NI9205cDAQ9171 != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
			AfxMessageBox(_T("Current device driver is not virtual system!?"));
			return;
		}
	}
	//if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_NI9205cDAQ9171];
	pHcfg->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_NI9205cDAQ9171_SINGL2COM32MEG];
	pHcfg->m_nDeviceType = HDWR_NI9205cDAQ9171_SINGL2COM32MEG;

	if (m_staticAcqView.m_pFaceMeAcqxj) {
		m_staticAcqView.checkInitFaceSerialPort();
		//m_staticAcqView.checkInitDataTmp4Acq();
		if (m_staticAcqView.m_pHdwrConfigUser) {
			m_staticAcqView.m_pHdwrConfigUser->m_nDriverType = ACQ_DRIVER_NI9205cDAQ9171;
			m_staticAcqView.m_pFaceMeAcqxj->setupDevices(m_staticAcqView.m_pHdwrConfigUser, m_staticAcqView.m_pFaceserialPort, m_staticAcqView.m_pMegData);//only visiable during acq
		}
	}
	m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	m_staticAcqView.Invalidate();
}


void CDlgMeAcq03Hardware::OnNbciboSensorarray()
{
	CWaitCursor wc;

	if (!ready4SelectHdwr()) return;

	CHdwrConfigxj* pHcfg = m_staticAcqView.m_pHdwrConfigUser; assert(pHcfg);
	pHcfg->m_sDriverTypeName = ACQ_DRIVER_NAME[ACQ_DRIVER_NBCIBO];
	pHcfg->m_nDriverType = ACQ_DRIVER_NBCIBO;

	pHcfg->m_sDeviceTypeName = DEVICE_LINK_NAME[HDWR_COM_NBCIBO_MAGSNS];
	pHcfg->m_nDeviceType = HDWR_COM_NBCIBO_MAGSNS;

	if (resetHardware()) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		m_staticAcqView.Invalidate();
	} else {
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
		m_staticAcqView.Invalidate();
	}
}


void CDlgMeAcq03Hardware::OnNbciboSetupmagnetometers()
{
	//check condition to ensure there are data for the setup
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}
	if (!m_staticAcqView.m_pHdwrConfigUser) {
		OnNbciboSensorarray();
		if (!m_staticAcqView.m_pHdwrConfigUser) {
			AfxMessageBox(_T("Cannot find configuration information!?"));
			return;
		}
	}
	if (ACQ_DRIVER_NBCIBO != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
		OnNbciboSensorarray();
		if (ACQ_DRIVER_NBCIBO != m_staticAcqView.m_pHdwrConfigUser->m_nDriverType) {
			AfxMessageBox(_T("Current device driver is not virtual system!?"));
			return;
		}
	}


	if (m_staticAcqView.m_pFaceMeAcqxj) {
		if (m_staticAcqView.m_pHdwrConfigUser) {
			m_staticAcqView.m_pHdwrConfigUser->m_nDriverType = ACQ_DRIVER_NBCIBO;
			m_staticAcqView.m_pFaceMeAcqxj->setupDevices(m_staticAcqView.m_pHdwrConfigUser, m_staticAcqView.m_pFaceserialPort, m_staticAcqView.m_pMegData);
		}
	}

	m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	m_staticAcqView.Invalidate();
}
