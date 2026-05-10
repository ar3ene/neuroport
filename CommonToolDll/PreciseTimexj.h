#pragma once

#define MINI_WAIT_TIME  20
#define CHECK_WAIT_TIME 10

class  AFX_EXT_CLASS CPreciseTimexj {
public:
	CPreciseTimexj();
	~CPreciseTimexj();
protected:
	LARGE_INTEGER m_frequency;
	LARGE_INTEGER m_startTime;
	LARGE_INTEGER m_stopTime;
	LARGE_INTEGER m_elapsedMicroseconds;
public:
	void StartCounter();
	double GetCounterMicroSec();
	int waitMicrosec(double dWaitTime);
	int waitMicrosecSlp(double dWaitTime) const;
};

/*

Sleep(nMillisec)


protected:
	double m_dPcFreq;
	__int64 m_nCounterStart;


	void CPreciseTimexj::StartCounter()
	{
	LARGE_INTEGER li;
	if (!QueryPerformanceFrequency(&li))
	TRACE("QueryPerformanceFrequency failed!\n");

	m_dPcFreq = double(li.QuadPart) / 1000.0;

	QueryPerformanceCounter(&li);
	m_nCounterStart = li.QuadPart;

	}


	double CPreciseTimexj::GetCounter()
	{
	LARGE_INTEGER li;
	QueryPerformanceCounter(&li);

	return double(li.QuadPart - m_nCounterStart) / m_dPcFreq;


	}


*/

