#pragma once

#include <atomic>

class  AFX_EXT_CLASS CSpinLock
{
public:
	CSpinLock();
	~CSpinLock();
public:
	//std::atomic_flag lck;// = ATOMIC_FLAG_INIT;

public:
	void lock();
 	void unlock();

};

	//void lock()
	//{
	//	while (lck.test_and_set(std::memory_order_acquire)) {
	//	}
	//}

	//void unlock()
	//{
	//	lck.clear(std::memory_order_release);
	//}