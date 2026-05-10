#pragma once
#include "FaceBoardShim07Impedance.h"
class   AFX_EXT_CLASS CFaceBoardShim08Operation : public CFaceBoardShim07Impedance
{
public:
	CFaceBoardShim08Operation();
	~CFaceBoardShim08Operation();
public:
	//prepare BrainFlow's streaming session, should be called first
	int prepare_session();
	bool is_prepared();/// check if session is ready or not
	int start_stream();// int buffer_size = 450000, char *streamer_params = NULL);
	int stop_stream();/// stop streaming thread, doesnt release other resources
	int release_session();/// release streaming session

};

