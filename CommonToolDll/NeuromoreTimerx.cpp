#include "stdafx.h"
#include "NeuromoreTimerx.h"


//CNeuromoreTimerx::CNeuromoreTimerx()
//{
//}
//
//
//CNeuromoreTimerx::~CNeuromoreTimerx()
//{
//}
CNeuromoreTimerx::CNeuromoreTimerx()
{
	QueryPerformanceFrequency(&mTimerFreq);

	// reset the timer
	Reset();
}


// destructor
CNeuromoreTimerx::~CNeuromoreTimerx()
{
}


// reset the timer
void CNeuromoreTimerx::Reset()
{
	QueryPerformanceCounter(&mStartTicks);

	mLastTicks = mStartTicks;
}



// get the current time
CNeuromoreTime CNeuromoreTimerx::GetTime()
{
	QueryPerformanceCounter(&mCurrentTicks);

	// elapsed ticks
	LARGE_INTEGER ticksSinceReset;
	ticksSinceReset.QuadPart = mCurrentTicks.QuadPart - mStartTicks.QuadPart;

	// convert ticks to time
	CNeuromoreTime currentTime;
	ToTime(&currentTime, &ticksSinceReset, &mTimerFreq);

	return currentTime;
}


// get the time since the last Reset
CNeuromoreTime CNeuromoreTimerx::GetTimeDelta()
{
	QueryPerformanceCounter(&mCurrentTicks);

	// elapsed time in ticks
	LARGE_INTEGER elapsedTicks;
	elapsedTicks.QuadPart = mCurrentTicks.QuadPart - mLastTicks.QuadPart;

	// convert to our format
	CNeuromoreTime elapsedTime;
	ToTime(&elapsedTime, &elapsedTicks, &mTimerFreq);

	// remember for next delta calc
	mLastTicks = mCurrentTicks;

	return elapsedTime;
}


// convert QPC ticks to our time format
void CNeuromoreTimerx::ToTime(CNeuromoreTime* out, LARGE_INTEGER* ticks, LARGE_INTEGER* frequency)
{
	// seconds
	out->mSeconds = ticks->QuadPart / frequency->QuadPart;

	// microseconds
	out->mNanoSeconds = (ticks->QuadPart * (LONGLONG)1000000000) / frequency->QuadPart - (LONGLONG)out->mSeconds * (LONGLONG)1000000000;
}

int CNeuromoreTimerx::start()
{
	return 0;
}
