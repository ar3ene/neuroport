#include "stdafx.h"
#include "ScreenShotFace.h"
 

CScreenShotFace::CScreenShotFace()
: m_pScreenCaptureWin(NULL)
{
	this->m_pDlgScreenShotxj = NULL;
	this->m_pCbmWnd = NULL;
	this->m_hDibF = NULL;

}

CScreenShotFace::~CScreenShotFace()
{
	if(this->m_pDlgScreenShotxj){
		delete this->m_pDlgScreenShotxj;
		this->m_pDlgScreenShotxj = NULL;
	}
	if(this->m_pCbmWnd){
		this->m_pCbmWnd->DeleteObject();
		delete this->m_pCbmWnd;
		this->m_pCbmWnd = NULL;
	}
	if(this->m_hDibF){
		::GlobalFree(this->m_hDibF);
		this->m_hDibF = NULL;
	}

}

int CScreenShotFace::getEnternalWndBitmap(CWnd *pWnd)
{
	//
	//this->cleanBmp();//RESET;

	CRect r;
	pWnd->GetClientRect(&r);

	if(this->m_pCbmWnd){
		this->m_pCbmWnd->DeleteObject();
		delete m_pCbmWnd;
		this->m_pCbmWnd = NULL;
	}
	this->m_pCbmWnd = new CBitmap();
	
	int w = r.Width();
	int h = r.Height();
	CDC *pDC = pWnd->GetDC();
	this->m_pCbmWnd->CreateCompatibleBitmap(pDC,w,h);
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap *pOldBm = memDC.SelectObject(m_pCbmWnd);
	memDC.BitBlt(0,0,w,h,pDC,0,0,SRCCOPY);
	memDC.SelectObject(pOldBm);

	pWnd->ReleaseDC(pDC);

	this->doCBitmap2Dib(pWnd);//for test only;
	return this->saveBitmap2File();
}

int CScreenShotFace::doCBitmap2Dib(CWnd *pWnd)
{
	//get the bitmap information;

    BITMAP bmp; 
	::memset(&bmp,0,sizeof(BITMAP));

    PBITMAPINFO pBitmapInfo; 
    WORD    cClrBits; 

    // Retrieve the bitmap's color format, width, and height. 
	this->m_pCbmWnd->GetObject(sizeof(BITMAP),&bmp);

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
	 
    ASSERT(GetDIBits((HDC)pWnd->GetDC()->m_hDC, (HBITMAP)(*this->m_pCbmWnd), 0, (WORD)bmp.bmHeight, NULL, pBitmapInfo, DIB_RGB_COLORS));

	//keep the pbitmapInfo;
	
	//get the image bit array data;
	LPBYTE lpBits = (LPBYTE) GlobalAlloc(GMEM_FIXED, pBitmapInfo->bmiHeader.biSizeImage);
	ASSERT(lpBits);

	HGLOBAL hBits = ::GlobalLock(lpBits);
    // Retrieve the color table (RGBQUAD array) and the bits  // (array of palette indices) from the DIB. 
    ASSERT(GetDIBits(pWnd->GetDC()->m_hDC, (HBITMAP)(*this->m_pCbmWnd), 0, (WORD)bmp.bmHeight, hBits, pBitmapInfo, DIB_RGB_COLORS));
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

int CScreenShotFace::saveBitmap2File()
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
		}catch(CFileException *e){
			file.Abort();
			TRACE("save file err:%d \n", ::GetLastError());
			return false;
		}

	}
	return true;

}
