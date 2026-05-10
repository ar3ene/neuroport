#pragma once
#include "BrainBayBase.h"
class CBrainBayBaseComCompare : public CBrainBayBase {
public:
	CBrainBayBaseComCompare();
	CBrainBayBaseComCompare(int num);
	~CBrainBayBaseComCompare();
public:
	float inputA;
	float inputB;
	int method;
	int out_invalid;
	float out_value;

public:
	void make_dialog(void);
	void load(HANDLE hFile);
	void incoming_data(int port, float value);
	void save(HANDLE hFile);
	void work(void);


};

