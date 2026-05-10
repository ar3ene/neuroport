#pragma once
#include <windows.h>
#include <time.h>
#include "NeuromoreTime.h"

class    AFX_EXT_CLASS CNeuromoreTimerx {
public:
	CNeuromoreTimerx();
	~CNeuromoreTimerx();
public:
	LARGE_INTEGER mTimerFreq, mStartTicks, mCurrentTicks, mLastTicks;

	//replace QTime;
	int id, inter, del;

public:
	void ToTime(CNeuromoreTime* out, LARGE_INTEGER* ticks, LARGE_INTEGER* frequency);
	CNeuromoreTime GetTime();
	CNeuromoreTime GetTimeDelta();
	void Reset();
	int start();
};

