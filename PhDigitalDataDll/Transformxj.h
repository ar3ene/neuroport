// Transformxj.h: interface for the CTransformxj class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TRANSFORMXJ_H__FD40FBA0_1665_11D5_8621_444553540001__INCLUDED_)
#define AFX_TRANSFORMXJ_H__FD40FBA0_1665_11D5_8621_444553540001__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class AFX_EXT_CLASS CTransformxj  
{
public:
	CTransformxj();
	virtual ~CTransformxj();

public:
	int reset(BOOL bSet=false);
	BOOL m_bFlipX2Y;
	BOOL m_bFlipX2Z;
	BOOL m_bFlipY2Z;
	BOOL m_bReverseX;
	BOOL m_bReverseY;
	BOOL m_bReverseZ;

};

#endif // !defined(AFX_TRANSFORMXJ_H__FD40FBA0_1665_11D5_8621_444553540001__INCLUDED_)
