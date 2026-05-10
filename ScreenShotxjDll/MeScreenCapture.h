#pragma once
#include <atlimage.h>

class AFX_EXT_CLASS CMeScreenCapture : public CImage
{
public:
	CMeScreenCapture();
	~CMeScreenCapture(); 
public:
	BOOL CaptureRect(const CRect& rect) throw();
	BOOL CaptureScreen() throw();
	BOOL CaptureWindow(HWND hWnd) throw();


};

