#include "stdafx.h"
#include "MonitorInfo.h"

long lMonitorsX, lMonitorsY;


CMonitorInfo::CMonitorInfo(void)
{
}


CMonitorInfo::~CMonitorInfo(void)
{
}
BOOL CALLBACK MonitorEnumProc(
	HMONITOR hMonitor, // handle to display monitor
	HDC hdcMonitor, // handle to monitor DC
	LPRECT lprcMonitor, // monitor intersection rectangle
	LPARAM dwData // data
	)
{
	RECT Rect;
	MONITORINFO mi;

	mi.cbSize = sizeof( mi );
	Rect = *lprcMonitor;
	GetMonitorInfo( hMonitor, &mi );

	//chad edit - make += instead of max because we want whole multiscreen width
	lMonitorsX += mi.rcMonitor.right;
	lMonitorsX--;//0 based

	lMonitorsY = max( lMonitorsY, mi.rcMonitor.bottom );
	lMonitorsY--;//0 based

	return TRUE;
}

int CMonitorInfo::RefreshMonitorsMetrics(void)
{
	// work out how big we have to be to cover all the screens.
	lMonitorsX = 0;
	lMonitorsY = 0;
	EnumDisplayMonitors(
		NULL, // handle to display DC 
		NULL, // clipping rectangle 
		MonitorEnumProc, // callback function
		0 // data for callback function 
		);

	return true;
}


int CMonitorInfo::getTotalMonitors(void)
{
	return GetSystemMetrics(SM_CMONITORS);
}
