// DlgScreenShotxj.cpp : implementation file
//

#include "stdafx.h"
#include "DlgScreenShotxj.h"


CDlgScreenShotxj::CDlgScreenShotxj(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgScreenShotxj::IDD, pParent)
	, m_bDestroyWnd(true)
{

	this->m_pScreenCaptureWin = NULL;
}


void CDlgScreenShotxj::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgScreenShotxj)
	DDX_Control(pDX, IDC_SCREEN_SHOT_CANVAS, m_staticScreenShotCanvas);
	DDX_Control(pDX, IDC_BTN_SAVE_IMAGE, m_btnCaptSave);
	DDX_Control(pDX, IDC_BTN_CAPTURE_COPY, m_btnCaptureCpy);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, ID_SCREENSHOT_SAVE, m_btnSaveCaptured);
}


BEGIN_MESSAGE_MAP(CDlgScreenShotxj, CDialog)
	//{{AFX_MSG_MAP(CDlgScreenShotxj)
	ON_BN_CLICKED(IDC_BTN_SAVE_IMAGE, OnBtnSaveImage)
	ON_BN_CLICKED(IDC_BTN_CAPTURE_COPY, OnBtnCaptureCopy)
	ON_WM_PAINT()
	ON_BN_CLICKED(ID_SCREENSHOT_SAVE, OnScreenshotSave)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, &CDlgScreenShotxj::OnBnClickedOk)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgScreenShotxj message handlers

int CDlgScreenShotxj::cleanCaptureWin()
{
	if(this->m_pScreenCaptureWin){
		delete this->m_pScreenCaptureWin;
		this->m_pScreenCaptureWin = NULL;
	}
	return true;
}

int CDlgScreenShotxj::initCaptureCpy()
{
  /*  this->m_hbmCaptCpy = (HBITMAP)LoadImage(::GetModuleHandle(NULL), MAKEINTRESOURCE(IDB_CAPTURECPY), 
		IMAGE_BITMAP, 0, 0, LR_DEFAULTSIZE|LR_CREATEDIBSECTION); 
	
    if (m_hbmCaptCpy == NULL){ 
        m_hbmCaptCpy = (HBITMAP)LoadImage(NULL, "capturec.bmp", IMAGE_BITMAP,
			0, 0, LR_LOADFROMFILE|LR_CREATEDIBSECTION|LR_DEFAULTSIZE); 
	}
	
	ASSERT(m_hbmCaptCpy);
	
	this->m_hbmCaptSave = (HBITMAP)::LoadImage(::GetModuleHandle(NULL),MAKEINTRESOURCE(IDB_CAPTURESAVE), 
		IMAGE_BITMAP, 0, 0, LR_DEFAULTSIZE|LR_CREATEDIBSECTION); 
	
	if(NULL == this->m_hbmCaptSave){
        m_hbmCaptSave = (HBITMAP)LoadImage(NULL, "capturesave.bmp", IMAGE_BITMAP,
			0, 0, LR_LOADFROMFILE|LR_CREATEDIBSECTION|LR_DEFAULTSIZE); 
	}
	
	ASSERT(m_hbmCaptSave);

	if(this->m_hbmCaptCpy){
		this->m_btnCaptureCpy.SetBitmap(this->m_hbmCaptCpy);
		this->m_btnCaptureCpy.Invalidate();
	}
	if(this->m_hbmCaptSave){
		this->m_btnCaptSave.SetBitmap(this->m_hbmCaptSave);
		this->m_btnCaptSave.Invalidate();
	}
	
	
	*/
	return true;

}

void CDlgScreenShotxj::OnBtnSaveImage() 
{	
	//if (m_pScreenCaptureWin){
	//	if (m_pScreenCaptureWin->m_pCbmRect){
	//		if (IDYES == AfxMessageBox(_T("would you like to save the captured image?"), MB_YESNO)){
	//			m_pScreenCaptureWin->saveBitmap2Cimage2File();
	//		}
	//	}
	//}

	this->cleanCaptureWin();

	this->m_pScreenCaptureWin = new CScreenCaptureWin();
	this->m_pScreenCaptureWin->screen2Bitmap();
	this->m_pScreenCaptureWin->b_save2tempFile = true;

	m_pScreenCaptureWin->initSCwin();
}

