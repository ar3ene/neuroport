#include "stdafx.h"
#include "AcqTimeDhms.h"


CAcqTimeDhms::CAcqTimeDhms()
{
	CTime time(CTime::GetCurrentTime());
	time.GetLocalTm(&bt);
	time.GetLocalTm(&ct);

	cStart();
	cCurrent();

}


CAcqTimeDhms::~CAcqTimeDhms()
{
}


tm CAcqTimeDhms::start()
{
	CTime time(CTime::GetCurrentTime());
 	time.GetLocalTm(&bt);

	return bt;
}
tm CAcqTimeDhms::current() 
{
	CTime time(CTime::GetCurrentTime());
 	time.GetLocalTm(&ct);
 
	return ct;
}

CString CAcqTimeDhms::monitTime()
{
	CTime time(CTime::GetCurrentTime());
 	time.GetLocalTm(&ct);

	CString ss;
	ss.Format(_T("Monit time: %d:%d:%d:%d"),
			  bt.tm_mday - ct.tm_mday, ct.tm_hour - bt.tm_hour, ct.tm_min - bt.tm_min, ct.tm_sec - bt.tm_sec);

	return ss;
}


clock_t CAcqTimeDhms::cStart()
{
	t1 = clock();

	return t1;

}


clock_t CAcqTimeDhms::cCurrent()
{
	t2 = clock();

	return t2;
}


CString CAcqTimeDhms::cMonitTime()
{
	int ddays = 0; // d prefix is just to say that this variable will be used for display
	int dhh = 0;
	int dmm = 0;
	int dss = 0;

	t2 = clock(); // we get the time now
	float difference = (((float)t2) - ((float)t1)); // gives the time elapsed since t1 in milliseconds

	// now get the time elapsed in seconds

	float seconds = difference / 1000; // float value of seconds
	if (seconds<(60 * 60 * 24)) // a day is not over
	{
		dss = fmod(seconds, 60); // the remainder is seconds to be displayed
		float minutes = seconds / 60;  // the total minutes in float
		dmm = fmod(minutes, 60);  // the remainder are minutes to be displayed
		float hours = minutes / 60; // the total hours in float
		dhh = hours;  // the hours to be displayed
		ddays = 0;
	} else // we have reached the counting of days
	{
		float days = seconds / (24 * 60 * 60);
		ddays = (int)(days);
		float minutes = seconds / 60;  // the total minutes in float
		dmm = fmod(minutes, 60);  // the rmainder are minutes to be displayed
		float hours = minutes / 60; // the total hours in float
		dhh = fmod(hours, 24);  // the hours to be displayed

	}

	CString ss;
	ss.Format(_T("Monit time: %d:%d:%d:%d"), ddays, dhh, dmm, dss);

	return ss;
	//  cout<<"Count Is : "<<count<<"Time Elapsed : "<<ddays<<" Days "<<dhh<<" hrs "<<dmm<<" mins "<<dss<<" secs";

}
