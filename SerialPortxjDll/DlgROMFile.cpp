// DlgROMFile.cpp : implementation file
//

#include "stdafx.h"
#include "DlgROMFile.h"
#include "io.h"


// CDlgROMFile dialog

IMPLEMENT_DYNAMIC(CDlgROMFile, CDialog)
CDlgROMFile::CDlgROMFile(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgROMFile::IDD, pParent)
	, m_szROMFile(_T(""))
	, m_szPortID(_T(""))
	, m_bTTCFG(FALSE)
{
	m_bChangesSaved = FALSE;
	m_nNoActivePorts = 0;
	m_nNoPassivePorts = 0;
	m_nNoMagneticPorts = 0;

}

CDlgROMFile::~CDlgROMFile()
{
}

void CDlgROMFile::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PORT_LISTING, m_ctlROMFileList);
	DDX_Control(pDX, IDC_ROM_FILE, m_ctlROMFile);
	DDX_Text(pDX, IDC_ROM_FILE, m_szROMFile);
	DDX_Text(pDX, IDC_PORT, m_szPortID);
	DDX_Check(pDX, IDC_TTCFG, m_bTTCFG);
}


BEGIN_MESSAGE_MAP(CDlgROMFile, CDialog)
	ON_BN_CLICKED(IDC_BROWSE, OnBnClickedBrowse)
	ON_BN_CLICKED(IDC_SAVE, OnBnClickedSave)
	ON_BN_CLICKED(IDC_CANCEL_CHANGE, OnBnClickedCancelChange)
	ON_BN_CLICKED(IDC_CLOSE, OnBnClickedClose)
//	ON_NOTIFY(LVN_ITEMCHANGED, IDC_PORT_LISTING, OnLvnItemchangedPortListing)
	ON_NOTIFY(NM_CLICK, IDC_PORT_LISTING, OnNMClickPortListing)
	ON_NOTIFY(LVN_KEYDOWN, IDC_PORT_LISTING, OnLvnKeydownPortListing)
	ON_BN_CLICKED(IDC_TTCFG, OnBnClickedTtcfg)
	ON_BN_CLICKED(IDC_EDIT, OnBnClickedEdit)
END_MESSAGE_MAP()


// CDlgROMFile message handlers

void CDlgROMFile::OnBnClickedBrowse()
{
	UpdateData( TRUE );
	/* set for *.rom extension */
	CFileDialog m_pFileDialog(TRUE, NULL, _T("*.rom"));

	/* if the user pressed the "Open" button, set the file name */
	if (m_pFileDialog.DoModal() == IDOK)
	{
		m_szROMFile = m_pFileDialog.GetPathName();
	} /* if */

	UpdateData( false );
}

void CDlgROMFile::OnBnClickedSave()
{
	/* disable and enable options */
	GetDlgItem( IDC_EDIT )->ShowWindow( FALSE );
	GetDlgItem( IDC_SAVE )->ShowWindow( TRUE );
	GetDlgItem( IDC_CANCEL_CHANGE )->ShowWindow( TRUE );

	/* get current selection */
	m_nROMSelection = m_ctlROMFileList.GetSelectionMark();

	/* re-enable the proper dialog items */
	m_ctlROMFileList.EnableWindow( FALSE );
	GetDlgItem( IDC_BROWSE )->EnableWindow( TRUE );
	GetDlgItem( IDC_TTCFG )->EnableWindow( TRUE );
	m_ctlROMFile.SetReadOnly( FALSE );
}

void CDlgROMFile::OnBnClickedCancelChange()
{
	/* set dialog items accordingly */
	GetDlgItem( IDC_EDIT )->ShowWindow( TRUE );
	GetDlgItem( IDC_SAVE )->ShowWindow( FALSE );
	GetDlgItem( IDC_CANCEL_CHANGE )->ShowWindow( FALSE );	
	GetDlgItem( IDC_TTCFG )->EnableWindow( FALSE );
	GetDlgItem( IDC_BROWSE )->EnableWindow( FALSE );
	m_ctlROMFileList.EnableWindow( TRUE );
	m_ctlROMFile.SetReadOnly( TRUE );
	m_szROMFile = "";
	UpdateData(false);
}

