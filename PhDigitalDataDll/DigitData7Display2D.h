#pragma once

#include "DigitData4ReceiverString.h"

class AFX_EXT_CLASS CDigitData7Display2D : public CDigitData4ReceiverString  
{
public:
	CDigitData7Display2D();
	virtual ~CDigitData7Display2D();

public:
	int draw2DView(CDC *pDC, CRect Rxy, CRect Rxz, CRect Ryz);
	int updateLinkWnd();

protected:

public:
	int autoFitData4Rnd(void);
};
 