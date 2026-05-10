// SPReadDataSet.h: interface for the CSPReadDataSet class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SPREADDATASET_H__13B797EA_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_SPREADDATASET_H__13B797EA_EE80_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define MAX_READINFUFF  90000 //by jing xiang;

class  AFX_EXT_CLASS CSPReadDataSet : public CObject  
{
public:
	CSPReadDataSet();
	virtual ~CSPReadDataSet();

public:
	int bookBuff(const DWORD p_dwToRead);
	char* getDataPt();
	char *m_pDataBuff;
	DWORD      m_dwDataSizeMax;
	DWORD      m_dwDataSize;

};

#endif // !defined(AFX_SPREADDATASET_H__13B797EA_EE80_11D3_9702_C79E030D6C08__INCLUDED_)
