#pragma once
#include "DigitDataxj.h"


class  AFX_EXT_CLASS CDigitTrackFace
{
public:
	CDigitTrackFace(void);
	~CDigitTrackFace(void);

public:
	bool m_bGenerallShow;
	CPtrArray m_ptrADigitDataxj;
	int m_nCurntDataset;
public:
	int addNewDigitTrackRecords(void);
	int cleanAllData(void);
	CDigitDataxj* getCurrentDataset(int i, bool bEmptyInit);
	double getDigitDataMaxRange(bool bAll);
protected:
	friend class CListDigitTrackxj;
	friend class CListDigitTrack00;


public:
	int setAllDigitDataSetOffLine(void);
	int deleteDigitTrackRecords(void);
	int getTotalDigitTrackRecords(void);
};
