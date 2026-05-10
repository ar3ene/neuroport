#pragma once
#include "CDlgMeAcq02Process.h"

class CDlgMeAcq03Hardware : public CDlgMeAcq02Process
{
	DECLARE_DYNAMIC(CDlgMeAcq03Hardware)

public:
	CDlgMeAcq03Hardware(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgMeAcq03Hardware();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MEACQX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	int ready4SelectHdwr();
	int resetHardware();

public:
	afx_msg void OnHardwareChannelmanager();
	afx_msg void OnHardwareSerialportmanager();
	afx_msg void OnConnectShowserialportmanager();
	afx_msg void OnDevicesSearchhardwareinbackground();

	afx_msg void OnVirtualsystemOpm21cmegsystem();
	afx_msg void OnVirtualsystemWireless21ceegsystem();
	afx_msg void OnViewSetupsimulationsignal();

	afx_msg void OnOpenbciCyton();
	afx_msg void OnOpenbciSetup8channelcyton();
	afx_msg void OnOpenbciDaisy();
	afx_msg void OnOpenbciSetupopenbciDaisy();

	afx_msg void OnOpenbciCyton8weegsystem();
	afx_msg void OnOpenbciSetupcyton8weegsystem();
	afx_msg void OnOpenbciDaisy16weegsystem();
	afx_msg void OnOpenbciSetupdaisy16weegsystem();


	afx_msg void OnQuspinQzfmsensorarray();
	afx_msg void OnQuspinSetupqzfmmagnetometers();

	afx_msg void OnNationalinstrumentsEegUnipolar32();
	afx_msg void OnNationalinstrumentsSetupNiDeviceEeg32();
	afx_msg void OnNationalinstrumentsEegbipolar16();
	afx_msg void OnNationalinstrumentsSetupnideviceforeeg16();

	afx_msg void OnNationalinstrumentsMeg32();
	afx_msg void OnNationalinstrumentsSetupnideviceformeg32();
	afx_msg void OnNationalinstrumentsMeg16();
	afx_msg void OnNationalinstrumentsSetupnideviceformeg16();

	afx_msg void OnNbciboSensorarray();
	afx_msg void OnNbciboSetupmagnetometers();

};
