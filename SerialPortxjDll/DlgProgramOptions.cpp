// DlgProgramOptions.cpp : implementation file
//

#include "stdafx.h"
//#include "SerialPortxjDll.h"
#include "DlgProgramOptions.h"


// CDlgProgramOptions dialog

IMPLEMENT_DYNAMIC(CDlgProgramOptions, CDialog)
CDlgProgramOptions::CDlgProgramOptions(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgProgramOptions::IDD, pParent)
	, m_bLogToFile(FALSE)
	, m_szLogFile(_T(""))
	, m_bDateTimeStampFile(FALSE)
	, m_bClearLogFile(FALSE)
	, m_bBeepOnError(FALSE)
	, m_bBeepOnWarning(FALSE)
	, m_nNoErrorBeeps(2)
	, m_nNoWarningBeeps(1)
	, m_bReportWhileTracking(FALSE)
{
}

CDlgProgramOptions::~CDlgProgramOptions()
{
}

void CDlgProgramOptions::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_LOG_TO_FILE, m_bLogToFile);
	DDX_Text(pDX, IDC_LOG_FILE, m_szLogFile);
	DDX_Check(pDX, IDC_DATETIME_STAMP, m_bDateTimeStampFile);
	DDX_Check(pDX, IDC_CLEAR_FILE, m_bClearLogFile);
	DDX_Check(pDX, IDC_BEEP_ERROR, m_bBeepOnError);
	DDX_Check(pDX, IDC_BEEP_ON_WARNING, m_bBeepOnWarning);
	DDX_Text(pDX, IDC_NO_ERROR_BEEPS, m_nNoErrorBeeps);
	DDX_Text(pDX, IDC_NO_WARNING_BEEPS, m_nNoWarningBeeps);
	DDX_Check(pDX, IDC_REPORT_WHILE_TRACKING, m_bReportWhileTracking);
}


BEGIN_MESSAGE_MAP(CDlgProgramOptions, CDialog)
	ON_BN_CLICKED(IDC_BROWSE, OnBnClickedBrowse)
	ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BEEP_ERROR, OnBnClickedBeepError)
	ON_BN_CLICKED(IDC_BEEP_ON_WARNING, OnBnClickedBeepOnWarning)
	ON_BN_CLICKED(IDC_LOG_TO_FILE, OnBnClickedLogToFile)
END_MESSAGE_MAP()


// CDlgProgramOptions message handlers

void CDlgProgramOptions::OnBnClickedBrowse()
{
	UpdateData( TRUE );
	CFileDialog m_pFileDialog(TRUE, NULL, _T("*.*"));

	if (m_pFileDialog.DoModal() == IDOK )
	{
		m_szLogFile = m_pFileDialog.GetPathName();
	} /* if */

	UpdateData( false );	
}

int CDlgProgramOptions::FillForm(void)
{
	//char
	//	szFileName[MAX_PATH];
	//ReadINIParm( "Logging Options", "Log File Name", "", MAX_PATH, szFileName );
	//m_szLogFile = szFileName;
	//ReadINIParm( "Logging Options", "Log To File", "", 2, &m_bLogToFile );
	//ReadINIParm( "Logging Options", "Clear File", "", 2, &m_bClearLogFile );
	//ReadINIParm( "Logging Options", "Date Time Stamp", "", 2, &m_bDateTimeStampFile );

	//ReadINIParm( "Beeping Options", "Beep On Error", "0", 2, &m_bBeepOnError );
	//ReadINIParm( "Beeping Options", "No Error Beeps", "1", sizeof(m_nNoErrorBeeps), &m_nNoErrorBeeps );
	//ReadINIParm( "Beeping Options", "Beep On Warning", "0", 2, &m_bBeepOnWarning );
	//ReadINIParm( "Beeping Options", "No Warning Beeps", "1", sizeof(m_nNoWarningBeeps), &m_nNoWarningBeeps );

	//ReadINIParm( "Reporting Options", "Report While Tracking", "1", 2, &m_bReportWhileTracking );

	//UpdateData( false );

	return true;
}

void CDlgProgramOptions::OnBnClickedCancel()
{
	//FILE
	//	*pfOut;
	//char
	//	szErrorMessage[MAX_PATH + 30];
	//int
	//	nReturn = IDNO;


	//if (UpdateData( true ))
	//{
	//	if ( m_szLogFile.GetLength() > 0 )
	//	{
	//		pfOut = fopen(m_szLogFile,"a+t");
	//		if(pfOut == NULL)
	//		{
	//			sprintf( szErrorMessage, "Invalid File Name: %s.\n"
	//									 "The COM Stream will not be logged until this is fixed.\n"
	//									 "Do you want to fix this before closing this dialog?"
	//									 ,m_szLogFile );
	//			if (::MessageBox( m_hWnd, szErrorMessage, "Invalid File Name", 
	//							MB_ICONERROR|MB_YESNO|MB_SETFOREGROUND ) == IDYES )
	//			{
	//				nReturn = IDYES;
	//				GetDlgItem( IDC_LOG_FILE )->SetFocus();
	//			}
	//		} /* if */
	//		else
	//			fclose( pfOut );
	//	} /* if */
	//}
	//if ( nReturn == IDNO )
	//	CDialog::OnCancel();
}

void CDlgProgramOptions::OnBnClickedBeepError()
{
	UpdateData( true );
	/* active or de-activate the appropriate fields */
	GetDlgItem( IDC_NO_ERROR_BEEPS )->EnableWindow( m_bBeepOnError );
}

void CDlgProgramOptions::OnBnClickedBeepOnWarning()
{
	UpdateData( true );
	/* active or de-activate the appropriate fields */	
	GetDlgItem( IDC_NO_WARNING_BEEPS )->EnableWindow( m_bBeepOnWarning );	
}

BOOL CDlgProgramOptions::OnInitDialog()
{
	CDialog::OnInitDialog();

	FillForm();
	OnBnClickedLogToFile();
	OnBnClickedBeepError();
	OnBnClickedBeepOnWarning();

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgProgramOptions::OnBnClickedLogToFile()
{
	UpdateData( true );
	/* active or de-activate the appropriate fields */
	GetDlgItem( IDC_LOG_FILE )->EnableWindow( m_bLogToFile );
	GetDlgItem( IDC_BROWSE )->EnableWindow( m_bLogToFile );
	GetDlgItem( IDC_CLEAR_FILE )->EnableWindow( m_bLogToFile );
	GetDlgItem( IDC_DATETIME_STAMP )->EnableWindow( m_bLogToFile );
}
