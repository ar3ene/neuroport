#pragma once
#include "StimTrig09File.h"

class AFX_EXT_CLASS CStimTrigxj : public CStimTrig09File
{
public:
	CStimTrigxj();
	~CStimTrigxj();
public:
	int setupTrig();
	CStimTrigxj& operator=(const CStimTrigxj& trig);
};

