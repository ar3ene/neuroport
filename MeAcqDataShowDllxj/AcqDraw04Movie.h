#pragma once
#include "AcqDraw03CulumnOptimize.h"
class AFX_EXT_CLASS CAcqDraw04Movie : public CAcqDraw03CulumnOptimize {
public:
	CAcqDraw04Movie();
	~CAcqDraw04Movie();
private:
	DWORD m_dwMoviePt;
	float *m_pfMovieBufferTemp;//[EEG_CHANS];
public:
	int initWaveFormMovie(CDC *pDC, CRect r);
	DWORD drawWaveFormMovie(CDC *pDC, CRect r);

};

