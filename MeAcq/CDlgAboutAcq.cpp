// CDlgAboutAcq.cpp : implementation file
//

#include "pch.h"
#include "MeAcq.h"
#include "CDlgAboutAcq.h"


// CDlgAboutAcq

//IMPLEMENT_DYNAMIC(CDlgAboutAcq, CWnd)

CDlgAboutAcq::CDlgAboutAcq()
	:CDialogEx(IDD_ABOUTBOX)
{

}

CDlgAboutAcq::~CDlgAboutAcq()
{
}

void CDlgAboutAcq::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}
BEGIN_MESSAGE_MAP(CDlgAboutAcq, CWnd)
	ON_BN_CLICKED(IDOK, &CDlgAboutAcq::OnBnClickedOk)
END_MESSAGE_MAP()





//// CAboutDlg dialog used for App About
//
//class CAboutDlg : public CDialogEx
//{
//public:
//	CAboutDlg();
//
//	// Dialog Data
//#ifdef AFX_DESIGN_TIME
//	enum { IDD = IDD_ABOUTBOX };
//#endif
//
//protected:
//	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
//
//// Implementation
//protected:
//	DECLARE_MESSAGE_MAP()
//};

//CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
//{
//}
//
//void CAboutDlg::DoDataExchange(CDataExchange* pDX)
//{
//	CDialogEx::DoDataExchange(pDX);
//}
//
//BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
//END_MESSAGE_MAP()



void CDlgAboutAcq::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}
