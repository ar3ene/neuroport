// WndApcnBmpxj.cpp : implementation file
//

#include "stdafx.h"
#include "WndApcnBmpxj.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWndApcnBmpxj

CWndApcnBmpxj::CWndApcnBmpxj()
{
	this->m_pBitmap = NULL;
	m_uTimeId = 0;
	m_nH = 10;
	m_nW = 10;
	m_dwShowTime = 10;
	m_dwTotalTime = 0;
	m_dwTimeB = m_dwTimeE = 0;
}

CWndApcnBmpxj::~CWndApcnBmpxj()
{
	if(this->m_pBitmap){
		delete this->m_pBitmap;
		this->m_pBitmap = NULL;
	}
}


BEGIN_MESSAGE_MAP(CWndApcnBmpxj, CWnd)
	//{{AFX_MSG_MAP(CWndApcnBmpxj)
	ON_WM_PAINT()
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CWndApcnBmpxj message handlers


void CWndApcnBmpxj::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	//CPalette *pOldPal = dc.SelectPalette(this->m_pBitmap->GetP
	if(this->m_pBitmap){
		CDC dcComp;
		dcComp.CreateCompatibleDC(&dc);
		dcComp.SelectObject(this->m_pBitmap);
		BITMAP bitmap;
		m_pBitmap->GetObject(sizeof(bitmap),&bitmap);
		dc.BitBlt(0,0,bitmap.bmWidth,bitmap.bmHeight,&dcComp,0,0,SRCCOPY);
		
		//show progress
		/*
		CRect r1,r2;
		this->GetClientRect(&r1);
		r1.top = r1.bottom -40;
		r2 = r1;
		r2.right = (this->m_dwShowTime/this->m_dwTotalTime)*r1.Width();
		//dc.FillSolidRect(r1,0xFF000000);
		dc.FillSolidRect(r2,0xFFFFFFFF);
		TRACE("%d %d \n", m_dwShowTime,m_dwTotalTime);
		*/
	}
	
	//dc.FillSolidRect(0,0,100,100,0xFF00ff00);
	
}


int CWndApcnBmpxj::setShowBmT(CBitmap *pBm, DWORD dwTime)
{
	if(this->m_pBitmap){
		delete this->m_pBitmap;
		this->m_pBitmap = NULL;
	}
	this->m_pBitmap = pBm;
	BITMAP bitmap;
	m_pBitmap->GetObject(sizeof(bitmap),&bitmap);
	int x = (::GetSystemMetrics(SM_CXSCREEN)-bitmap.bmWidth)/2;
	int y = (::GetSystemMetrics(SM_CYSCREEN)-bitmap.bmHeight)/2;

	CRect rw(x,y,x+bitmap.bmWidth,y+bitmap.bmHeight);

	this->CreateEx(0,::AfxRegisterWndClass(0),_T("spxj"),WS_POPUP|WS_VISIBLE|WS_BORDER, rw,NULL,0);


	//this->m_dwShowTime = dwTime;
	this->m_dwTotalTime = dwTime;
	this->m_dwShowTime = 0;
	this->UpdateWindow();
	this->SetForegroundWindow();
	m_uTimeId = this->SetTimer(1, 100, NULL);
	m_dwTimeE = m_dwTimeB = ::timeGetTime();


	return true;

}

int CWndApcnBmpxj::setShowBmTname(CBitmap *pBm, DWORD dwTime, CString sName)
{
	if(this->m_pBitmap){
		delete this->m_pBitmap;
		this->m_pBitmap = NULL;
	}
	this->m_pBitmap = pBm;
	BITMAP bitmap;
	m_pBitmap->GetObject(sizeof(bitmap),&bitmap);
	int x = (::GetSystemMetrics(SM_CXSCREEN)-bitmap.bmWidth)/2;
	int y = (::GetSystemMetrics(SM_CYSCREEN)-bitmap.bmHeight)/2;

	CRect rw(x,y,x+bitmap.bmWidth,y+bitmap.bmHeight);

	this->CreateEx(0, ::AfxRegisterWndClass(0), sName, WS_POPUP | WS_VISIBLE | WS_BORDER, rw, NULL, 0);


	//this->m_dwShowTime = dwTime;
	this->m_dwTotalTime = dwTime;
	this->m_dwShowTime = 0;
	this->UpdateWindow();
	this->SetForegroundWindow();
	m_uTimeId = this->SetTimer(1, 100, NULL);
	m_dwTimeE=m_dwTimeB = ::timeGetTime();


	return true;

}

void CWndApcnBmpxj::OnTimer(UINT_PTR nIDEvent) 
{

	m_dwTimeE=  timeGetTime();
	m_dwShowTime = m_dwTimeE = m_dwTimeB;

	if(this->m_dwShowTime <this->m_dwTotalTime){
		this->m_dwShowTime += 10;
		TRACE("Splash show time%d! \n", m_dwShowTime);
	}else{
		this->ShowWindow(SW_HIDE);
		KillTimer(m_uTimeId);
		TRACE("Splash hide time! \n");
		return;
	}

	CWnd::OnTimer(nIDEvent);
}
