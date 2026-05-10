#include "stdafx.h"
#include "BrainBayBaseEeg.h"

#define MAXLEN_TEMPSTR  20

// Definitions for the bidirectional Protocol P21 developed by Jarek and MooseC
// command ids (set in 7 lower bits of the command byte)
#define CMD_PORT_SET 1+128
#define CMD_PORTD_BIT_SET 2+128
#define CMD_PORTD_BIT_BRIGHT_ONTIME 3+128
#define CMD_PORTD_BIT_BRIGHT_PERIOD 4+128
#define CMD_CHANNEL_SET 5+128
#define CMD_GET_VINFO 6+128
#define CMD_SET_VINFO 7+128

// values that can be requested or set with RECV_GET_VINFO and RECV_SET_VINFO
#define VINFO_PROTOCOL_NUMBER 1		// Protocol: P2 or P21
#define VINFO_CHANNELS_MATRIX 2		// active channels (only for P21)
#define VINFO_BAUD_RATE 3           // set baud rate (set only)
#define VINFO_PORTD 4				// value of Port D
#define VINFO_PORTB 5				// value of Port B
#define VINFO_SAMPLE_RATE 6     	// sample rate
#define VINFO_RUNEEG 7          	// start/stop EEG function                  0:stop, 1:run
#define VINFO_DEVICE 8          	// what kind of EEG is online (read only)   answer 0:modEEG, 1:MonolithEEG
#define VINFO_PROTOCOL_SUBNUMBER 9 	// view sub version of protocoll 21 (read only)


char devicetypes[][40] = 
{ "ModularEEG P2", "ModularEEG P3", "1 Channel Raw Data", "MonolithEEG P21",
"SmartBrainGames 4Chn", "1Chn of 8bit values", "Pendant EEG v3", "QDS NFB 256",
"NIA USB HDI Ver 1.4", "IBVA 4-chn", "SBT 2 Channel BT", "OpenBCI 8 Channels",
"OPI TrueSense Exploration Kit", "OpenBCI 16 Channels", "Neurosky MindWave", "\0" };
int  AMOUNT_TO_READ[] = 
{ 68, 66, 8, 21,
25, 4, 25, 40,
6, 16, 24, 66, //OpenBCi 8 channels = 66?
152, 114, 48 }; //OpenBci 16 channel = 114?
int  BYTES_PER_PACKET[] = 
{ 17, 11, 2, 7, 
5, 1, 5, 20, 
6, 16, 6, 33, //OpenBCi 8 channels = 33 bytes?
1, 57, 8 };   //OpenBci 16 channel = 57 byte?



char captfiletypes[][40] = { "Text (Debug Mode)", "Integer Values", "\0" };

char * szBaud[] = { "9600", "19200", "38400", "57600", "115200", "230400", "460800", "921600", "\0" };  // Combobox - Items for Baudrate
DWORD   BaudTable[] = { 9600, 19200, 38400, 57600, 115200, 230400, 460800, 921600, 0 };  // Constants for Baudrate Setting

#define NIASAMPLINGRATE 1000			// NIA Sampling Rate = 1000/sec.

int cc = 0;
int once = 0;

void check_sync(unsigned int num)
{
	//if ((TTY.devicetype = DEV_MODEEG_P3) && (PACKET.old_number == 63))
	//	PACKET.old_number = 0;
	//else PACKET.old_number++;

	//if (PACKET.old_number != num) GLOBAL.syncloss++;
	//PACKET.old_number = num;
}




int count_objects(int type)
{
	int t, f = 0;
	//for (t = 0; t<GLOBAL.objects; t++) if (objects[t]->type == type) f++;
	return(f);
}

void create_object(int type)
{
	int i;

	//for (i = 0; singletonObjects[i] != -1; i++) {
	//	if (type == singletonObjects[i]) {
	//		for (int t = 0; t<GLOBAL.objects; t++)
	//			if (objects[t]->type == type) return;
	//	}
	//}
	//close_toolbox();
	//write_logfile("creating object: %s", objnames[type]);


	//switch (type) {
	//	case OB_EEG:		 actobject = new EEGOBJ(GLOBAL.objects);
	//		deviceobject = actobject;
	//		actobject->object_size = sizeof(EEGOBJ); break;
	//	default:
	//		;
	//}

}


