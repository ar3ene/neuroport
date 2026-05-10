// DlgHardwareSetup.cpp : implementation file
//

#include "stdafx.h"
//#include "MeAcqManager.h"
#include "DlgHardwareSetup.h"
#include "afxdialogex.h"


// CDlgHardwareSetup dialog

IMPLEMENT_DYNAMIC(CDlgHardwareSetup, CDialogEx)

CDlgHardwareSetup::CDlgHardwareSetup(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgHardwareSetup::IDD, pParent)
	, m_pHardWareInfoxj(NULL)
{

}

CDlgHardwareSetup::~CDlgHardwareSetup()
{
}

void CDlgHardwareSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CMB_HARDWARE_MODE, m_nHardwareMode);
}


BEGIN_MESSAGE_MAP(CDlgHardwareSetup, CDialogEx)
	ON_CBN_SELCHANGE(IDC_CMB_HARDWARE_MODE, &CDlgHardwareSetup::OnCbnSelchangeCmbHardwareMode)
END_MESSAGE_MAP()


// CDlgHardwareSetup message handlers


void CDlgHardwareSetup::OnCbnSelchangeCmbHardwareMode()
{
	// TODO: Add your control notification handler code here
}


BOOL CDlgHardwareSetup::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	 

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


int CDlgHardwareSetup::initHardwareMode()
{
	return 0;
}
