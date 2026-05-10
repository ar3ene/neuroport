#include "stdafx.h"
#include "UtilityCytonxj.h"
void process_packets(void)
{
	static double calc;
	int t;

	//TIMING.ppscounter++;
	//TIMING.packetcounter++;


	//if (TIMING.dialog_update++ >= GLOBAL.dialog_interval) TIMING.dialog_update = 0;
	//if (TIMING.draw_update++ >= GLOBAL.draw_interval) TIMING.draw_update = 0;


	//if (GLOBAL.session_length && (TIMING.packetcounter >= GLOBAL.session_end)) {
	//	int sav_fly = GLOBAL.fly;
	//	SendMessage(ghWndStatusbox, WM_COMMAND, IDC_STOPSESSION, 0);

	//	TIMING.packetcounter = GLOBAL.session_start;
	//	for (t = 0; t<GLOBAL.objects; t++) objects[t]->session_pos(TIMING.packetcounter);
	//	int pos = get_sliderpos(TIMING.packetcounter);
	//	SendMessage(GetDlgItem(ghWndStatusbox, IDC_SESSIONPOS), TBM_SETSELSTART, TRUE, pos);

	//	if ((!sav_fly) && (GLOBAL.session_loop)) {
	//		reset_oscilloscopes();
	//		SendMessage(ghWndStatusbox, WM_COMMAND, IDC_RUNSESSION, 0);
	//	}

	//} else {

	//	for (t = 0; t<GLOBAL.objects; t++)
	//		if (objects[t]) objects[t]->work();

	//}
	//if (!TIMING.dialog_update) update_statusinfo();

}

CUtilityCytonxj::CUtilityCytonxj()
{
}


CUtilityCytonxj::~CUtilityCytonxj()
{
}


int CUtilityCytonxj::interpret24bitAsInt32(byte* byteArray)
{
	int newInt = (
		((0xFF & byteArray[0]) << 16) |
		((0xFF & byteArray[1]) << 8) |
		(0xFF & byteArray[2])
		);

	if ((newInt & 0x00800000) > 0) {
		newInt |= 0xFF000000;
	} else {
		newInt &= 0x00FFFFFF;
	}
	return newInt;
}

int CUtilityCytonxj::interpret16bitAsInt32(byte* byteArray)
{
	int newInt = (
		((0xFF & byteArray[0]) << 8) |
		(0xFF & byteArray[1])
		);

	if ((newInt & 0x00008000) > 0) {
		newInt |= 0xFFFF0000;
	} else {
		newInt &= 0x0000FFFF;
	}

	return newInt;
}

int CUtilityCytonxj::gain2scaleVolts(int gain)
{
	return  (4.5 / gain / (2^23 - 1));
	//Scale Factor (Volts/count) = 4.5 Volts / gain / (2^23 - 1);
	//gain = 1-24;
	//default gain for the board is 24x,
	//that gives 4.5 / 24 / (2^23 - 1) = .0223 uV per count
	//// So full scale +- range of microvolts in 24 bits is 2^23 * .02235 = +-187485.388 uV.
}

double CUtilityCytonxj::gain2scaleAccelerometer(int gain)
{
	double g = 2^4;
	return 0.002/g;//0.002/ 2.0^4.0;
	//Accelerometer Scale Factor = 0.002 / 2^4;
	//We assume 4Gs, so 2mG per digit
	//
}
void CUtilityCytonxj::parse_byte_OPENBCI(unsigned char actbyte, int channelsInPacket, PACKETStruct& packet, GLOBALStruct& global)
{
	static int bytecounter = 0;
	static int channelcounter = 0;
	static int tempval = 0;
	static unsigned char framenumber = 0;

	switch (packet.readstate) {

		// To better sync up when lost, look for two byte sequence.  It has happened
		// previously, that when data contains lots of A0's, sync could not reestablish.
		//
		case 0: 
			if (actbyte == 0xC0)			// look for end indicator
			packet.readstate++;
			break;

		case 1:	
			if (actbyte == 0xA0)		    // look for start indicator next
			packet.readstate++;
				else
					packet.readstate = 0;
			break;

		case 2:	
			if (actbyte != framenumber) {
				global.syncloss++;
			// but go ahead and parse it anyway, 
		}
				framenumber = actbyte + 1;		// next expected frame number
				bytecounter = 0;
				channelcounter = 0;
				tempval = 0;
				packet.readstate++;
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
				packet.buffer[channelcounter] = tempval;
				channelcounter++;
				if (channelcounter == channelsInPacket) {  // all channels arrived !
					packet.readstate++;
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
				packet.buffer[channelcounter] = tempval;
				channelcounter++;
				if (channelcounter == (channelsInPacket + 3)) {  // all channels arrived !
					packet.readstate++;
					bytecounter = 0;
					channelcounter = 0;
					tempval = 0;
				} else { bytecounter = 0; tempval = 0; }
			}
			break;

		case 5: 
			if (actbyte == 0xC0)     // if correct end delimiter found:
			{
				process_packets();   // call message pump
				packet.readstate = 1;
			} else {
				global.syncloss++;
				packet.readstate = 0;	// resync
			}
			break;

		default: packet.readstate = 0;  // resync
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
}