#pragma once
#include "MarkerDataxj.h"

class  AFX_EXT_CLASS CMarkerManager
{
public:
	CMarkerManager(void);
	~CMarkerManager(void);

public:
	CString m_sName;
	TrigScanParam m_trgScnParam;  //should be 1.0

	int m_nCurntMarkxj;
	CPtrArray m_paTrigMarkxj;

	double m_dAiPmThreshold;
	int m_nAiPmType;

public:


public:
	int cleanMarks(void);
	int deleteMegMarkerxj(int nIndex);
	CMarkerDataxj* getMarkerRoundIndx(int nID, bool bSetCrntID);
	CMarkerDataxj* getMarker(int nID, bool bSetCrntID);
	int getTotalMarkxj();
 	int getCurrentMark(void);
	int setCurrentMark(int nID);
	int newMegMarkerxj(CString sName, COLORREF color,CMarkerDataxj *pMegMarkerxj=NULL);
	int copyNewTrigType(CMarkerDataxj* newMegMarkerxj, bool bCheckAddNew);
	int addTrigger(int nValue, int nValueDiffRng, unsigned int uPt2TrlBgn,unsigned int uTotalSample);
	int addTrigger2(int nID, int nVlume, CString sName, bool bRaw);
	int addMarker(CMarkerDataxj* pMarkerDataxj);
	int addFindMatchMarker(CMarkerDataxj* pMarkerDataxj);
	int getTrialTrigID(const int nTrial);
	CString getTrialTriggerName(const int nTrial);
	CString getTrialAllTrigInfoPro(const int nTrial, __int64& nTotalTrig);
	CString getTrialAllTrigInfoStd(const int nTrial, __int64& nTotalTrig);
	CMarkerDataxj* findMatchMarkerData(CMarkerDataxj* pNewMark);
	CMarkerDataxj* findMatchMarkerDataV(__int64 nValue);
	CMarkerDataxj* findMatchMarkerVlmNam(__int64 nValue, CString sName, BOOL bMakeNew, BOOL bBoth);
	int reloadAllBackup(void);
	int setAllBackup(void);
};
	//friend class CCTF2006MEGRead4Triggers;
	//friend class CDlgTrigManager;
	//friend class CMEGData6Classify;
	//friend class CDlgMEGDataImporter;
	//friend class CMEGData2Process;