// ScreenCaptureWin.cpp : implementation file
//

#include "stdafx.h"
//#include "mvs.h"
#include "ScreenCaptureWin.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CScreenCaptureWin

CScreenCaptureWin::CScreenCaptureWin()
{
	this->m_pCbmScreen = NULL;
	this->b_selectRect = false;
	this->b_save2tempFile = FALSE;
	this->m_pCbmRect = NULL;
	this->m_hDibF = NULL;
	this->m_FilePath = "SnapImageTemp.BMP";
}

CScreenCaptureWin::~CScreenCaptureWin()
{
	try{
		cleanBmp();
	}catch(...){
		TRACE("clean bitmap error\n");
		ASSERT(FALSE);
	}
}


BEGIN_MESSAGE_MAP(CScreenCaptureWin, CWnd)
	//{{AFX_MSG_MAP(CScreenCaptureWin)
	ON_WM_CHAR()
	ON_WM_PAINT()
	ON_WM_SETCURSOR()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CScreenCaptureWin message handlers

int CScreenCaptureWin::initSCwin()
{
	// Register a class
	CString strClass = ::AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
											 ::LoadCursor(NULL, _T("nodrop.cur")),
							                 (HBRUSH)::GetStockObject(BLACK_BRUSH));
	// Define window style and size
	DWORD dwStyle = WS_VISIBLE | WS_POPUP;
	RECT rc;
	rc.top = 0;
	rc.left = 0;
	rc.right = ::GetSystemMetrics(SM_CXSCREEN);
	rc.bottom = ::GetSystemMetrics(SM_CYSCREEN);

	if (!this->CreateEx(0,
				  strClass,
				  _T("Screen Capture Window"),
				  dwStyle,
				  rc.left, rc.top,
				  rc.right - rc.left, rc.bottom - rc.top,
				  NULL,
				  NULL)) {
		return FALSE;
	}

	// Ensure window is visible
	UpdateWindow();

	return TRUE;
}

int CScreenCaptureWin::cleanBmp()
{
	if(this->m_pCbmScreen){
		this->m_pCbmScreen->DeleteObject();
		delete this->m_pCbmScreen;
		this->m_pCbmScreen = NULL;
	}
	if(this->m_pCbmRect){
		this->m_pCbmRect->DeleteObject();
		delete this->m_pCbmRect;
		this->m_pCbmRect = NULL;
	}
	if(this->m_hDibF){
		::GlobalFree(this->m_hDibF);
		this->m_hDibF = NULL;
	}
	return true;
}

void CScreenCaptureWin::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if((nChar == 'x')||(nChar == 'X')){
		this->ShowWindow(SW_HIDE);
		this->CBitmap2Dib();
	}

	CWnd::OnChar(nChar, nRepCnt, nFlags);
}


void CScreenCaptureWin::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	/*dc.SelectObject(this->m_pCbmScreen);*/
	
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap *pOld = memDC.SelectObject(m_pCbmScreen);
	dc.BitBlt(0,0,this->m_iScreenW,this->m_iScreenH,&memDC,0,0,SRCCOPY);

	memDC.SelectObject(pOld);
	
	//TRACE("paint:sW:%d  sH%d  \n", m_iScreenW, m_iScreenH);
}

BOOL CScreenCaptureWin::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	::SetCursor(::LoadCursor(NULL,IDC_CROSS));
	return CWnd::OnSetCursor(pWnd, nHitTest, message);
}

void CScreenCaptureWin::OnLButtonDown(UINT nFlags, CPoint point) 
{
	this->m_startPt = point;
	this->b_selectRect = true;
	CWnd::OnLButtonDown(nFlags, point);
}



void CScreenCaptureWin::OnMouseMove(UINT nFlags, CPoint point) 
{
	if(!this->b_selectRect){
		CWnd::OnMouseMove(nFlags, point);//not begin to select rect;
		return;
	}


	CDC *pDC = this->GetDC();
	
	//redraw image;
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap *pOld = memDC.SelectObject(this->m_pCbmScreen);

	pDC->BitBlt(0,0,m_iScreenW, m_iScreenH,&memDC,0,0,SRCCOPY);

	memDC.SelectObject(pOld);

	//redraw line;
	CPoint rightTop(point.x, this->m_startPt.y);
	CPoint leftButton(this->m_startPt.x, point.y);

	//set pen;
	CPen newPen(PS_DASH,1,0xFFFFFFFF);
	CPen *oldPen = pDC->SelectObject(&newPen);

	pDC->MoveTo(this->m_startPt);
	pDC->LineTo(rightTop);
	pDC->LineTo(point);
	pDC->LineTo(leftButton);
	pDC->LineTo(m_startPt);

	pDC->SelectObject(oldPen);

	this->ReleaseDC(pDC);


	CWnd::OnMouseMove(nFlags, point);
}

