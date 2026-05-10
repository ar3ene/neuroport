#pragma once
#include "PADK140/Inc/PDI.h"
#define _USING_TIMER
#define IS_LIBPAT(eT) ((eT == PI_TRK_LIBERTY) || (eT == PI_TRK_PATRIOT) || (eT == PI_TRK_LATUS) || (eT == PI_TRK_PALATUS))

#define BUFFER_SIZE_30SEC 0x1FA400   // 30 seconds of xyzaer+fc 8 sensors at 240 hz 
#define TEST_FRAME_SIZE	42			 // xyzaer+fc+ts+crlf = 42 bytes
#define TEST_SENSOR_COUNT 3
#define TEST_UPDATE_RATE_PER_SEC 240
#define TEST_BYTES_PER_SEC (TEST_FRAME_SIZE * TEST_SENSOR_COUNT * TEST_UPDATE_RATE_PER_SEC)
#define TEST_BYTES_PER_MIN (TEST_BYTES_PER_SEC * 60)
#define TEST_OVERFLOW (TEST_BYTES_PER_SEC * 30)

#define TEST_RECORD_MINUTES 5
#define BUFFER_SIZE_5MIN   ((TEST_BYTES_PER_MIN) * TEST_RECORD_MINUTES) + TEST_OVERFLOW          // xyzaer+fc 3 sensors at 240hz
#define BUFFER_SIZE BUFFER_SIZE_5MIN
// This structure matches output frame of Liberty/Patriot/LATUS/PatW frames ONLY
typedef struct {
	BINHDR hdr;
	DWORD  dwFC;
	DWORD  dwTS;
	PDI3vec pos;
	PDI3vec euler;
	CHAR   crlf[2];
} LIBPAT_CAP_FRAME, * PLIBPATCAP_FRAME;
class CPhAcqDefines
{
};