void process_packets(void)
{
	static double calc;
	int t;

	TIMING.ppscounter++;
	TIMING.packetcounter++;


	if (TIMING.dialog_update++ >= GLOBAL.dialog_interval) TIMING.dialog_update = 0;
	if (TIMING.draw_update++ >= GLOBAL.draw_interval) TIMING.draw_update = 0;


	if (GLOBAL.session_length && (TIMING.packetcounter >= GLOBAL.session_end)) {
		int sav_fly = GLOBAL.fly;
		//SendMessage(ghWndStatusbox, WM_COMMAND, IDC_STOPSESSION, 0);

		TIMING.packetcounter = GLOBAL.session_start;
		//for (t = 0; t<GLOBAL.objects; t++) objects[t]->session_pos(TIMING.packetcounter);
		//int pos = get_sliderpos(TIMING.packetcounter);
		//SendMessage(GetDlgItem(ghWndStatusbox, IDC_SESSIONPOS), TBM_SETSELSTART, TRUE, pos);

		if ((!sav_fly) && (GLOBAL.session_loop)) {
			//reset_oscilloscopes();
			//SendMessage(ghWndStatusbox, WM_COMMAND, IDC_RUNSESSION, 0);
		}

	} else {

		for (t = 0; t < GLOBAL.objects; t++)
			;//if (objects[t]) objects[t]->work();

	}
	//if (!TIMING.dialog_update) update_statusinfo();

}


/********************************************************************

Packet Parser for OpenBCI:

https://github.com/OpenBCI/OpenBCI/wiki/Data-Format-for-OpenBCI-V3

3-byte signed integers are stored in 'big endian' format, MSB first.
The 3-byte values are converted to 4-byte signed longs during the unpacking.

Accelerometer data are 2-byte signed ints.  Also converted to signed longs.

Start Indicator: 0xA0
Frame number   : 1 byte  (advances on each packet)
Channel N data : 3 bytes per channel (repeats for ch 1-8, or ch 1-16)
...
A_channel X    : 2 bytes (note these may also be instead, optional user data,
A_channel Y    : 2 bytes  replacing accelerometer values.)
A_channel Z    : 2 bytes
End Indcator:    0xC0
**********************************************************************/

void parse_byte_OPENBCI(unsigned char actbyte, int channelsInPacket)
{
	static int bytecounter = 0;
	static int channelcounter = 0;
	static int tempval = 0;
	static unsigned char framenumber = 0;

	switch (PACKET.readstate) {

		// To better sync up when lost, look for two byte sequence.  It has happened
		// previously, that when data contains lots of A0's, sync could not reestablish.
		//
		case 0: if (actbyte == 0xC0)			// look for end indicator
			PACKET.readstate++;
			break;

		case 1:	if (actbyte == 0xA0)		    // look for start indicator next
			PACKET.readstate++;
				else
					PACKET.readstate = 0;
			break;

		case 2:	if (actbyte != framenumber) {
			GLOBAL.syncloss++;
			// but go ahead and parse it anyway, 
		}
				framenumber = actbyte + 1;		// next expected frame number
				bytecounter = 0;
				channelcounter = 0;
				tempval = 0;
				PACKET.readstate++;
				break;

		case 3: // get channel values 
			tempval |= (((unsigned int)actbyte) << (16 - (bytecounter * 8)));		// big endian
			//				tempval |= (((unsigned int)actbyte) << (bytecounter*8));	// little endian
			bytecounter++;
			if (bytecounter == 3) {
				if ((tempval & 0x00800000) > 0) {
					tempval |= 0xFF000000;
				} else {
					tempval &= 0x00FFFFFF;
				}
				PACKET.buffer[channelcounter] = tempval;
				channelcounter++;
				if (channelcounter == channelsInPacket) {  // all channels arrived !
					PACKET.readstate++;
					bytecounter = 0;
					tempval = 0;
				} else { bytecounter = 0; tempval = 0; }
			}
			break;

		case 4: // get accelerometer XYZ
			tempval |= (((unsigned int)actbyte) << (8 - (bytecounter * 8)));		// big endian
			//				tempval |= (((unsigned int)actbyte) << (bytecounter*8));	// little endian
			bytecounter++;
			if (bytecounter == 2) {
				if ((tempval & 0x00008000) > 0) {
					tempval |= 0xFFFF0000;
				} else {
					tempval &= 0x0000FFFF;
				}
				PACKET.buffer[channelcounter] = tempval;
				channelcounter++;
				if (channelcounter == (channelsInPacket + 3)) {  // all channels arrived !
					PACKET.readstate++;
					bytecounter = 0;
					channelcounter = 0;
					tempval = 0;
				} else { bytecounter = 0; tempval = 0; }
			}
			break;

		case 5: if (actbyte == 0xC0)     // if correct end delimiter found:
		{
			process_packets();   // call message pump
			PACKET.readstate = 1;
		} else {
			GLOBAL.syncloss++;
			PACKET.readstate = 0;	// resync
		}
				break;

		default: PACKET.readstate = 0;  // resync
	}
}