void CScreenCaptureWin::OnLButtonUp(UINT nFlags, CPoint point) 
{
	this->m_endPt = point;
	this->b_selectRect = false;
	this->ShowWindow(SW_HIDE);

	this->getSelectBitmap();
	this->CBitmap2Dib();//for test only;
	
	
	//there are two selection,
	if(this->b_save2tempFile){
		//this->saveBitmap2Cimage2File();
		this->saveBitmap2File();
	}else{
		//this->saveBitmap2temp();
		//copy to clipboard;
		this->copyBitmap2Clipboard();
	}
/*	*/
	
	CWnd::OnLButtonUp(nFlags, point);
}

int CScreenCaptureWin::screen2Bitmap()
{
	this->cleanBmp();//RESET;
	//get screen;
	CWnd* pWnd = CWnd::GetDesktopWindow(); ASSERT(pWnd);
	CWindowDC	screenDC(pWnd);
	CRect r;	
	pWnd->GetWindowRect(r);
	this->m_iScreenW = r.Width();
	this->m_iScreenH = r.Height();
	/*
	CDC screenDC;
	screenDC.CreateDC("DISPLAY", NULL, NULL, NULL); 
	this->m_iScreenW = screenDC.GetDeviceCaps(HORZRES);
	this->m_iScreenH = screenDC.GetDeviceCaps(VERTRES);
	*/

	this->m_pCbmScreen = new CBitmap();
	this->m_pCbmScreen->CreateCompatibleBitmap(&screenDC,m_iScreenW,m_iScreenH);
 
	//transfer the screen to the bitmap;
	CDC memDC;
	memDC.CreateCompatibleDC(&screenDC);
	CBitmap *pOldBm = memDC.SelectObject(m_pCbmScreen);
	memDC.BitBlt(0,0, m_iScreenW, m_iScreenH, &screenDC, 0,0, SRCCOPY);	

	memDC.SelectObject(pOldBm);
	
	return true;
}

int CScreenCaptureWin::getSelectBitmap()
{
	if(this->m_pCbmRect){
		this->m_pCbmRect->DeleteObject();
		delete m_pCbmRect;
		this->m_pCbmRect = NULL;
	}
	this->m_pCbmRect = new CBitmap();

	int x = __min(this->m_startPt.x, this->m_endPt.x) + 1;
	int y = __min(this->m_startPt.y, this->m_endPt.y) + 1;
	int w = ::abs((this->m_endPt.x - this->m_startPt.x)-1) ;
	int h = ::abs((this->m_endPt.y - this->m_startPt.y)-1) ;
	
	//TRACE("x:%d y:%d w:%d h:%d \n", x, y, w,h);
	//here is a bug which show a black window when use memory drawing;
	/*
	CDC *pDC = this->GetDC();

	this->m_pCbmRect->CreateCompatibleBitmap(pDC,w,h);
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap *pOldBm = memDC.SelectObject(m_pCbmRect);
	memDC.BitBlt(0,0,w,h,pDC,x,y,SRCCOPY);
	memDC.SelectObject(pOldBm);
	
	this->ReleaseDC(pDC);//new added;
	*/
	CWnd* pWnd = CWnd::GetDesktopWindow(); ASSERT(pWnd);
	CWindowDC	dc(pWnd);
	ASSERT(this->m_pCbmScreen);//must save first;
	CDC screenDc;
	screenDc.CreateCompatibleDC(&dc);
	CBitmap *pOSB = screenDc.SelectObject(this->m_pCbmScreen);

	this->m_pCbmRect->CreateCompatibleBitmap(&dc,w,h);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	CBitmap *pOldBm = memDC.SelectObject(m_pCbmRect);
	memDC.BitBlt(0,0,w,h,&screenDc,x,y,SRCCOPY);
	memDC.SelectObject(pOldBm);
	
	screenDc.SelectObject(pOSB);

	return true;
}

