// DlgMeScreenCapture.cpp : implementation file
//

#include "stdafx.h"
#include "DlgMeScreenCapture.h"
#include "afxdialogex.h"
#include "DlgScreenSelection.h"

// CDlgMeScreenCapture dialog

IMPLEMENT_DYNAMIC(CDlgMeScreenCapture, CDialogEx)

CDlgMeScreenCapture::CDlgMeScreenCapture(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgMeScreenCapture::IDD, pParent)
	, m_pMeScreenCapturexj(NULL)
{

}

CDlgMeScreenCapture::~CDlgMeScreenCapture()
{
}

void CDlgMeScreenCapture::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgMeScreenCapture, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_CAPTURE_ENTIRE_SCREEN, &CDlgMeScreenCapture::OnBnClickedBtnCaptureEntireScreen)
	ON_BN_CLICKED(IDC_BTN_TOP_WINDOW, &CDlgMeScreenCapture::OnBnClickedBtnTopWindow)
	ON_BN_CLICKED(ID_SCREENSHOT_SELECT_AREA, &CDlgMeScreenCapture::OnBnClickedScreenshotSelectArea)
	ON_BN_CLICKED(IDOK, &CDlgMeScreenCapture::OnBnClickedOk)
END_MESSAGE_MAP()


// CDlgMeScreenCapture message handlers


void CDlgMeScreenCapture::OnBnClickedBtnCaptureEntireScreen()
{
	if (!checkInitScreenCapture()) return;

	CWnd* pWnd = AfxGetMainWnd();
	pWnd->ShowWindow(SW_HIDE);
	::Sleep(333);

	if (m_pMeScreenCapturexj){
		m_pMeScreenCapturexj->CaptureScreen();
	}

	pWnd->ShowWindow(SW_SHOW);

	updateAllViews();
}


void CDlgMeScreenCapture::OnBnClickedBtnTopWindow()
{
	if (!checkInitScreenCapture()) return;

	CWnd* pWnd = AfxGetMainWnd();
	pWnd->ShowWindow(SW_HIDE);
	::Sleep(111);

	HWND hWnd = ::GetForegroundWindow();
	m_pMeScreenCapturexj->CaptureWindow(hWnd);

	pWnd->ShowWindow(SW_SHOW);

	updateAllViews();
}


void CDlgMeScreenCapture::OnBnClickedScreenshotSelectArea()
{
	if (!checkInitScreenCapture()) return;

	CRect rect;
	CDlgScreenSelection dlg;// (rect);
	dlg.DoModal();
	rect = dlg.m_rect;

	m_pMeScreenCapturexj->CaptureRect(rect);

	AfxGetMainWnd()->ShowWindow(SW_SHOW);

	updateAllViews();


}


void CDlgMeScreenCapture::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	CDialogEx::OnOK();
}


int CDlgMeScreenCapture::checkInitScreenCapture()
{
	if (!m_pMeScreenCapturexj){
		m_pMeScreenCapturexj = new CMeScreenCapturexj();
		if (!m_pMeScreenCapturexj) return false;
	}
	return true;
}


int CDlgMeScreenCapture::updateAllViews()
{
	return 0;
}
