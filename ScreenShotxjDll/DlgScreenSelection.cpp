// DlgScreenSelection.cpp : implementation file
//

#include "stdafx.h"
#include "DlgScreenSelection.h"
#include "afxdialogex.h"


// CDlgScreenSelection dialog

IMPLEMENT_DYNAMIC(CDlgScreenSelection, CDialogEx)

CDlgScreenSelection::CDlgScreenSelection(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgScreenSelection::IDD, pParent)
{
	m_rect.SetRectEmpty();
	m_tracker.m_nStyle = CRectTracker::dottedLine;
	m_pMeScreenCapture = NULL;

	//this->m_pCbmRect = NULL;
	//this->m_pCbmScreen = NULL;
	this->b_selectRect = false;

}

CDlgScreenSelection::~CDlgScreenSelection()
{
	this->cleanBmp();
}

void CDlgScreenSelection::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgScreenSelection, CDialogEx)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_SETCURSOR()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

BOOL CDlgScreenSelection::OnInitDialog()
{
	CDialog::OnInitDialog();

	AfxGetMainWnd()->ShowWindow(SW_HIDE);
	::Sleep(333);

	if (m_pMeScreenCapture){
		if (!m_pMeScreenCapture->CaptureScreen()) {
			EndDialog(IDCANCEL);
		}

	}
	//screen2Bitmap();

	const int cx = ::GetSystemMetrics(SM_CXSCREEN);
	const int cy = ::GetSystemMetrics(SM_CYSCREEN);
	SetWindowPos(&CWnd::wndTopMost, 0, 0, cx, cy, SWP_SHOWWINDOW);



	return TRUE;
}

BOOL CDlgScreenSelection::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

void CDlgScreenSelection::OnPaint()
{
	CPaintDC dc(this);

	if (m_pMeScreenCapture){
		m_pMeScreenCapture->Draw(dc.GetSafeHdc(), 0, 0);
 	}

	m_tracker.Draw(&dc);

	//CDC memDC;
	//memDC.CreateCompatibleDC(&dc);
	//CBitmap *pOld = memDC.SelectObject(m_pCbmScreen);
	//dc.BitBlt(0, 0, this->m_iScreenW, this->m_iScreenH, &memDC, 0, 0, SRCCOPY);

	//memDC.SelectObject(pOld);



}


BOOL CDlgScreenSelection::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	::SetCursor(::LoadCursor(NULL, IDC_CROSS));

	return CDialogEx::OnSetCursor(pWnd, nHitTest, message);
}

void CDlgScreenSelection::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_tracker.TrackRubberBand(this, point);
	m_tracker.GetTrueRect(m_rect);

	this->m_startPt = point;
	this->b_selectRect = true;

	EndDialog(IDOK);
}


void CDlgScreenSelection::OnLButtonUp(UINT nFlags, CPoint point)
{
	this->m_endPt = point;
	this->b_selectRect = false;
	this->ShowWindow(SW_HIDE);

	//this->getSelectBitmap();
	//this->CBitmap2Dib();//for test only;


	////there are two selection,
	//if (this->b_save2tempFile){
	//	this->saveBitmap2File();
	//}
	//else{
	//	//this->saveBitmap2temp();
	//	//copy to clipboard;
	//	this->copyBitmap2Clipboard();
	//}

	CDialogEx::OnLButtonUp(nFlags, point);
}


