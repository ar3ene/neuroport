#pragma once
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"
#include "resource.h"

class CListAcqElectrode : public CListCtrl
{
	DECLARE_DYNAMIC(CListAcqElectrode)

public:
	CListAcqElectrode();
	virtual ~CListAcqElectrode();

protected:
	DECLARE_MESSAGE_MAP()

public:
	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pMDTrial;
	CImageList* m_pImageList32;
	CImageList* m_pImageList16;

	CDialog* m_pDlgEegManager;

	int m_bVisible;
	int m_bShowEEGonly;
	int m_bEegSnsor;
	int m_bIeeg;
	int m_bSeeg;

	int m_nTotalListElectrode;
	int m_nSelectElectrodeChnlID;


public:
	int initListElectrodeIcon();
	int initListColumn();
	int insertListElectrode(CMeAcgChannelxj* pChnl, int i);
	int updateListElectrode();

};


