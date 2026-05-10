#pragma once

#include "CFaceNdiPhAcq.h"

class AFX_EXT_CLASS CFaceNdiPhAcqxj : public CFaceNdiPhAcq
{
public:
	CFaceNdiPhAcqxj();
	virtual ~CFaceNdiPhAcqxj();
public:
	CDialog* m_pDlgDigitDataAcquirePolhemus;

public:
	CDialog* showDigitDataAcquireDlg(CDigitTrackFacexj* pDtf, CWnd* pView, int (*updtCbk)(float x, float y, float z));
	int get3MainDigitTraceToolbars(CWnd** ppWnd3A);
	int setCurntDigiTrackRecord2AllDlg(void);
	CDialog* getDlgDigitDataAcquirePolhemus(void);
	int getSnsPosition(double* pdXyzOrn6);


};