int CScreenCaptureWin::saveBitmap2File()
{
	ASSERT(this->m_hDibF);
	ASSERT(this->m_bmFileHdr.bfSize >0);

	TCHAR szFilter[] = _T("BMP Files(*.BMP)|*.BMP|All Files(*.*)|*.*||");

	CFileDialog FileDlg( FALSE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, szFilter );
	if( FileDlg.DoModal() == IDOK ){
		CString PathName = FileDlg.GetPathName();

		//check end;
		CString tmp = PathName;
		tmp.MakeLower();
		int len = PathName.GetLength();
		if(len > 4) len = len -4;
		if(-1 == tmp.Find(_T(".bmp"),len)){
			PathName += _T(".bmp");
		}

		CFile file(PathName, CFile::modeCreate | CFile::modeWrite); 
		try{

			file.Write(this->m_hDibF,m_bmFileHdr.bfSize);
			file.Flush();
			file.Close();
		}catch(CFileException* e){
			file.Abort();
			TRACE(_T("save file err:%d \n"), ::GetLastError());
			return false;
		}

	}
	return true;
}
 
int CScreenCaptureWin::saveBitmap2Cimage2File()
{
	if (!m_pCbmRect){
		::AfxMessageBox(_T("No selected image data"));
		return false;
	}

 	//TCHAR *CImageObject::szExtensions[] = { _T(".BMP"), _T(".GIF"), _T(".PCX"), _T(".TGA"), _T(".JPG"), _T(".TIF"), _T("") };

	TCHAR szFilter[] = _T("BMP Files(*.BMP)|*.bmp|Gif Files(*.GIF)|*.gif|JPG Files(*.JPG)|*.jpg| PNG Files(*.PNG)|*.png|All Files(*.*)|*.*||");

	CFileDialog FileDlg(FALSE, NULL, NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, szFilter);
	if (FileDlg.DoModal() == IDOK){
		CString PathName = FileDlg.GetPathName();

		CImage	img;
		img.Attach((HBITMAP)m_pCbmRect->Detach());

		try{
			img.Save(PathName);
		}
		catch (CFileException *e){
 			TRACE(_T("save file err:%d \n"), ::GetLastError());
			return false;
		}

	}
	return true;
}

