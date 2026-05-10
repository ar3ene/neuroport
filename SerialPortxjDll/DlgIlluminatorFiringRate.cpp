// DlgIlluminatorFiringRate.cpp : implementation file
//

#include "stdafx.h"
//#include "SerialPortxjDll.h"
#include "DlgIlluminatorFiringRate.h"


// CDlgIlluminatorFiringRate dialog

IMPLEMENT_DYNAMIC(CDlgIlluminatorFiringRate, CDialog)
CDlgIlluminatorFiringRate::CDlgIlluminatorFiringRate(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgIlluminatorFiringRate::IDD, pParent)
	, m_nFiringRate(0)
	, m_nTypeOfSystem(POLARIS_SYSTEM)
{
}

CDlgIlluminatorFiringRate::~CDlgIlluminatorFiringRate()
{
}

void CDlgIlluminatorFiringRate::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_20HZ, m_nFiringRate);
}


BEGIN_MESSAGE_MAP(CDlgIlluminatorFiringRate, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CDlgIlluminatorFiringRate message handlers

void CDlgIlluminatorFiringRate::OnBnClickedOk()
{
	UpdateData( true );
	//WriteINIParm( "POLARIS Options", "Activation Rate", m_nFiringRate );
	CDialog::OnOK();
}

BOOL CDlgIlluminatorFiringRate::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	ReadINIParm( "POLARIS Options", "Activation Rate", "0", sizeof(int), &m_nFiringRate );

	/*
	 * Polaris Accedo system only supoorts default activation rate of 20Hz. 
	 */
	if( m_nTypeOfSystem == ACCEDO_SYSTEM ){
		GetDlgItem(IDC_30HZ)->EnableWindow( FALSE);
		GetDlgItem(IDC_60HZ)->EnableWindow( FALSE);
	}/* if */

	UpdateData( false );
	return TRUE;  // return TRUE unless you set the focus to a control
}
