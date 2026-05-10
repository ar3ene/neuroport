#include "stdafx.h"
#include "PreciseTimexj.h"


CPreciseTimexj::CPreciseTimexj()
 
{
	m_frequency.QuadPart = 0;
	m_startTime.QuadPart = 0;
	m_stopTime.QuadPart = 0;
	m_elapsedMicroseconds.QuadPart = 0;
}


CPreciseTimexj::~CPreciseTimexj()
{
}


void CPreciseTimexj::StartCounter()
{
	if (!QueryPerformanceFrequency(&m_frequency)) {
		TRACE("QueryPerformanceFrequency failed!\n");
 	}

//	m_dPcFreq = double(li.QuadPart) / 1000.0;

	QueryPerformanceCounter(&m_startTime);
	//m_nCounterStart = li.QuadPart;

}


double CPreciseTimexj::GetCounterMicroSec()
{
 	QueryPerformanceCounter(&m_stopTime);

	m_elapsedMicroseconds.QuadPart = m_stopTime.QuadPart - m_startTime.QuadPart;
	if (m_frequency.QuadPart != 0) {
		return double(m_elapsedMicroseconds.QuadPart) / double(m_frequency.QuadPart);
	} else {
		return 0.0;
	}
 
 
}
 
int CPreciseTimexj::waitMicrosec(double dWaitTime)
{
	if (dWaitTime <= 0) return true;
	//sleep and then wait?


	double dTimePass = 0;
	do {
 		QueryPerformanceCounter(&m_stopTime);

		m_elapsedMicroseconds.QuadPart = m_stopTime.QuadPart - m_startTime.QuadPart;
		if (m_frequency.QuadPart != 0) {
			dTimePass = double(m_elapsedMicroseconds.QuadPart) / double(m_frequency.QuadPart);
		} else {
			return false;
		}
	} while (dTimePass < dWaitTime);

	return true;
}
 
int CPreciseTimexj::waitMicrosecSlp(double dWaitTime) const
{
	if (dWaitTime <= 0) return true;
	//sleep and then wait?
	double dWaitTimeCheck = dWaitTime;
	if (dWaitTime > MINI_WAIT_TIME) {
		DWORD sleep = dWaitTime - CHECK_WAIT_TIME;
		::Sleep(sleep);
	}

	//check and ensure the precise wait time;
	LARGE_INTEGER  frequency;
 	if (!QueryPerformanceFrequency(& frequency)) {
		TRACE("QueryPerformanceFrequency failed!\n");
	}
	LARGE_INTEGER  startTime;
 	QueryPerformanceCounter(&startTime);

	LARGE_INTEGER  stopTime;
	LARGE_INTEGER  elapsedMicroseconds;
	double dTimePass = 0;
	do {
 		QueryPerformanceCounter(&stopTime);

		elapsedMicroseconds.QuadPart = stopTime.QuadPart - startTime.QuadPart;
		if (m_frequency.QuadPart != 0) {
			dTimePass = double(elapsedMicroseconds.QuadPart) / double(frequency.QuadPart);
		} else {
			return false;
		}
	} while (dTimePass < dWaitTime);

	return true;
}