int CScreenCaptureWin::CBitmap2Dib()
{
	//get the bitmap information;

    BITMAP bmp; 
	::memset(&bmp,0,sizeof(BITMAP));

    PBITMAPINFO pBitmapInfo; 
    WORD    cClrBits; 

    // Retrieve the bitmap's color format, width, and height. 
	this->m_pCbmRect->GetObject(sizeof(BITMAP),&bmp);

    // Convert the color format to a count of bits. 
    cClrBits = (WORD)(bmp.bmPlanes * bmp.bmBitsPixel); 
    if (cClrBits == 1) 
        cClrBits = 1; 
    else if (cClrBits <= 4) 
        cClrBits = 4; 
    else if (cClrBits <= 8) 
        cClrBits = 8; 
    else if (cClrBits <= 16) 
        cClrBits = 16; 
    else if (cClrBits <= 24) 
        cClrBits = 24; 
    else cClrBits = 32; 
	//calculate how many colors;
	int colors = 0;
	switch (cClrBits)
	{
		case 1:
			colors = 2;
			break;
		case 4:
			colors = 16;
			break;
		case 8:
			colors = 256;
			break;
		default:
			colors = 0;
	}

	//Calculate
    // Allocate memory for the BITMAPINFO structure. (This structure 
    // contains a BITMAPINFOHEADER structure and an array of RGBQUAD 
    // data structures.) 
    pBitmapInfo = (PBITMAPINFO)LocalAlloc(LPTR, sizeof(BITMAPINFOHEADER) + sizeof(RGBQUAD) * colors); 


    // Initialize the fields in the BITMAPINFO structure. 

    pBitmapInfo->bmiHeader.biSize = sizeof(BITMAPINFOHEADER); 
    pBitmapInfo->bmiHeader.biWidth = bmp.bmWidth; 
    pBitmapInfo->bmiHeader.biHeight = bmp.bmHeight; 
    pBitmapInfo->bmiHeader.biPlanes = bmp.bmPlanes; 
    pBitmapInfo->bmiHeader.biBitCount = bmp.bmBitsPixel; 
    pBitmapInfo->bmiHeader.biCompression = BI_RGB;     // If the bitmap is not compressed, set the BI_RGB flag. 
	

	// Compute the number of bytes in the array of color 
    // indices and store the result in biSizeImage. 
	int nWidthBytes = 0;
	if( bmp.bmBitsPixel == 1 ) nWidthBytes = ( bmp.bmWidth + 7 ) / 8;
	else if( bmp.bmBitsPixel == 4 ) nWidthBytes = ( bmp.bmWidth + 1 ) / 2;
	else if( bmp.bmBitsPixel == 16 ) nWidthBytes = bmp.bmWidth * 2;
	else if( bmp.bmBitsPixel == 24 ) nWidthBytes = bmp.bmWidth * 3;
	else if( bmp.bmBitsPixel == 32 ) nWidthBytes = bmp.bmWidth * 4;
	while( ( nWidthBytes & 3 ) != 0 ) nWidthBytes++;

	//do need above calculation, because;
	//ASSERT(nWidthBytes != bmp.bmWidthBytes);
	

    pBitmapInfo->bmiHeader.biSizeImage = nWidthBytes*bmp.bmHeight;
// Set biClrImportant to 0, indicating that all of the 
    // device colors are important. 
     pBitmapInfo->bmiHeader.biClrUsed = colors;
     pBitmapInfo->bmiHeader.biClrImportant = 0; 
	 pBitmapInfo->bmiHeader.biXPelsPerMeter = 0;
	 pBitmapInfo->bmiHeader.biYPelsPerMeter = 0;
	
	 //get pBitmapInfo;
	 
    ASSERT(GetDIBits((HDC)GetDC()->m_hDC, (HBITMAP)(*this->m_pCbmRect), 0, (WORD)bmp.bmHeight, NULL, pBitmapInfo, DIB_RGB_COLORS));

	//keep the pbitmapInfo;
	
	//get the image bit array data;
	LPBYTE lpBits = (LPBYTE) GlobalAlloc(GMEM_FIXED, pBitmapInfo->bmiHeader.biSizeImage);
	ASSERT(lpBits);

	HGLOBAL hBits = ::GlobalLock(lpBits);
    // Retrieve the color table (RGBQUAD array) and the bits  // (array of palette indices) from the DIB. 
    ASSERT(GetDIBits(this->GetDC()->m_hDC, (HBITMAP)(*this->m_pCbmRect), 0, (WORD)bmp.bmHeight, hBits, pBitmapInfo, DIB_RGB_COLORS));
	::GlobalUnlock(lpBits);


	//save file;
    BITMAPFILEHEADER bmFileHdr;       // bitmap file-header 

    bmFileHdr.bfType = 0x4d42;        // 0x42 = "B" 0x4d = "M" 
    // Compute the size of the entire file. 
    bmFileHdr.bfSize = (DWORD) (sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER)+ 
				pBitmapInfo->bmiHeader.biClrUsed * sizeof(RGBQUAD) + pBitmapInfo->bmiHeader.biSizeImage); 
    bmFileHdr.bfReserved1 = 0; 
    bmFileHdr.bfReserved2 = 0; 
    // Compute the offset to the array of color indices. 
    bmFileHdr.bfOffBits = (DWORD) sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER)+ pBitmapInfo->bmiHeader.biClrUsed * sizeof(RGBQUAD); 

	HGLOBAL hDib = ::GlobalAlloc(GMEM_FIXED, bmFileHdr.bfSize);
	if(hDib){
		char * lpDib = (char *)::GlobalLock((HGLOBAL)hDib);

		::memcpy(lpDib, &bmFileHdr, sizeof(BITMAPFILEHEADER));
		lpDib += sizeof(BITMAPFILEHEADER);

		::memcpy(lpDib,pBitmapInfo,sizeof(BITMAPINFOHEADER)+ pBitmapInfo->bmiHeader.biClrUsed * sizeof(RGBQUAD));
		lpDib += sizeof(BITMAPINFOHEADER)+ pBitmapInfo->bmiHeader.biClrUsed * sizeof(RGBQUAD);

		::memcpy(lpDib,lpBits,pBitmapInfo->bmiHeader.biSizeImage);
		::GlobalUnlock(hDib);
	}

	//keep all value;
	this->m_pBitmapInfo = pBitmapInfo;
	this->m_bmFileHdr = bmFileHdr;
	this->m_hDibF = hDib;

	return true;
}

