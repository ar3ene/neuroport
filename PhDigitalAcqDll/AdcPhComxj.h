#pragma once
#include "AdcPhCom9file.h"

class   AFX_EXT_CLASS CAdcPhComxj :
	public CAdcPhCom9File
{
public:
	CAdcPhComxj(void);
	~CAdcPhComxj(void);

public:
	int setupDigitracker();
};