void CDlgScreenShotxj::OnBtnCaptureCopy() 
{
	//if (m_pScreenCaptureWin){
	//	if (m_pScreenCaptureWin->m_pCbmRect){
	//		if (IDYES == AfxMessageBox(_T("would you like to save the captured image?"), MB_YESNO)){
	//			m_pScreenCaptureWin->saveBitmap2Cimage2File();
	//		}
	//	}
	//}
	this->cleanCaptureWin();
	this->m_pScreenCaptureWin = new CScreenCaptureWin();
	this->m_pScreenCaptureWin->screen2Bitmap();
	this->m_pScreenCaptureWin->b_save2tempFile = false;

	m_pScreenCaptureWin->initSCwin();
}


BOOL CDlgScreenShotxj::DestroyWindow() 
{
	if(this->m_bDestroyWnd){
		if(this->m_pScreenCaptureWin){
			delete this->m_pScreenCaptureWin;
			this->m_pScreenCaptureWin = NULL;
		}
	}

	return CDialog::DestroyWindow();
}

void CDlgScreenShotxj::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	this->m_staticScreenShotCanvas.m_pScreenCaptureWin = this->m_pScreenCaptureWin;
	/*
		CDC *pDC = this->m_staticScreenShotCanvas.GetDC();
		CRect r;
		this->m_staticScreenShotCanvas.GetClientRect(&r);
		pDC->FillSolidRect(r,0xFF000000);
	if(this->m_pScreenCaptureWin &&
		this->m_pScreenCaptureWin->m_pCbmRect){
		BITMAP bm;
		this->m_pScreenCaptureWin->m_pCbmRect->GetBitmap(&bm);

		//this->GetClientRect(&r);

		CDC memDC;
		memDC.CreateCompatibleDC(&dc);
		memDC.SelectObject(this->m_pScreenCaptureWin->m_pCbmRect);
		//dc.StretchBlt(12,16, r.Width()-24,r.Height()/2 -10,&memDC,0,0,bm.bmWidth, bm.bmHeight,SRCCOPY);
		//get normalize ration;

		
		int ms = bm.bmWidth;
		if(ms < bm.bmHeight) ms = bm.bmHeight;
		float ra = ms/r.Width();
		while((bm.bmWidth/ra) > r.Width()){
			ra += 1;
		}
		int sw = bm.bmWidth/ra;
		int sh = bm.bmHeight/ra;
		//
	/*	int md = r.Width();
		if(md.
		*/
		//pDC->StretchBlt(1,1,sw-1, sh-1,&memDC,0,0,bm.bmWidth,bm.bmHeight,SRCCOPY);
/*		dc.FillSolidRect(10,10,r.Width(),r.Width(),0xFF000000);
		//
		dc.StretchBlt(10,10,sw-1, sh-1,&memDC,0,0,bm.bmWidth,bm.bmHeight,SRCCOPY);
	}
	this->m_staticScreenShotCanvas.ReleaseDC(pDC);
	*/
	
}


void CDlgScreenShotxj::OnOK() 
{
	this->m_bDestroyWnd = false;
	//user distroy;
	CDialog::OnOK();
}

void CDlgScreenShotxj::OnScreenshotSave() 
{
	if(this->m_pScreenCaptureWin && this->m_pScreenCaptureWin->m_hDibF){
		this->m_pScreenCaptureWin->saveBitmap2File();
	}
}

BOOL CDlgScreenShotxj::OnInitDialog()
{
	CDialog::OnInitDialog();

	this->m_bmpSaveCaptured.LoadBitmap(IDB_CAPTURED_SAVE);
	this->m_bmpCaptSav.LoadBitmap(IDB_CAPTURESAVE);
	this->m_bmpCaptCpy.LoadBitmap(IDB_CAPTURECPY);
	this->m_btnSaveCaptured.SetBitmap((HBITMAP)m_bmpSaveCaptured);
	this->m_btnCaptSave.SetBitmap((HBITMAP)m_bmpCaptSav);
	this->m_btnCaptureCpy.SetBitmap((HBITMAP)m_bmpCaptCpy);

	return TRUE;   
}


void CDlgScreenShotxj::OnBnClickedOk()
{
	this->m_bDestroyWnd = false;
	CDialog::OnOK();
}
