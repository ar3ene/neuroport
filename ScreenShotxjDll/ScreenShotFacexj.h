 
#pragma once
#include "ScreenShotFace.h"

class AFX_EXT_CLASS CScreenShotFacexj : public CScreenShotFace  
{
public:
	CScreenShotFacexj();
	virtual ~CScreenShotFacexj();

public:
	int showScreenShotDlg(CWnd *pView);
	HGLOBAL getSelectScreenImage(bool bDef=true);
	CImage* getSelectScreen2CImage(bool bDef = true);
	CImage* getScreenShotCimag();
	int showScreenShotWin(CWnd* pView);
};
 