#pragma once
#include "BrainBayBase.h"
#include "BrainBayTTy.h"

class CBrainBayBaseComWrite : public CBrainBayBase {
public:
	CBrainBayBaseComWrite();
	CBrainBayBaseComWrite(int num);
	~CBrainBayBaseComWrite();
public:
	float input, input2;
	unsigned char byte;
	unsigned char command;
	unsigned char data1, data2;
	int en_trigger, cnt;
	float trigger, trigger2;

public:
	void make_dialog(void);

	void load(HANDLE hFile);

	void save(HANDLE hFile);

	void incoming_data(int port, float value);

	void work(void);


};

