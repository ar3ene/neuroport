 
#include "stdafx.h"
#include "stdafx.h"
#include "DlgInputString.h"
#include "..\CommonUIDll\resourceCommonUIDll.h"
 

CDlgInputString::CDlgInputString(CWnd* pParent /*=NULL*/)
	//: CDialog(CDlgInputString::IDD, pParent)
	: CDialog(IDD_INPUT_STRING, pParent)
{
	//{{AFX_DATA_INIT(CDlgInputString)
	m_sInputName = _T("Input");
	//}}AFX_DATA_INIT
}


void CDlgInputString::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgInputString)
	DDX_Text(pDX, IDC_EDIT_INPUT_STRING, m_sInputName);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgInputString, CDialog)
	//{{AFX_MSG_MAP(CDlgInputString)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgInputString message handlers

void CDlgInputString::OnOK() 
{

	this->UpdateData();

	CDialog::OnOK();
}

BOOL CDlgInputString::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	this->UpdateData(false);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
