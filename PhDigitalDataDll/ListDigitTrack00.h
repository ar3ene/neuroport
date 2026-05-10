#pragma once

#include "DigitTrackFace9File.h"
#include "resourcePhDigitalDataDll.h"

#define WM_DLGACQ_SEND_ONEDATA (WM_USER + 100)

class  AFX_EXT_CLASS CListDigitTrack00 : public CListCtrl
{
	DECLARE_DYNAMIC(CListDigitTrack00)

public:
	CListDigitTrack00();
	virtual ~CListDigitTrack00();

protected:
	DECLARE_MESSAGE_MAP()

public:
	CImageList *m_pImageList32;
	CImageList *m_pImageList16;
	CPtrArray* m_pPtrArray;
	CDigitTrackFace9File* m_pDigitTrackFace9File;
	int (* m_cbfUpdateViewers)(bool bErase);

	BOOL* m_pbShowSelectRecord;
	CDialog* m_pDlgAcq;
	//friend class CDigitTrackFacexj;
public:
	int fillColumnItem(void);
	int insertListDigitTrackItem(const int i);
	int initListIcons(void);
	int updateAllDigitTracks(void);
};


