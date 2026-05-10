#pragma once
#include "AcqProtocolData.h"

struct CHNL_MEG
{
	int nOpmSns;
	int nOpmRef;
	int nSquidSns;
	int nSquidRef;

	CHNL_MEG()
	{
		nOpmRef = 0;
		nOpmSns = 0;
		nSquidRef = 0;
		nSquidSns = 0;
	}

	int getOpm()
	{
		return (nOpmSns + nOpmRef);
	}
	int getSquid()
	{
		return (nSquidSns + nSquidSns);
	}
	int getAll()
	{
		return (nOpmSns + nOpmRef + nSquidSns + nSquidSns);
	}
};

struct CHNL_EEG
{
	int nEegSns;
	int nEegRef;
	int nEoG;
	int nEkg;

	CHNL_EEG()
	{
		nEegSns = 0;
		nEegRef = 0;
		nEoG = 0;
		nEkg = 0;
	}

	int getEeg()
	{
		return (nEegSns + nEegRef);
	}
	int getAll()
	{
		return (nEegSns + nEegRef + nEoG + nEkg);
	}
};

class  AFX_EXT_CLASS CChnlParam4Acq
{
public:
	CChnlParam4Acq();
	~CChnlParam4Acq();
public:
	CHNL_EEG m_Eeg;
	CHNL_MEG m_Meg;
	int		m_nTrig;

public:
	int setOpm2(int nOpmSns, int nOpmRef);
};

