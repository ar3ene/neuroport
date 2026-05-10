#include "stdafx.h"
#include "HeadLocalization01Epoch.h"

CHeadLocalization01Epoch::CHeadLocalization01Epoch(void)
{
}

CHeadLocalization01Epoch::~CHeadLocalization01Epoch(void)
{
}

int CHeadLocalization01Epoch::setFidWorkMode(int nFidWorkMode)
{
	switch(nFidWorkMode){
		case FIDWORK_STD:
		case FIDWORK_DEWAR:
		case FIDWORK_HEAD:
			this->m_nFidWorkMode = nFidWorkMode;
			break;
		default:
			return false;
	}
	return true;
}
