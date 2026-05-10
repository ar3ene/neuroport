// DlgSPTimeoutSelector.cpp : implementation file
//

#include "stdafx.h"
//#include "SerialPortxjDll.h"
#include "DlgSPTimeoutSelector.h"


// CDlgSPTimeoutSelector dialog

IMPLEMENT_DYNAMIC(CDlgSPTimeoutSelector, CDialog)
CDlgSPTimeoutSelector::CDlgSPTimeoutSelector(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSPTimeoutSelector::IDD, pParent)
{
}

CDlgSPTimeoutSelector::~CDlgSPTimeoutSelector()
{
}

void CDlgSPTimeoutSelector::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ICON_FRAME, m_ctlDialogErrorIcon);
}


BEGIN_MESSAGE_MAP(CDlgSPTimeoutSelector, CDialog)
	ON_BN_CLICKED(IDC_RETRY, OnBnClickedRetry)
	ON_BN_CLICKED(IDC_RESTART, OnBnClickedRestart)
	ON_BN_CLICKED(IDC_CLOSEAPPLICATION, OnBnClickedCloseapplication)
END_MESSAGE_MAP()


// CDlgSPTimeoutSelector message handlers

BOOL CDlgSPTimeoutSelector::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_nReturnValue = ERROR_TIMEOUT_RESTART;

	HICON hIcon = (HICON)IDI_ERROR;
	m_ctlDialogErrorIcon.SetIcon( hIcon );

	UpdateData( TRUE );

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgSPTimeoutSelector::OnBnClickedRetry()
{
	/* return Continue value */
	m_nReturnValue = ERROR_TIMEOUT_CONT;	
	CDialog::OnOK();
}

void CDlgSPTimeoutSelector::OnBnClickedRestart()
{
	/* get the main window handle */
	CWnd *mainwnd;
	m_nReturnValue = ERROR_TIMEOUT_RESTART;		
	mainwnd = GetParent();

	/* post message to restart to main window */
	mainwnd->PostMessage( WM_COM_PORT_TO, m_nReturnValue, 0l );
	CDialog::OnOK();	
}

void CDlgSPTimeoutSelector::OnBnClickedCloseapplication()
{
	/* get the main window handle */
	CWnd *mainwnd;
	m_nReturnValue = ERROR_TIMEOUT_CLOSE;
	mainwnd = GetParent();

	/* post message to main window to close */
	mainwnd->PostMessage( WM_COM_PORT_TO, m_nReturnValue, 0l );
	CDialog::OnOK();
}
