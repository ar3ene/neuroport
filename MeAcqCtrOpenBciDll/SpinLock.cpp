#include "stdafx.h"
#include "SpinLock.h"

std::atomic_flag lck = ATOMIC_FLAG_INIT;

CSpinLock::CSpinLock()
{
	//lck = default;// ATOMIC_FLAG_INIT;
}


CSpinLock::~CSpinLock()
{
}
void CSpinLock::lock()
{
	while (lck.test_and_set(std::memory_order_acquire)) {
	}
}

void CSpinLock::unlock()
{
	lck.clear(std::memory_order_release);
}
