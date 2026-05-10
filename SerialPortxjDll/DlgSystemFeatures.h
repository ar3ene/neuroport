#pragma once

#include "SerialPortxj.h"
#include "../SerialPortxjDll/Resource.h" //by jing
// CDlgSystemFeatures dialog

class CDlgSystemFeatures : public CDialog
{
	DECLARE_DYNAMIC(CDlgSystemFeatures)

public:
	CDlgSystemFeatures(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSystemFeatures();

// Dialog Data
	enum { IDD = IDD_SYSTEM_FEATURES };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CString m_szVersionInfo;
	int m_nNoActivePorts;
	int m_nNoPassivePorts;
	int m_nNoActiveWireless;
	int m_nNoTIPDetectionPorts;
	int		m_nTypeOfSystem;

	virtual BOOL OnInitDialog();
	int setVariables(char* pszVersionInfo, int nNoActivePorts, int nNoPassivePorts, int nNoActiveWireless, int nNoTIPDetection, int nTypeofSystem);
	void setVariables( char * pszVersionInfo,int nNoMagneticPorts,int nNoFieldGenerators,int nNoFieldGeneratorCards,int nTypeofSystem );

};
