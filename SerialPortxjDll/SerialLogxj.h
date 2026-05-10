
#pragma once

class AFX_EXT_CLASS CSerialLogxj : public CObject  
{
public:
	CSerialLogxj();
	virtual ~CSerialLogxj();
private:
	CString m_strLogFileName;
	CString m_strStimLog;

public:
	int stimEnd(CString info);
	int stimBegin(CString info);
	int recordStimBegin();
	int setFileName(const CString &fileName);
	int recordDate();
	int empty();
	int addTime(const DWORD time);
	int addInfo(const CString info);
	int saveLog();
	int saveAs();

};
