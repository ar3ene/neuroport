#pragma once
#define MAX_CONNECTS 50
#define MAX_PORTS 32
#define MAX_EEG_CHANNELS  32

//
//    DATA STRUCTURES
//


typedef struct GLOBALStruct {
	unsigned int	 channels;
	int  objects;
	int  objstate;
	int  actcon;
	int  drawfromobj;

	int  midiports;
	int  temp;
	int  top, left, right, bottom;
	int	 anim_top, anim_left, anim_right, anim_bottom;
	int	 tool_top, tool_left, tool_right, tool_bottom;
	int	 design_top, design_left, design_right, design_bottom;
	int  fx, tx;
	int  fy, ty;

	int loading;
	int read_tcp;
	int packet_parsed;
	int running;
	int minimized;
	int session_sliding;
	int locksession;
	int pressed_key;
	int statusWindowHeight;
	int statusWindowHeightWithPlayer;
	int statusWindowMargin;
	int statusWindowMarginWithPlayer;

	int fly;
	int run_exception;

	int showdesign;
	int showtoolbox;
	int hidestatus;
	int startup;
	int startdesign;
	int autorun;
	int use_cv_capture;
	int os_version;

	int neurobit_available;
	int emotiv_available;
	int ganglion_available;
	int ganglion_bledongle;

	int P3ALC1;
	int P3ALC2;

	int dialog_interval;
	int draw_interval;
	LPARAM main_maximized;

	WORD actcolumn;
	char configbuffer[50000];
	char nextconfigname[256];
	char resourcepath[256];
	char configfile[256];
	char emotivpath[256];
	char startdesignpath[256];
	char ganglionhubpath[256];
	char gangliondevicename[100];
	char neurobit_device[100];

	long session_length;
	long session_start;
	long session_end;
	int	 session_loop;
	int syncloss;

	int add_archivetime;
	float addtime;
} GLOBALStruct;

typedef struct PACKETStruct {
	unsigned char	  readstate;
	unsigned int 	  extract_pos;
	unsigned int 	  info;
	unsigned int 	  requestedinfo;
	unsigned int 	  chn;
	unsigned char     number;
	unsigned char     old_number;
	unsigned char     switches;
	unsigned char     aux;
	unsigned int      buffer[MAX_EEG_CHANNELS * 2];
	unsigned int      tempbuf[MAX_EEG_CHANNELS * 2];
} PACKETStruct;

typedef struct TIMINGStruct {
	UINT     timerid;
	int      dialog_update;
	int      draw_update;
	int		 pause_timer;
	long     packetcounter;
	LONGLONG pcfreq;
	LONGLONG acttime;
	LONGLONG timestamp;
	LONGLONG readtimestamp;
	LONGLONG packettime;
	unsigned int ppscounter;
	unsigned int actpps;
} TIMINGStruct;

class  AFX_EXT_CLASS CUtilityCytonxj
{
public:
	CUtilityCytonxj();
	~CUtilityCytonxj();
public:
	int interpret24bitAsInt32(byte* byteArray);
	int interpret16bitAsInt32(byte* byteArray);
	int gain2scaleVolts(int gain);
	double gain2scaleAccelerometer(int gain);
	void parse_byte_OPENBCI(unsigned char actbyte, int channelsInPacket, PACKETStruct& packet, GLOBALStruct& global);
};