void setEEGDeviceDefaults(CBrainBayBaseEeg * st)
{
	int i, numChannels = 0;

	TTY.BIDIRECT = false;
	for (i = 0; i<32; i++) {
		//sprintf(st->out_ports[i].out_name, "Chn%d", i + 1);
		//sprintf(st->out_ports[i].out_desc, "EEG Channel%d", i + 1);
		//strcpy(st->out_ports[i].out_dim, "uV");
		st->out_ports[i].get_range = -1;
		st->out_ports[i].out_min = -500.0f;
		st->out_ports[i].out_max = 500.0f;
	}

	switch (TTY.devicetype) {
		case DEV_OPENBCI8:
			numChannels = 8;
			TTY.BAUDRATE = 115200;
			goto openbci;

		case DEV_OPENBCI16:
			numChannels = 16;
			TTY.BAUDRATE = 230400;  // Check with Joel


		openbci:	// common section for OpenBCI devices

			// OpenBCI ADS1299 samples are 24 bits, so +- (2^23 - 1)  max signed integers
			//
			// From TI data sheet: (Volts/count) = 4.5 Volts / gain / (2^23 - 1);
			//  default gain for the board is 24x,
			//  that gives 4.5 / 24 / (2^23 - 1) = .0223 uV per count
			//
			// So full scale +- range of microvolts in 24 bits is 2^23 * .02235 = +-187485.388 uV.

#define OBCI_GAIN ((float)24)

			{
				float fullscale = (4.5e6 / OBCI_GAIN);

				for (i = 0; i < numChannels; i++) {
					st->out_ports[i].out_min = -(fullscale);
					st->out_ports[i].out_max = (fullscale);
				}

				st->resolution = 24;
				//update_samplingrate(250);

				i = numChannels;
				numChannels += 3;
				sprintf(st->out_ports[i].out_name, "AccX");
				sprintf(st->out_ports[i].out_desc, "Acceleration X");
				strcpy(st->out_ports[i].out_dim, "g");
				st->out_ports[i].out_min = -2.0f;
				st->out_ports[i].out_max = 2.0f;

				i++;
				sprintf(st->out_ports[i].out_name, "AccY");
				sprintf(st->out_ports[i].out_desc, "Acceleration Y");
				strcpy(st->out_ports[i].out_dim, "g");
				st->out_ports[i].out_min = -2.0f;
				st->out_ports[i].out_max = 2.0f;

				i++;
				sprintf(st->out_ports[i].out_name, "AccZ");
				sprintf(st->out_ports[i].out_desc, "Acceleration Z");
				strcpy(st->out_ports[i].out_dim, "g");
				st->out_ports[i].out_min = -2.0f;
				st->out_ports[i].out_max = 2.0f;
			}

			break;
	}

	st->outports = numChannels;
	st->height = CON_START + st->outports*CON_HEIGHT + 5;
}

