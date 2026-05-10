// DlgSystemFeatures.cpp : implementation file
//

#include "stdafx.h"
#include "DlgSystemFeatures.h"


// CDlgSystemFeatures dialog

IMPLEMENT_DYNAMIC(CDlgSystemFeatures, CDialog)
CDlgSystemFeatures::CDlgSystemFeatures(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSystemFeatures::IDD, pParent)
	, m_szVersionInfo(_T(""))
	, m_nNoActivePorts(0)
	, m_nNoPassivePorts(0)
	, m_nNoActiveWireless(0)
	, m_nNoTIPDetectionPorts(0)
{
}

CDlgSystemFeatures::~CDlgSystemFeatures()
{
}

void CDlgSystemFeatures::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_VERSION_INFO, m_szVersionInfo);
	DDX_Text(pDX, IDC_ACTIVE_PORTS, m_nNoActivePorts);
	DDX_Text(pDX, IDC_PASSIVE_PORTS, m_nNoPassivePorts);
	DDX_Text(pDX, IDC_ACTIVE_WIRELESS, m_nNoActiveWireless);
	DDX_Text(pDX, IDC_TIP_DETECTION, m_nNoTIPDetectionPorts);
}


BEGIN_MESSAGE_MAP(CDlgSystemFeatures, CDialog)
END_MESSAGE_MAP()


// CDlgSystemFeatures message handlers

BOOL CDlgSystemFeatures::OnInitDialog()
{
	//CDialog::OnInitDialog();

	///*
	// * m_nTypeOfSystem = 1 means AURORA System else POLARIS System
	// * default dialog configuration is POLARIS
	// */
	//if ( m_nTypeOfSystem == AURORA_SYSTEM ) 
	//{	
	//	GetDlgItem( IDC_ACTIVE_PORTS_LBL )->SetWindowText( "Number of tool ports:" );
	//	GetDlgItem( IDC_TIP_DETECTION_LBL )->ShowWindow( FALSE );
	//	GetDlgItem( IDC_TIP_DETECTION )->ShowWindow( FALSE );
	//	GetDlgItem( IDC_PASSIVE_PORTS_LBL )->ShowWindow( FALSE );
	//	GetDlgItem( IDC_PASSIVE_PORTS )->ShowWindow( FALSE );
	//}

	//UpdateData( false );

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

int CDlgSystemFeatures::setVariables(char* pszVersionInfo, int nNoActivePorts, int nNoPassivePorts, int nNoActiveWireless, int nNoTIPDetection, int nTypeofSystem)
{
	m_szVersionInfo = pszVersionInfo;
	m_szVersionInfo.Replace( _T("\n"), _T("\r\n" )); /* to display in edit box */

	switch( nNoActivePorts )
	{
		case 12:	// TDS supported and present 
		case 4:		// TDS supported but not present
			m_nNoActivePorts = nNoActivePorts - 1;
			break;
		default:
			m_nNoActivePorts = nNoActivePorts;
			break;
	}/* switch */

	m_nNoActiveWireless = nNoActiveWireless;
	m_nNoPassivePorts = nNoPassivePorts;
	m_nNoTIPDetectionPorts = nNoTIPDetection;

	m_nTypeOfSystem = nTypeofSystem;

	return true;
}
/*****************************************************************
Name:				SetVariables

Inputs:	
		char * pszVersionInfo - the string that contains the info
								pertaining to the firmware version of
								the AURORA attached to
		int nNoMagneticPorts -  the number of magnetic ports supported by
							    the AURORA
		int nNoFieldGenerators - the number of FG's supported by
							     the AURORA
		int nNoFieldGeneratorCards - the number of FG Cards supported
								     by the AURORA

Return Value:
		None.

Description: 
		This routine sets the dialogs member variables with the 
		information gathered from the AURORA System,  These variables
		are set prior to calling the dialogs DoModal routine.
*****************************************************************/
void CDlgSystemFeatures::setVariables( char * pszVersionInfo,
									   int nNoMagneticPorts,
									   int nNoFieldGenerators,
									   int nNoFieldGeneratorCards,
									   int nTypeofSystem )
{
	m_szVersionInfo = pszVersionInfo;
	m_szVersionInfo.Replace(_T("\n"), _T("\r\n" )); /* to display in EditBox */

	m_nNoActivePorts = nNoMagneticPorts;
	m_nNoActiveWireless = nNoFieldGenerators;
	m_nNoPassivePorts = nNoFieldGeneratorCards;
	m_nTypeOfSystem = nTypeofSystem;

} /* SetVariables */