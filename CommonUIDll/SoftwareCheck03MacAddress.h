#pragma once
#include "SoftwareCheck02WinKeyCPU.h"

class AFX_EXT_CLASS  CSoftwareCheck03MacAddress : public CSoftwareCheck02WinKeyCPU
{
public:
	CSoftwareCheck03MacAddress();
	~CSoftwareCheck03MacAddress();
public:
	CString getMacAddress();
	CString getMacAddress2();


};

