
#pragma once
//#include <atlstr.h>
//#include <atlimage.h>

class CDlgScreenShotxj;
class CScreenCaptureWin;

class AFX_EXT_CLASS CScreenShotFace  
{
public:
	CScreenShotFace();
	virtual ~CScreenShotFace();

public:
	int getEnternalWndBitmap(CWnd *pWnd);

protected:
	int doCBitmap2Dib(CWnd *pWnd);
	int saveBitmap2File();
	BITMAPFILEHEADER m_bmFileHdr;
	PBITMAPINFO m_pBitmapInfo;
	CScreenCaptureWin* m_pScreenCaptureWin;

	CBitmap *m_pCbmWnd;
	CDlgScreenShotxj *m_pDlgScreenShotxj;
public:
	HGLOBAL m_hDibF; //memory device independent bitmap,including, 
					//BITMAPFILEINFO, BITMAPINFO, IMAGE BITES;
};
 