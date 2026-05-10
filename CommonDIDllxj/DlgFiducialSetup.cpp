// DlgFiducialSetup.cpp : implementation file
//

#include "stdafx.h"
#include "DlgFiducialSetup.h"
#include "afxdialogex.h"


// CDlgFiducialSetup dialog

IMPLEMENT_DYNAMIC(CDlgFiducialSetup, CDialogEx)

CDlgFiducialSetup::CDlgFiducialSetup(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgFiducialSetup::IDD, pParent)
	, m_dPosx(0)
	, m_dPosy(0)
	, m_dPosz(0)
	, m_sName(_T(""))
{

}

CDlgFiducialSetup::~CDlgFiducialSetup()
{
}

void CDlgFiducialSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_POSITION_X, m_dPosx);
	DDX_Text(pDX, IDC_EDIT_POSITION_Y, m_dPosy);
	DDX_Text(pDX, IDC_EDIT_POSITION_Z, m_dPosz);
	DDX_Text(pDX, IDC_EDIT_NAME, m_sName);
}


BEGIN_MESSAGE_MAP(CDlgFiducialSetup, CDialogEx)
	ON_BN_CLICKED(IDOK, &CDlgFiducialSetup::OnBnClickedOk)
END_MESSAGE_MAP()


// CDlgFiducialSetup message handlers


void CDlgFiducialSetup::OnBnClickedOk()
{
	this->UpdateData();

	CDialogEx::OnOK();
}


BOOL CDlgFiducialSetup::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	this->UpdateData(false);

	return TRUE;   
}
