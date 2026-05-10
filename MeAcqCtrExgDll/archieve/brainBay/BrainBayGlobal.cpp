#include "stdafx.h"
//#include <tchar.h>
#include <process.h>
#include <tlhelp32.h>
#include <string.h>
#include "BrainBayGlobal.h"
 

void reset_oscilloscopes(void)
{
	int t;
	for (t = 0; t<GLOBAL.objects; t++) {
		//if (objects[t]->type == OB_OSCI) {
		//	OSCIOBJ* st = (OSCIOBJ *)objects[t];
		//	st->signal_pos = 0;
		//	st->timercount = 0;
		//	st->newpixels = 0;
		//	st->laststamp = (float)TIMING.packetcounter / (float)PACKETSPERSECOND;

		//	InvalidateRect(st->displayWnd, NULL, FALSE);
		//}
		//if (objects[t]->type == OB_FFT) {
		//	FFTOBJ* st = (FFTOBJ *)objects[t];
		//	st->h_pos = 0;
		//	st->chnBufPos = 0;
		//	InvalidateRect(st->displayWnd, NULL, TRUE);
		//}
	}

}


void print_time(char * str, float f, int mode)
{
	int hour, min, sec;

	if (mode == 0) {
		if (GLOBAL.add_archivetime) f += GLOBAL.addtime;
		hour = ((int)(f / 3600)) % 24;
		min = ((int)(f / 60)) % 60;
		sec = ((int)f) % 60;
		if (hour == 0) sprintf(str, " %02d:%02d ", min, sec);
		else sprintf(str, " %02d:%02d:%02d ", hour, min, sec);
	} else {
		if (GLOBAL.add_archivetime) f += GLOBAL.addtime;
		hour = ((int)(f / 3600)) % 24;
		min = ((int)(f / 60)) % 60;
		sec = ((int)f) % 60;

		sprintf(str, " %02d:%02d:%02d.%03d ", hour, min, sec, (int)((f - (int)f) * 1000));
	}
}

float get_time(char * str)
{
	float f;
	char * pos;
	char sav[20];
	int min = 0;


	strcpy(sav, str);

	if ((pos = strstr(sav, ":"))) {
		*pos = 0;
		min = atoi(sav);
		pos++;

	} else pos = sav;

	f = (float)atof(pos) + (float)min * 60;
	return(f);

}


void get_session_length(void)
{
	int t;
	long act=0;

	GLOBAL.session_length = 0;

	for (t = 0; t<GLOBAL.objects; t++) {
		//act = objects[t]->session_length();
		if (GLOBAL.session_length<act) GLOBAL.session_length = act;
	}
	//update_status_window();
	GLOBAL.session_start = 0;
	GLOBAL.session_end = GLOBAL.session_length;
	//SendMessage(GetDlgItem(ghWndStatusbox, IDC_SESSIONPOS), TBM_SETSELSTART, TRUE, 0);
	//SendMessage(GetDlgItem(ghWndStatusbox, IDC_SESSIONPOS), TBM_SETSELEND, TRUE, get_sliderpos(GLOBAL.session_end));
	//update_statusinfo();
}


void set_session_pos(long pos)
{
	int t, barpos;
	char szdata[20];
	int runflag = 0;

	//if (GLOBAL.running) { runflag = 1; stop_timer(); }

	//TIMING.packetcounter = pos;
	//barpos = (int)((float)pos / (float)GLOBAL.session_length*1000.0f);

	//for (t = 0; t<GLOBAL.objects; t++) objects[t]->session_pos(pos);

	//print_time(szdata, (float)pos / (float)PACKETSPERSECOND, 1);

	//SetDlgItemText(ghWndStatusbox, IDC_TIME, szdata);
	//	SendMessage(GetDlgItem(ghWndStatusbox,IDC_SESSIONPOS),TBM_SETSELSTART,TRUE,barpos);
	//	SendMessage(GetDlgItem(ghWndStatusbox,IDC_SESSIONPOS),TBM_SETPOS,TRUE,barpos);
	//	SetDlgItemText(ghWndStatusbox,IDC_JUMPPOS,szdata);
	reset_oscilloscopes();
	//if (runflag) start_timer();

}


void init_devicetype(void)
{
	TTY.BAUDRATE = DEF_BAUDRATE;
	TTY.devicetype = DEV_MODEEG_P2;        // Default = Modular EEG Firmware Version P2
	TTY.amount_to_read = AMOUNT_TO_READ[TTY.devicetype];
	TTY.bytes_per_packet = BYTES_PER_PACKET[TTY.devicetype];
}

