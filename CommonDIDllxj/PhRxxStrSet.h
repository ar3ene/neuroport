#pragma once 

class   AFX_EXT_CLASS CPhRxxStrSet 
{
public:
	CPhRxxStrSet();
	virtual ~CPhRxxStrSet();

public:
	CString m_strStylus;
	CString m_strFixed;

public:
	int emptyStr();
	CPhRxxStrSet& operator =(CPhRxxStrSet &strset);

};