void CDlgROMFile::OnBnClickedClose()
{
	bool
		bOkToClose = TRUE;
	char
		szErrorMsg[MAX_PATH + 30];

	UpdateData(true);
	/*
	 * if there is a file name of TTCFG is selected, ask if 
	 * they wish to save their changes
	 */
	//if ( ((m_szROMFile.GetLength() > 0) && 
	//	  m_szROMFile.Find(_T("TDS Expansion Port"), 0)) || m_bTTCFG )
	//{
	//	if ( MessageBox( "Do you wish to save your changes?"), 
	//		 "Save Changes"), MB_ICONQUESTION|MB_YESNO|MB_SETFOREGROUND ) == IDYES )
	//	{
	//		/*
	//		 * TDS expansion port shall not be treated as a normal port.
	//		 */
	//		if ( m_szROMFile.GetLength() > 0 )
	//		{
	//			/*
	//			 * make sure we can access the file
	//			 */
	//			if ( _access(m_szROMFile, 0 ) < 0  && !m_bTTCFG)
	//			{
	//				sprintf( szErrorMsg, _T("File %s could not be found."), m_szROMFile );
	//				MessageBox( szErrorMsg, _T("Invalid SROM Image File"), MB_ICONERROR|MB_OK|MB_SETFOREGROUND );
	//				GetDlgItem( IDC_ROM_FILE )->SetFocus();
	//				bOkToClose = FALSE;
	//			}/* if */
	//		} /* if */	
	//	} /* if */
	//} /* if */

	//if ( bOkToClose )
	//{
	//	if ( m_bChangesSaved )
	//	{
	//		//MessageBox( "You must re-initialize your system before SROM Image File\n"
	//		//			"changes will be applied."), "SROM Image Files"), MB_OK|MB_ICONINFORMATION );

	//		/* Force to re-initialize the system  */
	//		AfxGetMainWnd( )->GetDlgItem( IDC_ACTIVATE_PORTS )->EnableWindow( FALSE );
	//		AfxGetMainWnd( )->GetDlgItem( IDC_TRACKING_BUT )->EnableWindow( FALSE );
	//		AfxGetMainWnd( )->GetMenu()->EnableMenuItem( ID_SYSTEM_ACTIVATEPORTS, MF_GRAYED );
	//	} /* if */
	//	CDialog::OnCancel();	
	//}

}

//void CDlgROMFile::OnLvnItemchangedPortListing(NMHDR *pNMHDR, LRESULT *pResult)
//{
//	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
//	// TODO: Add your control notification handler code here
//	*pResult = 0;
//}

void CDlgROMFile::OnNMClickPortListing(NMHDR *pNMHDR, LRESULT *pResult)
{
	//UpdateData( true );

	///* get the text and values for the selected item */
	//m_szPortID = m_ctlROMFileList.GetItemText( m_ctlROMFileList.GetSelectionMark(), 0 ); 
	//m_szROMFile = m_ctlROMFileList.GetItemText( m_ctlROMFileList.GetSelectionMark(), 1 );
	//m_bTTCFG = m_szROMFile == "TTCFG";
	//UpdateData( false );

	///* set the appropriate dialog items */
	///*
	// * Handle the special TDS expansion port case.
	// */
	///* EC-03-0071 
	// * - Also make sure it's an aurora system!
	//if( strstr(m_szPortID, "Port 4") != NULL )
	// */
	//if( (m_nTypeofSystem != AURORA_SYSTEM) && (strstr(m_szPortID, "Port 4") != NULL) )
	//{
	//	GetDlgItem( IDC_EDIT )->EnableWindow( FALSE );
	//	GetDlgItem( IDC_TTCFG )->ShowWindow( FALSE );
	//	GetDlgItem( IDC_ROM_FILE )->ShowWindow( FALSE );
	//	GetDlgItem( IDC_ROM_LABEL )->ShowWindow( FALSE );
	//	GetDlgItem( IDC_BROWSE )->ShowWindow( FALSE );		
	//}
	//else
	//{
	//	GetDlgItem( IDC_EDIT )->EnableWindow( TRUE );

	//	GetDlgItem( IDC_TTCFG )->ShowWindow( 
	//		m_szPortID.Right( m_szPortID.GetLength() - 5 ).Compare( "A" ) < 0 );

	//	GetDlgItem( IDC_ROM_FILE )->ShowWindow( !(m_szROMFile == "TTCFG") );
	//	GetDlgItem( IDC_ROM_LABEL )->ShowWindow( !(m_szROMFile == "TTCFG") );
	//	GetDlgItem( IDC_BROWSE )->ShowWindow( !(m_szROMFile == "TTCFG") );
	//}/* else */
	//
	//*pResult = 0;
}

void CDlgROMFile::OnLvnKeydownPortListing(NMHDR *pNMHDR, LRESULT *pResult)
{
	int
		nSelection = 0;

	LV_KEYDOWN* pLVKeyDow = (LV_KEYDOWN*)pNMHDR;

	nSelection = m_ctlROMFileList.GetSelectionMark();

	switch ( pLVKeyDow->wVKey )
	{
		case VK_UP:
			{
				if ( nSelection > 0 )
					nSelection--;
				break;
			} /* VK_UP */
		case VK_DOWN:
			{
				if ( nSelection < m_ctlROMFileList.GetItemCount() - 1 )
					nSelection++;
				break;
			} /* VK_DOWN */
		case VK_PRIOR:
			{
				nSelection-=m_ctlROMFileList.GetCountPerPage()-1;
				if (nSelection < 0)
					nSelection = 0;
				break;
			} /* VK_PRIOR */
		case VK_NEXT:
			{
				nSelection+=m_ctlROMFileList.GetCountPerPage()-1;
				if (nSelection > (m_ctlROMFileList.GetItemCount() -1 ))
					nSelection = m_ctlROMFileList.GetItemCount() -1;
				break;
			} /* VK_NEXT */
		case VK_HOME:
			{
				nSelection = 0;
				break;
			} /* VK_HOME */
		case VK_END:
			{
				nSelection = m_ctlROMFileList.GetItemCount() -1;
				break;
			} /* VK_END */
	};/* switch */

	m_szPortID = m_ctlROMFileList.GetItemText( nSelection, 0 ); 
	m_szROMFile = m_ctlROMFileList.GetItemText( nSelection, 1 );
	UpdateData( false );

	GetDlgItem( IDC_EDIT )->EnableWindow( TRUE );

	*pResult = 0;
}