int CScreenCaptureWin::saveBitmap2temp()
{
		ASSERT(this->m_hDibF);
		ASSERT(this->m_bmFileHdr.bfSize >0);

		CFile file(this->m_FilePath, CFile::modeCreate|CFile::modeWrite); 
		try{
			file.Write(this->m_hDibF,m_bmFileHdr.bfSize);
			file.Flush();
			file.Close();
		}catch(CFileException *e){
			file.Abort();
			TRACE("save file err:%d \n", ::GetLastError());
			return false;
		}

		return true;
 
}

int CScreenCaptureWin::saveBitmap2tempF(CString &filePath)
{
		ASSERT(this->m_hDibF);
		ASSERT(this->m_bmFileHdr.bfSize >0);

		CFile file(filePath, CFile::modeCreate|CFile::modeWrite); 
		try{
			file.Write(this->m_hDibF,m_bmFileHdr.bfSize);
			file.Flush();
			file.Close();
		}catch(CFileException *e){
			file.Abort();
			TRACE("save file err:%d \n", ::GetLastError());
			return false;
		}

		return true;

}

int CScreenCaptureWin::copyBitmap2Clipboard()
{
	/*
	try{
		::SetClipboardData(CF_BITMAP,(HBITMAP)(*this->m_pCbmRect));
	}catch(...){
		::AfxMessageBox("Copy capture screen image err\n");
	}
	*/
	try{
		DWORD is = this->m_bmFileHdr.bfSize - sizeof(BITMAPFILEHEADER);
		HGLOBAL hDib = ::GlobalAlloc(GHND,is);
		ASSERT(hDib);
		char *pDib = (char *)::GlobalLock(hDib);
		char *pDibf = (char *)::GlobalLock(this->m_hDibF);
		pDibf += sizeof(BITMAPFILEHEADER);
		::memcpy(pDib, pDibf, is);
		::GlobalUnlock(hDib);
		::GlobalUnlock(this->m_hDibF);
		
		if(::OpenClipboard(this->GetSafeHwnd())){
			::EmptyClipboard();
			::SetClipboardData(CF_DIB,(HANDLE)hDib);
			::CloseClipboard();
		}

	}catch(...){
		::AfxMessageBox(_T("copy capture screen err\n"));
		return false;
	}
	return true;
}

int CScreenCaptureWin::screen2Bitmap01(void)
{
	this->cleanBmp();//RESET;

	CWnd* pWnd = CWnd::GetDesktopWindow(); ASSERT(pWnd);
	CWindowDC	dc(pWnd);
	//CBitmap 	bitmap;
	CRect		rect;

	pWnd->GetWindowRect(rect);
	this->m_iScreenW = rect.Width();
	this->m_iScreenH = rect.Height();


	this->m_pCbmScreen = new CBitmap();ASSERT(this->m_pCbmScreen);
	this->m_pCbmScreen->CreateCompatibleBitmap(&dc, rect.Width(),rect.Height());
	
	CDC 		memDC;
	memDC.CreateCompatibleDC(&dc); 
	CBitmap* pOldBitmap = memDC.SelectObject(this->m_pCbmScreen);
	memDC.BitBlt(0, 0, rect.Width(),rect.Height(), &dc, 0, 0, SRCCOPY); 

	// Create logical palette if device support a palette
	CPalette pal;
	if( dc.GetDeviceCaps(RASTERCAPS) & RC_PALETTE ){
		UINT nSize = sizeof(LOGPALETTE) + (sizeof(PALETTEENTRY) * 256);
		LOGPALETTE *pLP = (LOGPALETTE *) new BYTE[nSize];
		pLP->palVersion = 0x300;

		pLP->palNumEntries = GetSystemPaletteEntries( dc, 0, 255, pLP->palPalEntry );

		// Create the palette
		pal.CreatePalette( pLP );

		delete[] pLP;
	}


	// Convert the bitmap to a DIB
	HANDLE hDIB = DDBToDIB( m_pCbmScreen, BI_RGB, &pal,dc.m_hDC);

	if( hDIB == NULL ){
		return FALSE;
	}
	memDC.SelectObject(pOldBitmap);

	// Write it to file
	//WriteDIB( szFile, hDIB );//only to bmp file;

	// Free the memory allocated by DDBToDIB for the DIB
	GlobalFree( hDIB );
	return TRUE;
}

