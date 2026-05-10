#pragma once
#include "BrainBayDefs.h"

class CBrainBayBase {
public:
	CBrainBayBase();
	~CBrainBayBase();
public://super class;
	size_t object_size;
	int inports;
	int outports;
	int xPos;
	int yPos;
	int width;
	int height;
	char tag[30];
	HWND displayWnd;

	OUTPORTStruct out_ports[MAX_PORTS];
	INPORTStruct  in_ports[MAX_PORTS];

	LINKStruct  out[MAX_CONNECTS];
	HWND hDlg;

public:
	virtual void work(void) {}
	virtual void update_inports(void) {}
	virtual void session_start(void) {}
	virtual void session_stop(void) {}
	virtual void session_end(void) {}
	virtual void session_reset(void) {}
	virtual void session_pos(long pos) {}
	virtual long session_length(void) { return 0; }
	virtual void make_dialog(void) {}
	virtual void load(HANDLE hFile) {}
	virtual void save(HANDLE hFile) {}
	virtual void incoming_data(int port, float value) {}
	virtual void incoming_data(int port, float *value, int count) {}

	void pass_values(int port, float value);
	void pass_values(int port, float *value, int count);
};

