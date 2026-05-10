
#pragma once
// grayscale = 0.3*r + 0.59*g + 0.11*b


class CScreenCaptureWin : public CWnd
{
// Construction
public:
	CScreenCaptureWin();
public:
	virtual ~CScreenCaptureWin();

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CString m_FilePath;
	BOOL b_save2tempFile;
	BITMAPFILEHEADER m_bmFileHdr;
	PBITMAPINFO m_pBitmapInfo;
	int m_iScreenH;
	int m_iScreenW;
	CBitmap *m_pCbmScreen;
	CBitmap *m_pCbmRect;
	BOOL b_selectRect;
	CPoint m_startPt;
	CPoint m_endPt;
	HGLOBAL m_hDibF; //memory device independent bitmap,including, 
	//BITMAPFILEINFO, BITMAPINFO, IMAGE BITES;

public:
	int copyBitmap2Clipboard();
	int saveBitmap2tempF(CString &filePath);
	int saveBitmap2temp();
	int saveBitmap2File();
	int saveBitmap2Cimage2File();
	int getSelectBitmap();
	int CBitmap2Dib();
	int cleanBmp();
	int initSCwin();
	int screen2Bitmap();
	int screen2Bitmap01(void);
	HANDLE DDBToDIB(CBitmap* pBitmap, DWORD dwCompression, CPalette* pPal, HDC hDC);

protected:
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnPaint();
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
 public:
};
