#pragma once

#include "..\CommonToolDll\NeuromoreTimerx.h"
#include "..\CommonUIDll\RichInfoxj.h"
#include "HardwareDeviceDefinexj.h"
#include "HdwrConfigxj.h"


#define DETECT_DEVICE_REPEAT 3

enum ACQ_RECORD_TYPEX {
	ACQRCDTYPE_NONE = -1,

	ACQRCDTYPE_TIME_LIMIT = 0,
	ACQRCDTYPE_TRIG_EVOKE,

	ACQRCDTYPE_TOTAL

};
//	ACQRCDTYPE_CONTINUE ,

class    AFX_EXT_CLASS  CAcqDriver {
public:
	CAcqDriver();
	~CAcqDriver();
protected:
	ACQ_DRIVER_TYP m_nDriverType;
	int m_nDriverID;
	int m_nConnect2Device;

	CHdwrConfigxj*m_aDeviceConfigDetect;
	CHdwrConfigxj*m_aDeviceConfigAct;//for setup hardware;

	CString m_sDriverName;

	BOOL m_bEnable;
	BOOL m_bSearchDevice;

	BOOL			m_bAcqDeviceData;//autodetection;
	BOOL			m_bBreak;

	CNeuromoreTimerx* m_tDetectTime;
	CNeuromoreTimerx* m_tAcqTime;
 
public:
	BOOL m_bAutoDetectDevice;
	int m_nDetectDeviceRepeat;
	CHdwrConfigxj*m_aDeviceConfigUserSet;
	CString m_sHdwrPortDevice;

public:
//	static int m_nAcqRecordType;


	static CStatic* s_pViewManager;
	static CDialog* s_pDlgManager; //each computer should just have one, so use static

	static int m_nSearchHdwrInbkgrnd;
	static CRichInfoxj m_reDrvErr;
	static CRichInfoxj m_reDrvStat;
	static CRichInfoxj m_reDrvData;

public:
	int checkInitConfig(int bUser, int bDetect, int bAct);
 	int checkInitTimer(int bDetectDevice, int bRecord);
	int cleanConfig(int bUser, int bDetect, int bAct);
 	int cleanTimer(int bDetectDevice, int bRecord);
	
	static CDialog* getDlgManager();
	static CStatic* getViewManager();
	static int amPostMessage(UINT uMessage, WPARAM wParam, LPARAM lParam);
	//static int setRecordtype(int nRecordType);
	//static int getRecordType();
};
//
//static CStatic* g_pViewManager=NULL;
//static CDialog* g_pDlgManager=NULL; //each computer should just have one, so use static
//
//
//inline int amPostMessage(UINT uMessage, WPARAM wParam, LPARAM lParam)
//{
//	if (g_pDlgManager) {
//		return g_pDlgManager->PostMessageW(uMessage, wParam, lParam);
//	}
//	return false;
//}

