#pragma once
#include "FaceBoardShim01Bsc.h"

class  AFX_EXT_CLASS CFaceBoardShim02FindHdwr : public CFaceBoardShim01Bsc
{
public:
	CFaceBoardShim02FindHdwr();
	~CFaceBoardShim02FindHdwr();
public:
	int detectDevices();
	int link_wifi_shield(const char *ip_addr, int nPort);

};

	//int findWifiShield();
