#pragma once
#include "..\MeAcqDataDllxj\MeAcqDataxj.h"
#include "resource.h"

class CListAcqMagsensor : public CListCtrl
{
	DECLARE_DYNAMIC(CListAcqMagsensor)

public:
	CListAcqMagsensor();
	virtual ~CListAcqMagsensor();

protected:
	DECLARE_MESSAGE_MAP()
public:
	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pMDTrial;
	CImageList* m_pImageList32;
	CImageList* m_pImageList16;

	CDialog* m_pDlgMegManager;

	BOOL m_bShowMeasuredSensors;
	BOOL* m_pBShowGood;
	BOOL* m_pBShowMEGSnsr;
	BOOL* m_pBShowShowedInWaveform;
	int m_nTotalListSns;
	int m_nSelectMegSnsChnlID;

public:
	int insertListSensor(int i);
	int updateListSensor();
	int initListColumn();
	int initListSensorsIcon();
};


