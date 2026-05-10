#pragma once
#include "HdwrConfig09File.h"
class    AFX_EXT_CLASS CHdwrConfigxj : public CHdwrConfig09File {
public:
	CHdwrConfigxj();
	~CHdwrConfigxj();
public:
	int manageInitInfo(int nSet);
	int virtualDevice();
	CHdwrConfigxj& operator=(const CHdwrConfigxj& hdwrConfig);
};

