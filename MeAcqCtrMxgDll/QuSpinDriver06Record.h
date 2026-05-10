#pragma once
#include "QuSpinDriver03Setup.h"
class   AFX_EXT_CLASS  CQuSpinDriver06Record : public CQuSpinDriver03Setup {
public:
	CQuSpinDriver06Record();
	~CQuSpinDriver06Record();
public:
	int s0ReadQuspinV1();

public:
	int s0ReadStream();



};