void update_devicetype(void)
{
	//switch (TTY.devicetype) {
	//	case DEV_MODEEG_P2:
	//	case DEV_MODEEG_P3:
	//	case DEV_MONOLITHEEG_P21:
	//	case DEV_SBT4:
	//		if (CAPTFILE.filehandle != INVALID_HANDLE_VALUE)
	//			CAPTFILE.length = (SetFilePointer(CAPTFILE.filehandle, 0, NULL, FILE_END) - sizeof(CAPTFILEHEADERStruct)) / BYTES_PER_PACKET[TTY.devicetype];
	//		else CAPTFILE.length = 0;
	//		CAPTFILE.data_begin = sizeof(CAPTFILEHEADERStruct);
	//		break;
	//	case DEV_NIA:
	//		if (CAPTFILE.filehandle != INVALID_HANDLE_VALUE)
	//			CAPTFILE.length = SetFilePointer(CAPTFILE.filehandle, 0, NULL, FILE_END) / BYTES_PER_PACKET[TTY.devicetype] / 2;
	//		//NIA 2 Channels: 2*24Bit-Sample/packet!!
	//		else CAPTFILE.length = 0;
	//		CAPTFILE.data_begin = 3;
	//		break;
	//	case DEV_OPI_EXPLORATION:
	//		if (CAPTFILE.filehandle != INVALID_HANDLE_VALUE)
	//			CAPTFILE.length = SetFilePointer(CAPTFILE.filehandle, 0, NULL, FILE_END) / BYTES_PER_PACKET[TTY.devicetype];
	//		else CAPTFILE.length = 0;
	//		CAPTFILE.data_begin = 0;

	//	default:
	//		if (CAPTFILE.filehandle != INVALID_HANDLE_VALUE)
	//			CAPTFILE.length = SetFilePointer(CAPTFILE.filehandle, 0, NULL, FILE_END) / BYTES_PER_PACKET[TTY.devicetype];
	//		else CAPTFILE.length = 0;
	//		CAPTFILE.data_begin = 0;
	//		break;
	//}
	TTY.bytes_per_packet = BYTES_PER_PACKET[TTY.devicetype];
	TTY.amount_to_read = AMOUNT_TO_READ[TTY.devicetype];
	//if (CAPTFILE.filehandle != INVALID_HANDLE_VALUE)
	//	SetFilePointer(CAPTFILE.filehandle, CAPTFILE.data_begin, NULL, FILE_BEGIN);
	PACKET.readstate = 0;
	//get_session_length();
}

void ParseLocalInput(int BufLen)
{
	unsigned char actbyte;
	unsigned int pbufcnt;

	for (pbufcnt = 0; pbufcnt<(unsigned int)BufLen; pbufcnt++) {
		actbyte = TTY.readBuf[pbufcnt];
		//if (CAPTFILE.do_write) write_captfile(actbyte);
		switch (TTY.devicetype) {
			//case DEV_MODEEG_P2:	parse_byte_P2(actbyte); break;
			//case DEV_MODEEG_P3:	parse_byte_P3(actbyte); break;
			//case DEV_RAW:       parse_byte_raw(actbyte); break;
			//case DEV_MONOLITHEEG_P21: parse_byte_P21(actbyte); break;
			//case DEV_SBT2:      parse_byte_SBT2(actbyte); break;
			//case DEV_SBT4:      parse_byte_SBT4(actbyte); break;
			//case DEV_RAW8BIT:   parse_byte_raw_8bit(actbyte); break;
			//case DEV_PENDANT3:  parse_byte_PendantV3(actbyte); break;
			//case DEV_QDS:       parse_byte_QDS(actbyte); break;
			//case DEV_NIA:		parse_byte_NIA(actbyte); break;
			//case DEV_IBVA:		parse_byte_IBVA(actbyte); break;
			case DEV_OPENBCI8:	parse_byte_OPENBCI(actbyte, 8); break;
			case DEV_OPENBCI16:	parse_byte_OPENBCI(actbyte, 16); break;
				//case DEV_OPI_EXPLORATION: parse_byte_OPI(actbyte); break;
				//case DEV_NEUROSKY:  parse_byte_Neurosky(actbyte); break;
		}
	}
	return;
}


CBrainBayBaseEeg::CBrainBayBaseEeg()
{
}


CBrainBayBaseEeg::~CBrainBayBaseEeg()
{
	inports = 0;
	outports = 7;
	scrolling = 0;
	width = 60;
	update_devicetype();
	setEEGDeviceDefaults(this);
}

