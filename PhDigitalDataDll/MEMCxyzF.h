// MEMCxyzF.h: interface for the CMEMCxyzF class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MEMCXYZF_H__7DB85C62_06C3_11D3_967A_9AD6FF2C55FD__INCLUDED_)
#define AFX_MEMCXYZF_H__7DB85C62_06C3_11D3_967A_9AD6FF2C55FD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CMEMCxyzF : public CObject  
{
public:
	CMEMCxyzF();
	virtual ~CMEMCxyzF();

public:
	float m_fLX, m_fLY, m_fLZ;
	CMEMCxyzF& operator =(CMEMCxyzF &memc);

private:

};

#endif // !defined(AFX_MEMCXYZF_H__7DB85C62_06C3_11D3_967A_9AD6FF2C55FD__INCLUDED_)
