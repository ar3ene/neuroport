#pragma once
#include "FaceBoardShim02FindHdwr.h"
class  AFX_EXT_CLASS CFaceBoardShim03Setup : public CFaceBoardShim02FindHdwr
{
public:
	CFaceBoardShim03Setup();
	~CFaceBoardShim03Setup();
public:
	virtual int wifiSetup(CHdwrConfigxj* pHdwrCnfg, CMeAcqDataxj* pMegData) = 0;
};

/*
we currently use the com to setup all OpenBci device and only use Wifi-shield to stream data;

*/

