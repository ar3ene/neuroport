// SPWriteDataSet.h: interface for the CSPWriteDataSet class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SPWRITEDATASET_H__13B797F2_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SPWRITEDATASET_H__13B797F2_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define  MAX_WRITEBUFF 999999

class  AFX_EXT_CLASS CSPWriteDataSet : public CObject  
{
public:
	CSPWriteDataSet();
	virtual ~CSPWriteDataSet();
public:
	char *m_pWriteBuff;
	DWORD m_dwWriteSizeMax;
	DWORD m_dwWriteSize;

};

#endif // !defined(AFX_SPWRITEDATASET_H__13B797F2_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
