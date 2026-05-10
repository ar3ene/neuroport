#pragma once


#define MAX_COMPORT				150
#define DEFAULT_PORT            0
#define DEF_BAUDRATE            CBR_57600
#define MAX_WRITE_BUFFER        1024
#define MAX_READ_BUFFER         8192
#define READ_TIMEOUT            1000
#define PURGE_FLAGS             PURGE_TXABORT | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_RXCLEAR 


#define FILE_WRITING 1
#define FILE_READING 2

#define OPEN_SAVE 1
#define OPEN_LOAD 2

#define FILE_TEXTMODE  0
#define FILE_INTMODE   1

#define P_INT     1
#define P_FLOAT   2
#define P_CString  3
#define P_END    99


#define DEV_MODEEG_P2 0
#define DEV_MODEEG_P3 1
#define DEV_RAW 2
#define DEV_MONOLITHEEG_P21 3
#define DEV_SBT4 4
#define DEV_RAW8BIT 5
#define DEV_PENDANT3 6
#define DEV_QDS 7
#define DEV_NIA 8
#define DEV_IBVA 9
#define DEV_SBT2 10
#define DEV_OPENBCI8 11
#define DEV_OPI_EXPLORATION 12
#define DEV_OPENBCI16 13
#define DEV_NEUROSKY 14

//  Available Objects, add new Objects here :
//
#define OB_EEG           0
#define OB_MIDI          1
#define OB_FFT           2
#define OB_THRESHOLD     3
#define OB_FILTER        4
#define OB_GANGLION     60

// array bounds for objects and connections
#define MAX_CONNECTS 50
#define MAX_PORTS 32
#define MAX_EEG_CHANNELS  3200 //origin = 32
#define MAX_OBJECTS 150
#define MAX_VECTOR_SIZE 2000

// Signal value definitions
#define TRUE_VALUE         512 
#define INVALID_VALUE      -32767

//  default sampling rate
#define DEF_PACKETSPERSECOND  256

#define CON_HEIGHT   15
#define CON_START    25
#define CON_MAGNETIC 10

//  default refresh rates
#define DIALOG_UPDATETIME  50
#define DRAW_UPDATETIME    20

#define DEF_PACKETSPERSECOND  256

#define SFLOAT  0
#define MFLOAT 1
// enum  { //typedef PORTTYPE
//	SFLOAT = 0, MFLOAT = 1
//} PORTTYPE;

typedef struct OUTPORTStruct {
	char   out_name[20];
	char   out_desc[50];
	float  out_min;
	float  out_max;
	char   out_dim[10];
	int    get_range;
	// get_range values can be:
	//  (-1) = output port is defining it's own range as out_min and out_max
	//  (0 - N) = get the output range from origin of our input port# (0 = 1st port)
	int out_type;// PORTTYPE out_type;
} OUTPORTStruct;

typedef struct INPORTStruct {
	char  in_name[20];
	char  in_desc[50];
	float in_min;
	float in_max;
	char  in_dim[10];
	int   get_range;
	// get_range values can be:
	//  (TRUE, nonzero) = get the output range from source of this input port
	//  (FALSE, 0) = port is defining it's own range as in_min and in_max
	float value;
	int in_type;//PORTTYPE
} INPORTStruct;

typedef struct LINKStruct {
	int from_object;
	int from_port;
	int to_object;
	int to_port;
	float  min;
	float  max;
	char   dimension[10];
	char   description[50];
	int visited;

} LINKStruct;


typedef struct TTYStruct {
	HANDLE		 COMDEV;
	int 		 PORT;
	DWORD		 BAUDRATE;
	COMMTIMEOUTS TIMEOUTSORIG;
	COMMTIMEOUTS TIMEOUTSNEW;
	HANDLE		 READERTHREAD;
	HANDLE		 WRITERTHREAD;
	HANDLE		 OPITHREAD;
	HANDLE		 ThreadExitEvent;
	HANDLE		 writeMutex;
	BOOL		 CONNECTED;
	BOOL		 BIDIRECT;
	int          FLOW_CONTROL;
	int           devicetype;
	int			 samplingrate;
	WORD		 read_pause;
	int          amount_to_read;
	int          bytes_per_packet;
	int			 amount_to_write;
	unsigned char readBuf[4096];
	unsigned char writeBuf[4096];
	LONGLONG packettime;
} TTYStruct;

typedef struct CAPTFILEStruct {
	char    filename[MAX_PATH];
	char    devicetype[100];
	HANDLE  filehandle;
	int     filetype;
	int	    file_action;
	int     do_read;
	int     do_write;
	int		data_begin;
	long    start;
	long	length;
	long    offset;
} CAPTFILEStruct;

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
	int				  nSyncLoss; //by jing
	int				  nParsedChnl; //by jing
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

extern int    BYTES_PER_PACKET[20];
extern int    AMOUNT_TO_READ[20];
 
static TTYStruct			   TTY;
static CAPTFILEStruct	    CAPTFILE;
static GLOBALStruct         GLOBAL;
static PACKETStruct		   PACKET;
static TIMINGStruct         TIMING;
static int PACKETSPERSECOND = DEF_PACKETSPERSECOND;

inline void report_error(char* error)
{
	TRACE("%s \n", error);
}
//  Com-Port functions

void   ParseLocalInput(int);
void   process_packets(void);
void   init_comsettingsDlg(HWND hDlg);
//BOOL   SetupCommPort(int);
//BOOL   BreakDownCommPort(void);
//DWORD  WINAPI ReaderProc(LPVOID);
//DWORD  WINAPI WriterProc(LPVOID);


class CBrainBayDefs {
public:
	CBrainBayDefs();
	~CBrainBayDefs();
};

//#ifndef TTY
//#define TTYStruct			   TTY;
//#define CAPTFILEStruct	    CAPTFILE;
//
//#define GLOBALStruct         GLOBAL;
//#define PACKETStruct		   PACKET;
//#define TIMINGStruct         TIMING;
//#endif