void CDlgROMFile::OnBnClickedTtcfg()
{
	UpdateData( true );	

	GetDlgItem( IDC_ROM_FILE )->ShowWindow( !m_bTTCFG );
	GetDlgItem( IDC_ROM_LABEL )->ShowWindow( !m_bTTCFG );
	GetDlgItem( IDC_BROWSE )->ShowWindow( !m_bTTCFG );

	if ( m_bTTCFG )
		m_szROMFile = "TTCFG";
	else
		m_szROMFile = "";
	
	UpdateData( false );
}

void CDlgROMFile::OnBnClickedEdit()
{
	/* disable and enable options */
	GetDlgItem( IDC_EDIT )->ShowWindow( FALSE );
	GetDlgItem( IDC_SAVE )->ShowWindow( TRUE );
	GetDlgItem( IDC_CANCEL_CHANGE )->ShowWindow( TRUE );

	/* get current selection */
	m_nROMSelection = m_ctlROMFileList.GetSelectionMark();

	/* re-enable the proper dialog items */
	m_ctlROMFileList.EnableWindow( FALSE );
	GetDlgItem( IDC_BROWSE )->EnableWindow( TRUE );
	GetDlgItem( IDC_TTCFG )->EnableWindow( TRUE );
	m_ctlROMFile.SetReadOnly( FALSE );
}

int CDlgROMFile::addItemToList(char* pszPortID, char* pszROMFileName)
{
	//m_ctlROMFileList.InsertItem( 0, NULL );
	//m_ctlROMFileList.SetItemText( 0, 0, pszPortID );
	//m_ctlROMFileList.SetItemText( 0, 1, pszROMFileName );

	return true;
}

int CDlgROMFile::saveItemToINI(char* pszPortID, char* pszROMFileName)
{
	/* if Magnetic Ports is greater than zero, attached to AURORA */
	//if ( m_nNoMagneticPorts > 0 )
		//WriteINIParm( "AURORA SROM Image Files"), pszPortID, pszROMFileName );
	//else
		//WriteINIParm( "POLARIS SROM Image Files"), pszPortID, pszROMFileName );

	return true;
}

int CDlgROMFile::fillROMFileTable(void)
{
	//char
	//	pszROMFileName[MAX_PATH];
	//char
	//	pszPortID[9];
	//int
	//	i = 0;

	///* for the number of passive ports supported */
	//for ( i = m_nNoPassivePorts; i > 0; i-- )
	//{
	//	sprintf( pszPortID, "Port %c", (i + 64) );
	//	ReadINIParm( "POLARIS SROM Image Files", pszPortID, "", MAX_PATH, pszROMFileName );
	//	addItemToList( pszPortID, pszROMFileName );
	//} /* for */

	///* 
	// * if the system supports 4 active ports show 12 
	// * for the case that the TDS is plugged in and active
	// */
	//if ( m_nNoActivePorts == 4 )
	//	m_nNoActivePorts = 12;

	///* for the number of active ports supported */
	//for ( i = m_nNoActivePorts; i > 0; i-- )
	//{
	//	/*
	//	 * TDS expansion port shall not be treated as a normal port.
	//	 */
	//	if( i == 4 )
	//	{
	//		sprintf( pszPortID, "Port %d", i );
	//		addItemToList( pszPortID, "TDS Expansion Port" );
	//		continue;
	//	}/* if */

	//	sprintf( pszPortID, "Port %d", i );
	//	ReadINIParm( "POLARIS SROM Image Files", pszPortID, "", MAX_PATH, pszROMFileName );
	//	addItemToList( pszPortID, pszROMFileName );
	//} /* for */

	///* for the number of magnetic ports supported */
	//for ( i = m_nNoMagneticPorts; i > 0; i-- )
	//{
	//	sprintf( pszPortID, "Port %d", i );
	//	ReadINIParm( "AURORA SROM Image Files", pszPortID, "", MAX_PATH, pszROMFileName );
	//	addItemToList( pszPortID, pszROMFileName );
	//} /* for */
	//
	return true;
}

BOOL CDlgROMFile::OnInitDialog()
{
	CDialog::OnInitDialog();

	//
	//m_ctlROMFileList.InsertColumn( 0, "Port ID", LVCFMT_LEFT, 50, -1 );
	//m_ctlROMFileList.InsertColumn( 1, "SROM Image File", LVCFMT_LEFT, 360, -1 );

	//m_ctlROMFileList.SetExtendedStyle(LVS_EX_FULLROWSELECT );
	//
	//fillROMFileTable();

	//m_nROMSelection = 0;

	return TRUE;  
	// return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}
