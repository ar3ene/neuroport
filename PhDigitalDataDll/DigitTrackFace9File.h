#pragma once
#include "digittrackface2show.h"

class  AFX_EXT_CLASS CDigitTrackFace9File :
	public CDigitTrackFace2Show
{
public:
	CDigitTrackFace9File(void);
	~CDigitTrackFace9File(void);

public:
	int importPolhemusTerminalLogFile(void);
	int saveAsDHSxj(bool bAll);
	int addDHSxj(void);
	int serializeDigitTrackFaceObsolete20050627(CArchive& ar);
	int serializeDigitTrackFace(CArchive& ar);

private:
	int serializeDigitTrackFace20050627(CArchive& ar);

public:
	int import4DMSIHeadshapeFile(CString sPath);
};
