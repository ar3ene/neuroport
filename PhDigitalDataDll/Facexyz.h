// Facexyz.h: interface for the CFacexyz class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_FACEXYZ_H__48157D40_84B2_11D4_9702_00E0980A1086__INCLUDED_)
#define AFX_FACEXYZ_H__48157D40_84B2_11D4_9702_00E0980A1086__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CFacexyz  
{
public:
	CFacexyz();
	virtual ~CFacexyz();

public:
	int turnFacesOn();
	int turnFacesOff();
	int Xmin, Xmax, Ymin, Ymax, Zmin, Zmax;

};

#endif // !defined(AFX_FACEXYZ_H__48157D40_84B2_11D4_9702_00E0980A1086__INCLUDED_)