void CDlgScreenSelection::OnMouseMove(UINT nFlags, CPoint point)
{
	//if (!this->b_selectRect){
	//	CWnd::OnMouseMove(nFlags, point);//not begin to select rect;
	//	return;
	//}


	//CDC *pDC = this->GetDC();

	////redraw image;
	//CDC memDC;
	//memDC.CreateCompatibleDC(pDC);
	//CBitmap *pOld = memDC.SelectObject(this->m_pCbmScreen);

	//pDC->BitBlt(0, 0, m_iScreenW, m_iScreenH, &memDC, 0, 0, SRCCOPY);

	//memDC.SelectObject(pOld);

	////redraw line;
	//CPoint rightTop(point.x, this->m_startPt.y);
	//CPoint leftButton(this->m_startPt.x, point.y);

	////set pen;
	//CPen newPen(PS_DASH, 1, 0xFFFFFFFF);
	//CPen *oldPen = pDC->SelectObject(&newPen);

	//pDC->MoveTo(this->m_startPt);
	//pDC->LineTo(rightTop);
	//pDC->LineTo(point);
	//pDC->LineTo(leftButton);
	//pDC->LineTo(m_startPt);

	//pDC->SelectObject(oldPen);

	//this->ReleaseDC(pDC);

	CDialogEx::OnMouseMove(nFlags, point);
}


int CDlgScreenSelection::getSelectBitmap()
{
	//if (this->m_pCbmRect){
	//	this->m_pCbmRect->DeleteObject();
	//	delete m_pCbmRect;
	//	this->m_pCbmRect = NULL;
	//}
	//this->m_pCbmRect = new CBitmap();

	//int x = __min(this->m_startPt.x, this->m_endPt.x) + 1;
	//int y = __min(this->m_startPt.y, this->m_endPt.y) + 1;
	//int w = ::abs((this->m_endPt.x - this->m_startPt.x) - 1);
	//int h = ::abs((this->m_endPt.y - this->m_startPt.y) - 1);

	//CWnd* pWnd = CWnd::GetDesktopWindow(); ASSERT(pWnd);
	//CWindowDC	dc(pWnd);
	//ASSERT(this->m_pCbmScreen);//must save first;
	//CDC screenDc;
	//screenDc.CreateCompatibleDC(&dc);
	//CBitmap *pOSB = screenDc.SelectObject(this->m_pCbmScreen);

	//this->m_pCbmRect->CreateCompatibleBitmap(&dc, w, h);
	//CDC memDC;
	//memDC.CreateCompatibleDC(&dc);
	//CBitmap *pOldBm = memDC.SelectObject(m_pCbmRect);
	//memDC.BitBlt(0, 0, w, h, &screenDc, x, y, SRCCOPY);
	//memDC.SelectObject(pOldBm);

	//screenDc.SelectObject(pOSB);

	return true;


}


int CDlgScreenSelection::cleanBmp()
{
	//if (this->m_pCbmScreen){
	//	this->m_pCbmScreen->DeleteObject();
	//	delete this->m_pCbmScreen;
	//	this->m_pCbmScreen = NULL;
	//}
	//if (this->m_pCbmRect){
	//	this->m_pCbmRect->DeleteObject();
	//	delete this->m_pCbmRect;
	//	this->m_pCbmRect = NULL;
	//}

	return true;
}


int CDlgScreenSelection::screen2Bitmap()
{
	//this->cleanBmp();//RESET;
	////get screen;
	//CWnd* pWnd = CWnd::GetDesktopWindow(); ASSERT(pWnd);
	//CWindowDC	screenDC(pWnd);
	//CRect r;
	//pWnd->GetWindowRect(r);
	//this->m_iScreenW = r.Width();
	//this->m_iScreenH = r.Height();
	///*
	//CDC screenDC;
	//screenDC.CreateDC("DISPLAY", NULL, NULL, NULL);
	//this->m_iScreenW = screenDC.GetDeviceCaps(HORZRES);
	//this->m_iScreenH = screenDC.GetDeviceCaps(VERTRES);
	//*/

	//this->m_pCbmScreen = new CBitmap();
	//this->m_pCbmScreen->CreateCompatibleBitmap(&screenDC, m_iScreenW, m_iScreenH);

	////transfer the screen to the bitmap;
	//CDC memDC;
	//memDC.CreateCompatibleDC(&screenDC);
	//CBitmap *pOldBm = memDC.SelectObject(m_pCbmScreen);
	//memDC.BitBlt(0, 0, m_iScreenW, m_iScreenH, &screenDC, 0, 0, SRCCOPY);

	//memDC.SelectObject(pOldBm);

	return true;
}
