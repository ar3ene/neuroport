#pragma once 

#include "PhRxFloatSet.h"	// Added by jing

class  AFX_EXT_CLASS CPhRxxFloatSet // : public CObject 
{
public:
	CPhRxxFloatSet();
	virtual ~CPhRxxFloatSet();
public:
	CPhRxxFloatSet &operator =(CPhRxxFloatSet &ph);

public:
	CPhRxFloatSet m_Rstylus;  //support two receivers, need change to vector for multiple sensors;
	CPhRxFloatSet m_Rfixed;

	int serialize(CArchive& ar);
	int zeroPts(void);
};

