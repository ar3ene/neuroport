#include "stdafx.h"
#include "BrainBayBase.h"


CBrainBayBase::CBrainBayBase()
{
	int i;
	width = 0; height = 0; displayWnd = NULL;
	tag[0] = 0;
	for (i = 0; i<MAX_PORTS; i++) {
		in_ports[i].in_name[0] = 0;
		strcpy(in_ports[i].in_desc, "none");
		in_ports[i].in_min = -1.0f;
		in_ports[i].in_max = 1.0f;
		strcpy(in_ports[i].in_dim, "none");
		in_ports[i].get_range = 1;
		in_ports[i].in_type = SFLOAT;

		out_ports[i].out_name[0] = 0;
		strcpy(out_ports[i].out_desc, "none");
		out_ports[i].out_min = -1.0f;
		out_ports[i].out_max = 1.0f;
		strcpy(out_ports[i].out_dim, "none");
		out_ports[i].get_range = 0;
		out_ports[i].out_type = SFLOAT;
	}

	for (i = 0; i<MAX_CONNECTS; i++) {
		out[i].min = -1.0f;
		out[i].max = 1.0f;
		strcpy(out[i].dimension, "none");
		strcpy(out[i].description, "none");
	}
}


CBrainBayBase::~CBrainBayBase()
{
}
void CBrainBayBase::pass_values(int port, float value)
{
	LINKStruct * act_link;
	for (act_link = &(out[0]); act_link->to_port != -1; act_link++)
		if (act_link->from_port == port)
			;//objects[act_link->to_object]->incoming_data(act_link->to_port, value);
}
void CBrainBayBase::pass_values(int port, float *value, int count)
{
	LINKStruct * act_link;
	for (act_link = &(out[0]); act_link->to_port != -1; act_link++)
		if (act_link->from_port == port)
			;//if (objects[act_link->to_object])
			//	objects[act_link->to_object]->incoming_data(act_link->to_port, value, count);
}