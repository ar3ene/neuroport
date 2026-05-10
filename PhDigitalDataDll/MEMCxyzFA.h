// MEMCxyzFA.h: interface for the CMEMCxyzFA class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MEMCXYZFA_H__7DB85C61_06C3_11D3_967A_9AD6FF2C55FD__INCLUDED_)
#define AFX_MEMCXYZFA_H__7DB85C61_06C3_11D3_967A_9AD6FF2C55FD__INCLUDED_

#include "MEMCxyzF.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define MAX_PTS  9000

class AFX_EXT_CLASS CMEMCxyzFA : public CObject 
{
public:
	CMEMCxyzFA();
	virtual ~CMEMCxyzFA();

public:
	CMEMCxyzFA& operator =(CMEMCxyzFA &xyzFA);

public:
	CMEMCxyzF aXyzF[MAX_PTS];
	int       nXyzF;

};

#endif // !defined(AFX_MEMCXYZFA_H__7DB85C61_06C3_11D3_967A_9AD6FF2C55FD__INCLUDED_)
