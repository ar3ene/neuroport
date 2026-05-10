#pragma once
#include "CUsbComPhFastRak02DataRecord.h"

class AFX_EXT_CLASS CUsbComPhFastRak06PortCtl : public CUsbComPhFastRak02DataRecord
{
public:
	CUsbComPhFastRak06PortCtl();
	virtual ~CUsbComPhFastRak06PortCtl();
public:

	int resetTracker();

	VOID	SetupDataList(VOID);
	VOID    SetupDevice(VOID);
	VOID	UpdateStationMap();
	VOID	ClearStyMode(VOID);

	VOID    Connect();
	VOID    Disconnect();


	VOID    ToggleCont(VOID);
	VOID    StartCont(VOID);
	VOID    StopCont(VOID);

	VOID    ToggleStyPno(VOID);
	VOID	StartStyPno(VOID);
	VOID	StopStyPno(VOID);

	VOID	ToggleCapture(VOID);
	VOID	StartCapture(int nDurationSec);
	VOID	StopCapture(VOID);

	VOID	StartCaptureTimer(VOID);  //called by OnDataStarted;
	VOID	StopCaptureTimer(VOID);	  //called by Timer and/or StopCapture

	void	startSockExport();
	void	stopSockExport();

 	int onRawDataReady(WPARAM wP, LPARAM lP);
	int onDataStarted(WPARAM wP, LPARAM lP);
	int onDataStopped(WPARAM wP, LPARAM lP);
	int onDataError(WPARAM wP, LPARAM lP);
	int onDataWarning(WPARAM wP, LPARAM lP);
	int readOnePnoBuf();// CLxyzRxyz& poq, CPhRxxFloatSet& rxxFloatSet, CString& sData);
	int readLastPnoBuf();// CLxyzRxyz& poq, CPhRxxFloatSet& rxxFloatSet, CString& sData);

	int stopAll();
};


