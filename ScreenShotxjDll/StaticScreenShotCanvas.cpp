// StaticScreenShotCanvas.cpp : implementation file
//

#include "stdafx.h"
//include "	\ add additional includes here"
#include "StaticScreenShotCanvas.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CStaticScreenShotCanvas

CStaticScreenShotCanvas::CStaticScreenShotCanvas()
{
	this->m_pScreenCaptureWin = NULL;
}

CStaticScreenShotCanvas::~CStaticScreenShotCanvas()
{
}


BEGIN_MESSAGE_MAP(CStaticScreenShotCanvas, CStatic)
	//{{AFX_MSG_MAP(CStaticScreenShotCanvas)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStaticScreenShotCanvas message handlers

void CStaticScreenShotCanvas::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	CRect r;
	this->GetClientRect(&r);
	dc.FillSolidRect(r,0x00FFFFFF);
	if(this->m_pScreenCaptureWin &&this->m_pScreenCaptureWin->m_pCbmRect){
		HBITMAP hBmp = (HBITMAP)this->m_pScreenCaptureWin->m_pCbmRect->GetSafeHandle();//->GetBitmap(&bm);
		//BITMAP bm;
		//this->m_pScreenCaptureWin->m_pCbmRect->GetBitmap(&bm);
		BITMAP bm;
		::GetObject(hBmp, sizeof(BITMAP), &bm);

		float ms = bm.bmWidth;
		if(ms < bm.bmHeight) ms = bm.bmHeight;
		float ra = ms/r.Width();
		while((bm.bmWidth/ra) > r.Width()){
			ra += 0.1;
		}
		while((bm.bmHeight/ra) > r.Height()){
			ra += 0.1;
		}
		int sw = bm.bmWidth/ra;
		int sh = bm.bmHeight/ra;
		//
		//dc.FillSolidRect(0,0,sw,sh,0xFF000000);
		//
		int x = (r.Width() - sw)/2;
		int y = (r.Height() - sh)/2;

		//high quality;
		//::GetObject(&bm, sizeof(BITMAP), &bm);

		// check for valid size
		if((bm.bmWidth > sw && bm.bmHeight < sh) || (bm.bmWidth < sw && bm.bmHeight > sh)){
			return;
		}

		//HDC hDC = ::GetDC(NULL);
		BITMAPINFO *pbi = PrepareRGBBitmapInfo((WORD)bm.bmWidth, (WORD)bm.bmHeight);

		BYTE *pData = new BYTE[pbi->bmiHeader.biSizeImage];

		::GetDIBits(dc.m_hDC, hBmp, 0, bm.bmHeight, pData, pbi, DIB_RGB_COLORS);

		delete pbi;
		pbi = PrepareRGBBitmapInfo(sw, sh);
		BYTE *pData2 = new BYTE[pbi->bmiHeader.biSizeImage];

		if(bm.bmWidth >= sw && bm.bmHeight >= sh){
			ShrinkDataInt(pData, (WORD)bm.bmWidth, (WORD)bm.bmHeight,pData2, sw, sh);
		}else{
			EnlargeDataInt(pData,(WORD)bm.bmWidth, (WORD)bm.bmHeight,pData2, sw, sh);
		}

		::StretchDIBits(dc.m_hDC, x, y, sw, sh, 0, 0, sw, sh, (const void FAR *)pData2,pbi, DIB_RGB_COLORS, SRCCOPY );

		delete pbi;
		delete pData;
		delete pData2;

/*	
	HBITMAP hResBmp = ::CreateCompatibleBitmap(memDC.m_hDC,sw,sh);  

	
	::SetDIBits(memDC.m_hDC, 
		hResBmp, 
		0, 
		sh, 
		pData2, 
		pbi, 
		DIB_RGB_COLORS);

		dc.StretchBlt(x,y,sw, sh,&memDC,0,0,sw,sh,SRCCOPY);
::ReleaseDC(NULL, hDC);*/






		//dc.StretchBlt(1,1,sw-1, sh-1,&memDC,0,0,bm.bmWidth,bm.bmHeight,SRCCOPY);
		//dc.StretchBlt(x,y,sw, sh,&memDC,0,0,bm.bmWidth,bm.bmHeight,SRCCOPY);
	}

}
