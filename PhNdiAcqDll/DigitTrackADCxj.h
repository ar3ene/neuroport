#pragma once
#include "digittrackadc9file.h"

class   AFX_EXT_CLASS CDigitTrackADCxj :
	public CDigitTrackADC9File
{
public:
	CDigitTrackADCxj(void);
	~CDigitTrackADCxj(void);

public:
	int setupDigitracker();
};
