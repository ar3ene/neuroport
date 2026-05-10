#pragma once
#include "BrainBayBase.h"
#include "BrainBayDefs.h"
#include "BrainBayTTy.h"

class CBrainBayBaseEeg : public CBrainBayBase {
public:
	CBrainBayBaseEeg();
	CBrainBayBaseEeg(int num);
	~CBrainBayBaseEeg();

public:
	DWORD dwRead, dwWritten;
	int i;

	int scrolling;
	unsigned char	  readstate;
	unsigned int 	  extract_pos;
	unsigned char     number;
	unsigned char     old_number;
	unsigned char     switches;
	unsigned char     aux;
	unsigned int      buffer[MAX_EEG_CHANNELS * 2];
	unsigned int      chnmatrix;
	int				  resolution;

public:
	void make_dialog(void);
	void session_start(void);
	void session_stop(void);
	void session_reset(void);
	void session_pos(long pos);
	long session_length(void);
	void load(HANDLE hFile);
	void save(HANDLE hFile);
	void work(void);


};