void CBrainBayBaseEeg::session_start(void)
{
	TTY.read_pause = 1;
	if ((CAPTFILE.filehandle != INVALID_HANDLE_VALUE) && (CAPTFILE.file_action == FILE_READING)) {
		QueryPerformanceCounter((_LARGE_INTEGER *)&TIMING.readtimestamp);
		CAPTFILE.do_read = 1;

	} else if (TTY.CONNECTED) {
		if ((CAPTFILE.filehandle == INVALID_HANDLE_VALUE) || (CAPTFILE.file_action == FILE_WRITING))
			TTY.read_pause = 0;
		//if (TTY.devicetype == DEV_MONOLITHEEG_P21) sendP21Command(CMD_SET_VINFO, VINFO_RUNEEG, 1);
		if (TTY.devicetype == DEV_SBT2) { write_to_comport(0x20); write_to_comport(0x00); }
		if (TTY.devicetype == DEV_OPENBCI8 || TTY.devicetype == DEV_OPENBCI16) {
			write_to_comport('b');
		}
		//if (TTY.devicetype == DEV_OPI_EXPLORATION) { start_opi_pollthread(); }
	}
	//	if (ghWndToolbox == hDlg)  update_captfile_guibuttons(hDlg);


}
void CBrainBayBaseEeg::session_stop(void)
{
	//if (TTY.devicetype == DEV_MONOLITHEEG_P21) sendP21Command(CMD_SET_VINFO, VINFO_RUNEEG, 0);
	if (TTY.devicetype == DEV_SBT2) { write_to_comport(0x40); write_to_comport(0x00); }
	if (TTY.devicetype == DEV_OPENBCI8
		|| TTY.devicetype == DEV_OPENBCI16) {
		write_to_comport('s');
	}
	//if (TTY.devicetype == DEV_OPI_EXPLORATION) { stop_opi_pollthread(); }

	CAPTFILE.do_read = 0; TTY.read_pause = 1; //CAPTFILE.do_write=0;
	//if (hDlg == ghWndToolbox) update_captfile_guibuttons(hDlg);
}
void CBrainBayBaseEeg::session_reset(void)
{
	//if (TTY.devicetype == DEV_MONOLITHEEG_P21) sendP21Command(CMD_SET_VINFO, VINFO_RUNEEG, 0);
	CAPTFILE.do_read = 0; CAPTFILE.do_write = 0; TTY.read_pause = 1;
	//if (hDlg == ghWndToolbox) update_captfile_guibuttons(hDlg);
	//if (CAPTFILE.filehandle != INVALID_HANDLE_VALUE) SetFilePointer(CAPTFILE.filehandle, CAPTFILE.data_begin, NULL, FILE_BEGIN);

}
void CBrainBayBaseEeg::session_pos(long pos)
{
	if (CAPTFILE.filehandle == INVALID_HANDLE_VALUE) return;
	pos -= CAPTFILE.offset;
	if (pos<0) pos = 0;
	if (pos>CAPTFILE.length) pos = CAPTFILE.length;
	SetFilePointer(CAPTFILE.filehandle, CAPTFILE.data_begin + pos*TTY.bytes_per_packet, NULL, FILE_BEGIN);
}

long CBrainBayBaseEeg::session_length(void)
{
	if ((CAPTFILE.filehandle != INVALID_HANDLE_VALUE) && (CAPTFILE.file_action == FILE_READING))
		return(CAPTFILE.offset + CAPTFILE.length); else return(0);
}

void CBrainBayBaseEeg::make_dialog(void)
{
	//switch (TTY.devicetype) {
	//	case DEV_IBVA:
	//		display_toolbox(hDlg = CreateDialog(hInst, (LPCTSTR)IDD_EEGBOX_IBVA, ghWndStatusbox, (DLGPROC)EEGDlgHandler));
	//		break;
	//	case DEV_NIA:
	//		display_toolbox(hDlg = CreateDialog(hInst, (LPCTSTR)IDD_EEGBOX_NIA, ghWndStatusbox, (DLGPROC)EEGDlgHandler));
	//		break;
	//	case DEV_SBT2:
	//		display_toolbox(hDlg = CreateDialog(hInst, (LPCTSTR)IDD_EEGBOX_SBT2, ghWndStatusbox, (DLGPROC)EEGDlgHandler));
	//		break;
	//	default:
	//		display_toolbox(hDlg = CreateDialog(hInst, (LPCTSTR)IDD_EEGBOX_GENERIC, ghWndStatusbox, (DLGPROC)EEGDlgHandler));
	//}
}

void CBrainBayBaseEeg::load(HANDLE hFile)
{
	float dummy = 10;   // compatibility to older configurations
	resolution = 0;
	//load_object_basics(this);
	//load_property("resolution", P_FLOAT, &dummy);
	while (dummy>1) { resolution++; dummy /= 2; }
	if (resolution<8) resolution = 10;
	//write_logfile("EEG LOAD: TTY.devicetype = %d, outports=%d", TTY.devicetype, outports);

	int desired_outports = 7;

	switch (TTY.devicetype) {
		//case DEV_RAW:
		//case DEV_RAW8BIT:
		//	// Was set to '4' by mistake?  Creating a DEV_RAW* makes only 1 channel(!)
		//	// '4' breaks all the supplied con files which reference recorded ARCHIVE files,
		//	// and shows 3 extra 'phantom' outports.  So set back to '1' for now.
		//	//desired_outports=4;
		//	desired_outports = 1;
		//	break;
		//case DEV_OPI_EXPLORATION:
		//	desired_outports = 5;
		//	break;
		//case DEV_NIA:
		//	desired_outports = 2;
		//	break;
		//case DEV_SBT2:
		//	desired_outports = 2;
		//	break;
		//case DEV_PENDANT3:
		//case DEV_SBT4:
		//	desired_outports = 4;
		//	break;
		//case DEV_QDS:
		case DEV_OPENBCI8:
			desired_outports = 8 + 3;
			break;
		case DEV_OPENBCI16:
			desired_outports = 16 + 3;
			break;
			//case DEV_NEUROSKY:
			//	desired_outports = 1;
			//	break;
		default:
			desired_outports = 7;
			break;
	}
	if (outports != desired_outports) {
		//report ("Compatibility Issue with loaded design found: port selection for EEG element was deprecated - please check EEG element output port connections! ");
		outports = desired_outports;
	}
}

