#pragma once
#include "StimTrigxj.h"

class  AFX_EXT_CLASS CStmTrgAcqAry : public CGeomxj {
public:
	CStmTrgAcqAry();
	~CStmTrgAcqAry();
public:
	CString m_sName;
	CString m_sInfo;
	int m_nStimpolarity;//add to stim geom in the future
	int m_nStimChnlType;

	int m_nCurrent;
	CPtrArray m_pAryAcqTrgMk; //ACQ_TRIG_MARK

public:
	int cleanTrigMk();
	ACQ_TRIG_MARK* getSelectStim(int nListId);
	ACQ_TRIG_MARK* getAcqStim(int nId);
	int deleteTrig(int nId);

};

