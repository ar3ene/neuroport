#pragma once
#include "SpinLock.h"

class  AFX_EXT_CLASS CDataBuffer
{
public:
	CDataBuffer();
	CDataBuffer(int num_samples, size_t buffer_size);
	~CDataBuffer();

public:
	CSpinLock lock;

	double *timestamps;
	double *data;

	size_t buffer_size;	 
	size_t num_samples;	 //number of channel?
	size_t first_used, first_free;
	size_t count;

public:
	size_t next(size_t index);
 	void get_chunk(size_t start, size_t size, double *tsBuf, double *data_buf);
	void add_data(double timestamp, double *value);
	size_t get_data(size_t max_count, double *ts_buf, double *data_buf);
	size_t get_current_data(size_t max_count, double *ts_buf, double *data_buf);
	size_t get_data_count();
	bool is_ready();

};