void init_path()
{
	TCHAR szPath[MAX_PATH];

	if (!GetModuleFileName(NULL, szPath, MAX_PATH)) {
		printf("Cannot install service (%d)\n", GetLastError());
		return;
	}
	//char * newpath;

	//GetModuleFileName(NULL, GLOBAL.resourcepath, sizeof(GLOBAL.resourcepath));
	//low_chars(GLOBAL.resourcepath, GLOBAL.resourcepath);
	//newpath = strstr(GLOBAL.resourcepath, "brainbay.exe");
	//if (!newpath) report_error("filename error: brainbay.exe not found");
	//else *newpath = 0;
}
void init_system_time(void)
{
	QueryPerformanceFrequency((_LARGE_INTEGER *)&(TIMING.pcfreq));

	TTY.packettime = (LONGLONG)(TIMING.pcfreq / DEF_PACKETSPERSECOND); // milliseconds for one Packet-Read

	TIMING.ppscounter = 0;
	TIMING.packetcounter = 0;
	TIMING.dialog_update = 0;
	TIMING.draw_update = 0;

}

void GlobalInitialize()
{
	InitCommonControls();

	/*	if(SDL_WasInit(SDL_INIT_AUDIO | SDL_INIT_TIMER | SDL_INIT_VIDEO) == 0)
	{
	if (SDL_InitSubSystem(SDL_INIT_AUDIO | SDL_INIT_TIMER | SDL_VIDEO) < 0)
	report_error("Couldn't init SDL");
	}
	*/

	//if (SDL_Init(SDL_INIT_EVERYTHING)<0)
	//	printf("Couldn't init SDL");

	//if (!Sound_Init()) report_error("Couldn't init SDL_Sound");


	//if (SDLNet_Init()<0)	report_error("Couldn't init SDL_Net");

	//GLOBAL.os_version = check_OS();


	TTY.ThreadExitEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if (TTY.ThreadExitEvent == NULL)
		report_error("CreateEvent (Thread exit event)");

	init_devicetype();
	TTY.COMDEV = INVALID_HANDLE_VALUE;
	TTY.CONNECTED = FALSE;
	TTY.read_pause = TRUE;
	TTY.amount_to_write = 0;
	TTY.writeMutex = CreateMutex(NULL, FALSE, NULL);

	TTY.FLOW_CONTROL = 0;

	PACKET.readstate = 0;
	PACKET.info = 0;
	PACKET.requestedinfo = 0;

	GLOBAL.objects = 0;//	actobject = NULL; actconnect = NULL;
	GLOBAL.tool_left = 400; GLOBAL.tool_top = 100;
	GLOBAL.tool_right = 800; GLOBAL.tool_bottom = 400;
	GLOBAL.anim_left = 20; GLOBAL.anim_right = 420;
	GLOBAL.anim_top = 350; GLOBAL.anim_bottom = 700;
	GLOBAL.design_left = 20; GLOBAL.design_right = 500;
	GLOBAL.design_top = 20; GLOBAL.design_bottom = 400;
	GLOBAL.startup = 0; GLOBAL.autorun = 0; GLOBAL.configfile[0] = 0;
	GLOBAL.startdesign = 0;
	GLOBAL.locksession = 0;
	GLOBAL.syncloss = 0;
	GLOBAL.dialog_interval = DIALOG_UPDATETIME;
	GLOBAL.draw_interval = DRAW_UPDATETIME;
	GLOBAL.neurobit_available = 0;
	strcpy(GLOBAL.neurobit_device, "OpenBCI Cyton");// DEFAULT_NEUROBIT_DEVICE);
	GLOBAL.emotiv_available = 0;
	GLOBAL.ganglion_available = 0;
	GLOBAL.ganglion_bledongle = 1;  // BLED112 dongle is default
	GLOBAL.use_cv_capture = 0;
	strcpy(GLOBAL.emotivpath, "C:\\Program Files (x86)\\Emotiv Development Kit_v1.0.0.3-PREMIUM");
	strcpy(GLOBAL.ganglionhubpath, "C:\\Program Files\\OpenBCI_GUI\\data\\OpenBCIHub\\OpenBCIHub.exe");
	strcpy(GLOBAL.gangliondevicename, "idle");
	strcpy(GLOBAL.startdesignpath, "");

	GLOBAL.loading = false;
	GLOBAL.read_tcp = 0;
	GLOBAL.packet_parsed = 0;
	GLOBAL.actcolumn = 0;
	GLOBAL.running = false;
	GLOBAL.showdesign = TRUE;
	GLOBAL.showtoolbox = -1;
	GLOBAL.session_length = 0;
	GLOBAL.session_start = 0;
	GLOBAL.session_end = 0;
	GLOBAL.session_loop = 0;
	GLOBAL.session_sliding = 0;

	GLOBAL.main_maximized = 0;
	GLOBAL.minimized = 0;
	GLOBAL.statusWindowHeight = 41;
	GLOBAL.statusWindowHeightWithPlayer = 76;
	GLOBAL.statusWindowMargin = 48;
	GLOBAL.statusWindowMarginWithPlayer = 83;

	GLOBAL.run_exception = 0;
	GLOBAL.fly = 0;
	GLOBAL.pressed_key = 0;

	GLOBAL.P3ALC1 = 12;
	GLOBAL.P3ALC2 = 12;

	TIMING.timerid = 0;

	CAPTFILE.filetype = FILE_INTMODE;
	CAPTFILE.filehandle = INVALID_HANDLE_VALUE;
	CAPTFILE.file_action = 0;
	CAPTFILE.do_read = 0;
	CAPTFILE.do_write = 0;
	CAPTFILE.length = 0;
	CAPTFILE.start = 0;
	strcpy(CAPTFILE.filename, "none");

	//ghWndAnimation = NULL;
	//ghWndToolbox = NULL;
	//ghWndSettings = NULL;
	//ghWndDesign = NULL;
	//copy_object = NULL;

	//init_draw();
	//init_midi();

	// load_settings();

	TIMING.timerid = 0;
	TIMING.pause_timer = 0;
	init_system_time();

	//write_logfile("application init successful.");
	return;
}



