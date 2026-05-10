#pragma once
class CMonitorInfo
{
public:
	CMonitorInfo(void);
	~CMonitorInfo(void);
public:
	int RefreshMonitorsMetrics(void);
	int getTotalMonitors(void);
};

