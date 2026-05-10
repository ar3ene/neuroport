#pragma once
#include "digittrackface9file.h"

class  AFX_EXT_CLASS CDigitTrackFacexj :
	public CDigitTrackFace9File
{
public:
	CDigitTrackFacexj(void);
	~CDigitTrackFacexj(void);
public:

	CDialog* m_pDlgDigitCoordinate;
	CDialog* m_pDlgIGTOpenFiducial;
	CDialog* m_pDlgDigitDataTransform;
	CDialog* m_pDlgDigitDisplayOption;
	CDialog* m_pDlgDigitData2DViewer;
	CDialog* m_pDlgDigitTrackManager;

public:


	CDialog* showDigitCoordinateDlg(int(* updtViewers)(bool bErase));
	CDialog* showDigitDataTransform(int(* updtViewers)(bool bErase));
	CDialog* setDisplay(int(* updtViewers)(bool bErase));
	CDialog* showDigitData2DWnd(CWnd* pView);
	CDialog* showDigitTrackManager(int (*  cbfUpdateViewers) (bool bErase));
	int showDigitInputRaw(void);
	int updateDataProcessDlg(void);

public:
	int updateDigiTrackRecordManager(void);
	int setCurntDigiTrackRecord2AllDlg(void);
	int getSnsPosition(double* pdXyzOrn6);
};
