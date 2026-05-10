#pragma once
#include "FaceMeAcq01InitCheck.h"
class  AFX_EXT_CLASS   CFaceMeAcq02setup : public CFaceMeAcq01InitCheck {
public:
	CFaceMeAcq02setup();
	~CFaceMeAcq02setup();
public:
 	int setupChnl(CWnd* pView, CDialog* pDlgParent);

};