HANDLE CScreenCaptureWin::DDBToDIB(CBitmap* pBitmap, DWORD dwCompression, CPalette* pPal, HDC hDC)
{
	ASSERT(pBitmap);
	BITMAP			bm;
	BITMAPINFOHEADER	bi;//BITMAPFILEHEADER m_bmFileHdr;
	LPBITMAPINFOHEADER 	lpbi;
	DWORD			dwLen;
	HANDLE			hDIB;
	HANDLE			handle;
//	HDC 			hDC;
	HPALETTE		hPal;


	ASSERT( pBitmap->GetSafeHandle() );

	// The function has no arg for bitfields
	if( dwCompression == BI_BITFIELDS )
		return NULL;

	// If a palette has not been supplied use defaul palette
	hPal = (HPALETTE) pPal->GetSafeHandle();
	if (hPal==NULL)
		hPal = (HPALETTE) GetStockObject(DEFAULT_PALETTE);

	// Get bitmap information
	pBitmap->GetObject(sizeof(bm),(LPSTR)&bm);

	// Initialize the bitmapinfoheader
	bi.biSize		= sizeof(BITMAPINFOHEADER);
	bi.biWidth		= bm.bmWidth;
	bi.biHeight 		= bm.bmHeight;
	bi.biPlanes 		= 1;
	bi.biBitCount		= bm.bmPlanes * bm.bmBitsPixel;			//bm.bmPlanes * bm.bmBitsPixel;
	bi.biCompression	= dwCompression;
	bi.biSizeImage		= 0;
	bi.biXPelsPerMeter	= 0;
	bi.biYPelsPerMeter	= 0;
	bi.biClrUsed		= 0;
	bi.biClrImportant	= 0;

	// Compute the size of the  infoheader and the color table
	int nColors = (1 << bi.biBitCount);
	if( nColors > 256 ) 
		nColors = 0;
	dwLen  = bi.biSize + nColors * sizeof(RGBQUAD);

	// We need a device context to get the DIB from
	//hDC = ::GetDC(NULL);
	hPal = SelectPalette(hDC,hPal,FALSE);

	// Allocate enough memory to hold bitmapinfoheader and color table
	hDIB = GlobalAlloc(GMEM_FIXED,dwLen);

	if (!hDIB){
		//SelectPalette(hDC,hPal,FALSE);
//		ReleaseDC(NULL,hDC);
		return NULL;
	}

	lpbi = (LPBITMAPINFOHEADER)hDIB;

	*lpbi = bi;

	// Call GetDIBits with a NULL lpBits param, so the device driver 
	// will calculate the biSizeImage field 
	GetDIBits(hDC, (HBITMAP)pBitmap->GetSafeHandle(), 0L, (DWORD)bi.biHeight,
			(LPBYTE)NULL, (LPBITMAPINFO)lpbi, (DWORD)DIB_RGB_COLORS);

	bi = *lpbi;

	// If the driver did not fill in the biSizeImage field, then compute it
	// Each scan line of the image is aligned on a DWORD (32bit) boundary
	if (bi.biSizeImage == 0){
		bi.biSizeImage = ((((bi.biWidth * bi.biBitCount) + 31) & ~31) / 8) 
						* bi.biHeight;

		// If a compression scheme is used the result may infact be larger
		// Increase the size to account for this.
		if (dwCompression != BI_RGB)
			bi.biSizeImage = (bi.biSizeImage * 3) / 2;
	}

	// Realloc the buffer so that it can hold all the bits
	dwLen += bi.biSizeImage;
	if (handle = GlobalReAlloc(hDIB, dwLen, GMEM_MOVEABLE))
		hDIB = handle;
	else{
		GlobalFree(hDIB);

		// Reselect the original palette
		SelectPalette(hDC,hPal,FALSE);
//		ReleaseDC(NULL,hDC);
		return NULL;
	}

	// Get the bitmap bits
	lpbi = (LPBITMAPINFOHEADER)hDIB;

	// FINALLY get the DIB
	BOOL bGotBits = GetDIBits( hDC, (HBITMAP)pBitmap->GetSafeHandle(),
				0L,				// Start scan line
				(DWORD)bi.biHeight,		// # of scan lines
				(LPBYTE)lpbi 			// address for bitmap bits
				+ (bi.biSize + nColors * sizeof(RGBQUAD)),
				(LPBITMAPINFO)lpbi,		// address of bitmapinfo
				(DWORD)DIB_RGB_COLORS);		// Use RGB for color table

	if( !bGotBits ){
		GlobalFree(hDIB);
		return NULL;
	}
	return hDIB;
}
