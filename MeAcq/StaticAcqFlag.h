#pragma once

//
#define MEACQMANAGE_HDWR_SECTION _T("MeAcqHdwrConfigSection")

#define DLGTITLE_HARDWARE_INFO  _T("Hardware ?")

#define ME_HARDWARE_SECTION _T("MEX_HARDWARE_SECTION") 
#define ME_HARDWARE_PATH _T("MEX_HARDWARE_PATH") 

#define ACT_TIME_ACQFLAG 300
#define ACT_TIME_MONIT  110
#define ACT_TIME_RECORD 120

enum ACQ_STAGEX {

	ACT_STATE_NONE = -1,
	ACT_STATE_Ready = 0,

	ACT_STATE_FIND_HDWAR,
	ACT_STATE_FOUNDHDWAR_ER,  //
	ACT_STATE_FOUNDHDWAR_OK,

	ACT_STATE_MONIT,
	ACT_STATE_MONIT_STOP,

	ACT_STATE_RECORD,
 	ACT_STATE_RECORD_FINISH_ER,
	ACT_STATE_RECORD_FINISH_OK,
	ACT_STATE_RECORD_STOP,

	ACT_STATE_TOTAL

};



#define STAGE_COLOR_NUM 3

class CStaticAcqFlag : public CStatic
{
	DECLARE_DYNAMIC(CStaticAcqFlag)

public:
	CStaticAcqFlag();
	virtual ~CStaticAcqFlag();

protected:
	DECLARE_MESSAGE_MAP()
	
public:
	int *m_pnAcqStage;
	int m_nFlashTime;
	COLORREF m_colorNone[STAGE_COLOR_NUM];
	COLORREF m_colorReady[STAGE_COLOR_NUM];

	COLORREF m_colorFindHdwr[STAGE_COLOR_NUM];
	COLORREF m_colorFoundHdwrOk[STAGE_COLOR_NUM];
	COLORREF m_colorFoundHdwrEr[STAGE_COLOR_NUM];

	COLORREF m_colorMonit[STAGE_COLOR_NUM];
	COLORREF m_colorRecord[STAGE_COLOR_NUM];

	COLORREF m_colorFinishOk[STAGE_COLOR_NUM];
	COLORREF m_colorFinishEr[STAGE_COLOR_NUM];

	COLORREF m_colorStop[STAGE_COLOR_NUM];

	UINT_PTR m_nAcqFlagTime;
	int m_nFlushIntvl;
public:
	int set3Colors(int i, COLORREF c1, COLORREF c2, COLORREF c3);
	int drawFlagWx(CDC& dc, CRect& r, COLORREF* pCA);
	int drawFlagHy(CDC& dc, CRect& r, COLORREF* pCA);
public:
	afx_msg void OnPaint();

	afx_msg void OnTimer(UINT_PTR nIDEvent);
	int setTimer();
};