void CBrainBayBaseEeg::save(HANDLE hFile)
{
	long l = (1 << resolution);  // compatibility to older configurations
	float dummy = (float)l;
	//save_object_basics(hFile, this);
	//save_property(hFile, "resolution", P_FLOAT, &dummy);
}

void CBrainBayBaseEeg::work(void)
{
	int i, x;

	switch (TTY.devicetype) {
		//case DEV_PENDANT3:
		//	for (x = 0; x<2; x++)
		//		pass_values(x, (float)PACKET.buffer[x] * (out_ports[x].out_max - out_ports[x].out_min) / (float)(1 << resolution) + out_ports[x].out_min);
		//	pass_values(2, (float)(PACKET.buffer[2]));  // valid indicator
		//	pass_values(3, (float)(PACKET.switches));
		//	break;

		//case DEV_MODEEG_P2:
		//case DEV_MODEEG_P3:
		//case DEV_MONOLITHEEG_P21:
		//	for (x = 0; x<6; x++)
		//		pass_values(x, (float)PACKET.buffer[x] * (out_ports[x].out_max - out_ports[x].out_min) / (float)(1 << resolution) + out_ports[x].out_min);
		//	pass_values(x, (float)PACKET.switches);
		//	break;

		case DEV_OPENBCI8:
			i = 8;
			goto openbci;
			break;
		case DEV_OPENBCI16:
			i = 16;
			break;
		openbci:	{
			float uvpercount, maxcount, pbufferuv;
			int pbuffer;
			maxcount = (float)((1 << 23) - 1);
			for (x = 0; x<i; x++) {
				uvpercount = (float)(out_ports[x].out_max) / maxcount;
				// PACKET.buffer is unsigned int, but our values are signed.
				pbuffer = (int)PACKET.buffer[x];
				pbufferuv = (float)pbuffer * uvpercount;
				pass_values(x, pbufferuv);
				// if (x == 1)	write_logfile("uvpc %f, pbuf %d, pbufuv %f\n", uvpercount, pbuffer, pbufferuv);
			}
			pass_values(x, (float)((int)PACKET.buffer[x]));  x++;
			pass_values(x, (float)((int)PACKET.buffer[x]));  x++;
			pass_values(x, (float)((int)PACKET.buffer[x]));  x++;
			break;
		}

		default:  // all other devices
			for (x = 0; x<outports; x++)
				pass_values(x, ((float)PACKET.buffer[x])  * (out_ports[x].out_max - out_ports[x].out_min) / (float)(1 << resolution) + out_ports[x].out_min);
			//break;
	}


	//if ((!TIMING.dialog_update) && (hDlg == ghWndToolbox)) {
	//	if (TTY.COMDEV != INVALID_HANDLE_VALUE) {
	//		char str[15];
	//		if (TTY.devicetype == DEV_IBVA) {
	//			sprintf(str, "%.2f V", (float)PACKET.buffer[5] * 16 / 1024);
	//			SetDlgItemText(hDlg, IDC_BATTERY, str);
	//		}
	//		if (TTY.devicetype == DEV_SBT2) {
	//			sprintf(str, "%d", PACKET.buffer[6]);
	//			SetDlgItemText(hDlg, IDC_SBT2STATUS, str);
	//		}
	//	}

	//	if ((!scrolling) && (CAPTFILE.do_read)) {
	//		DWORD x = SetFilePointer(CAPTFILE.filehandle, 0, NULL, FILE_CURRENT);
	//		x = x * 1000 / CAPTFILE.length / TTY.bytes_per_packet;
	//		SetScrollPos(GetDlgItem(hDlg, IDC_ARCHIVE_POSBAR), SB_CTL, x, 1);
	//	}
	//}
}