void GlobalCleanup()
{
	int t;

	//stop_timer();
	//for (t = 0; t<GLOBAL.objects; t++) objects[t]->session_stop();

	//while (GLOBAL.objects>0)   free_object(0);

	BreakDownCommPort();
	// for (t=0;t<GLOBAL.objects;t++) free_object(0);

	CloseHandle(TTY.ThreadExitEvent);
	for (t = 0; t < GLOBAL.midiports; t++)
		;//if (MIDIPORTS[t].midiout) midiOutClose(MIDIPORTS[t].midiout);

	if (CAPTFILE.filehandle != 0) CloseHandle(CAPTFILE.filehandle);

	//SDLNet_Quit();
	//SDL_Quit();

	//DeleteObject(DRAW.brush_blue);
	//DeleteObject(DRAW.pen_blue);
	//DeleteObject(DRAW.pen_white);
	//write_logfile("BrainBay normal shutdown.");

	return;
}


CBrainBayGlobal::CBrainBayGlobal()
{

}


CBrainBayGlobal::~CBrainBayGlobal()
{
}


int CBrainBayGlobal::killProcess(WCHAR* name)
{
	HANDLE hProcessSnap;
	HANDLE hProcess;
	PROCESSENTRY32 pe32;
	DWORD dwPriorityClass;

	// Take a snapshot of all processes in the system.
	hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hProcessSnap == INVALID_HANDLE_VALUE) {
		return(FALSE);
	}

	// Set the size of the structure before using it.
	pe32.dwSize = sizeof(PROCESSENTRY32);

	// Retrieve information about the first process,
	// and exit if unsuccessful
	if (!Process32First(hProcessSnap, &pe32)) {
		CloseHandle(hProcessSnap);  // clean the snapshot object
		return(FALSE);
	}

	// Now walk the snapshot of processes 
	do {
		if (!(wcscmp(pe32.szExeFile, name))) {//strcmp
			
			DWORD dwDesiredAccess = PROCESS_TERMINATE;
			BOOL  bInheritHandle = FALSE;
			HANDLE hProcess = OpenProcess(dwDesiredAccess, bInheritHandle, pe32.th32ProcessID);
			if (hProcess != NULL) {
				BOOL result = TerminateProcess(hProcess, 1);
				CloseHandle(hProcess);
			}
		}
	} while (Process32Next(hProcessSnap, &pe32));

	CloseHandle(hProcessSnap);
	return(TRUE);
}
