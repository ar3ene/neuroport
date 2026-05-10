#include "stdafx.h"
#include "StreamerFile.h"


CStreamerFile::CStreamerFile()
{
}
CStreamerFile::CStreamerFile(const char *file, const char *file_mode)
{
	strcpy_s(this->file, file);
	strcpy_s(this->file_mode, file_mode);
	fp = NULL;
}

CStreamerFile::~CStreamerFile()
{
	if (fp != NULL) {
		fclose(fp);
	}
}

int CStreamerFile::init_streamer()
{
	//if ((strcmp(file_mode, "w") != 0) && (strcmp(file_mode, "w+") != 0) &&
	//	(strcmp(file_mode, "a") != 0) && (strcmp(file_mode, "a+") != 0)) {
	//	return INVALID_ARGUMENTS_ERROR;
	//}
	//fp = fopen(file, file_mode);
	//if (fp == NULL) {
	//	return GENERAL_ERROR;
	//}
	return STATUS_OK;
}

void CStreamerFile::stream_data(double *data, int len, double timestamp)
{
	for (int i = 0; i < len; i++) {
		fprintf(fp, "%lf,", data[i]);
	}
	fprintf(fp, "%lf\n", timestamp);
}