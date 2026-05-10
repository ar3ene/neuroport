
#pragma once

class AFX_EXT_CLASS CSoftwareCheck  
{
public:
	CSoftwareCheck();
	virtual ~CSoftwareCheck();

public:
	int checkTrialTime(CString name, DWORD dwTrials);
	int checkDate(DWORD year, DWORD month, DWORD day);
	int saveUserID2system(DWORD userID);

private:
	DWORD m_dwTrials;
public:
	int calculateDays4Month(int nYear, int nMonth);
	int isLeapYear(int year);
};
 