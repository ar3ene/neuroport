#pragma once
#include "BrainBayBaseEeg.h"

void get_session_length(void);


class CBrainBayGlobal {
public:
	CBrainBayGlobal();
	~CBrainBayGlobal();
public:
	int killProcess(WCHAR* name);
};

