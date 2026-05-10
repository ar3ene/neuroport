// Cube8Pt.h: interface for the CCube8Pt class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CUBE8PT_H__E861A195_189F_4275_8CC3_9C936A64F37E__INCLUDED_)
#define AFX_CUBE8PT_H__E861A195_189F_4275_8CC3_9C936A64F37E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class AFX_EXT_CLASS CCube8Pt  
{
public:
	CCube8Pt();
	virtual ~CCube8Pt();
public:
	__int64 m_x1;
	__int64 m_x2;
	__int64 m_y1;
	__int64 m_y2;
	__int64 m_z1;
	__int64 m_z2;

public:
	int reset();

};

#endif // !defined(AFX_CUBE8PT_H__E861A195_189F_4275_8CC3_9C936A64F37E__INCLUDED_)
