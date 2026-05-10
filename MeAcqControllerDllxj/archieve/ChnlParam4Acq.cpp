#include "stdafx.h"
#include "ChnlParam4Acq.h"


CChnlParam4Acq::CChnlParam4Acq()
{
	m_nTrig = 0;

	setOpm2(2, 0);
}


CChnlParam4Acq::~CChnlParam4Acq()
{
}


int CChnlParam4Acq::setOpm2(int nOpmSns, int nOpmRef)
{
	m_Meg.nOpmSns = 2;
	m_Meg.nOpmRef = 0;

	m_nTrig = 1;

	return 3;
}
