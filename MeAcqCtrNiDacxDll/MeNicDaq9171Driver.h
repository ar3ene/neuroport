#pragma once
#include "..\CommonHardwareMesDll\AcqDriverxj.h"
#include "MeDeviceNI9205xj.h"
//#include "NI\NIDAQmx.h"


class  AFX_EXT_CLASS CMeNicDaq9171Driver : public CAcqDriverxj
{
public:
	CMeNicDaq9171Driver();
	~CMeNicDaq9171Driver();
public:
	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pMDTrial;
	CStimTrigxj* m_pStimTrigxj;
 	CDialog* m_pDlgParent;

	int m_nDeviceType;
	CMeDeviceNI9205xj* m_pDeviceNi;
	CStringArray m_sFoundDeviceList;
	CStringArray m_sFoundDvcTypList;
	CStringArray m_sFoundDaqPin2Chnl;
	int m_bFindNiDac9171;
	int m_bFindNiLinkDsub9205;

	double m_dAmpExpectMin;
	double m_dAmpExpectMax;

	int m_nSampRateID;
	double m_dSampleRate;
	double m_dTimeOut;
	int m_nSamplePerChnl;

	void* m_pTaskhdl;	 //==TaskHandle
	CStringA m_sTaskNameMe;
	CStringA m_sTaskNameNi;
	CStringA m_sTaskNameNiLast;
	int m_nTotalChl4CardPin;

	int m_bStopReadData;
	int m_nAcqStage;
	int m_nReadStreamMode;
	int m_nWorkMode;
	int m_bStopReadStatus;

	CWinThread* m_pWiThreadReadSnsStat;
	CWinThread* m_pWnThOpenBciMonit;
	CWinThread* m_pWnThOpenBciRecord;

private:
 	int read01();
	int write01();

public:
	int splitString(const CString& xstrInput, const CString& xstrDelimiter, CStringArray& xarrArrayStr);
	int stringSplitx(char *str, const char *delim, char ***array);// int *length);
	int daqMxErrChk(int nError);

	int cleanDevice();
	int resetDevice();

	int resetDeviceB(CStringA sDevice);
	int stopCheckCleanTask();
	int loadLastTask();
};


/*
AI Analog input channel
AISENSE Reference for each AI channel for NRSE measurements
COM Internally connected to the isolated ground reference
DO Digital output channel3
PFI Programmable function interface signal that functions as a digital input

NI 9205 == 32; DAQmx_Val_RSE
connect referenced single-ended (RSE) signals to the NI 9205. 
In an RSE configuration, the NI 9205 measures each channel with respect to COM.
To connect RSE signals to the NI 9205, 
you must connect the voltage ground signal to COM to keep the maximum working voltage in the specified range.

NI 9205 == 16; DAQmx_Val_Diff
Channel AI + AI-
0 AI0 AI8
1 AI1 AI9
2 AI2 AI10
3 AI3 AI11
4 AI4 AI12
5 AI5 AI13
6 AI6 AI14
7 AI7 AI15
16 AI16 AI24
17 AI17 AI25
18 AI18 AI26
19 AI19 AI27
20 AI20 AI28
21 AI21 AI29
22 AI22 AI30
23 AI23 AI31

*/
//int m_nLinkPinMode;

/*
No, you cannot create multiple tasks. This is a common error that beginners make. 
You can only have a single task for a specific hardware resource but I do not understand why you are not getting an error.

If you want to read multiple channels, you have to use all of them in the same task.
If they are configured the same, the syntaw would be something like 
Dev1/ai0:3 (for consecutive channels) or 
Dev1/ai0,Dev1/ai3 (for non-consecutive.

int testArray();

int CMeNicDaq9171Driver::testArray()
{
//To create a task and an analog input channel
#define TOTAL_CHNL 6
int nBuffSize = 1000;
int nRes = 0;
TaskHandle taskHandle[TOTAL_CHNL] = { NULL };
CStringA nNamePhysical[TOTAL_CHNL];// = "cDAQ1Mod1/ai0";
CStringA nNameGiven[TOTAL_CHNL];// = "VoltageC0";
const char dBuidInClock[] = "";// NULL;   //="";

CStringA taskName;
for (int i = 0; i < TOTAL_CHNL; i++) {
taskName.Format("MEG%d", i);
nRes = DAQmxCreateTask(taskName, &taskHandle[i]);
daqMxErrChk(nRes);

nNamePhysical[i].Format("cDAQ1Mod1/ai%d", i);
nNameGiven[i].Format("MChnl%d", i);
nRes = DAQmxCreateAIVoltageChan(taskHandle[i], nNamePhysical[i], nNameGiven[i], DAQmx_Val_Diff, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
daqMxErrChk(nRes);

//To configure the timing parameters
nRes = DAQmxCfgSampClkTiming(taskHandle[i], dBuidInClock, m_dSampleRate, DAQmx_Val_Rising, DAQmx_Val_ContSamps, nBuffSize);	//DAQmx_Val_FiniteSamps
daqMxErrChk(nRes);
}

//to start a task in C, use the DAQmxStartTask function:
for (int i = 0; i < TOTAL_CHNL; i++) {
nRes = DAQmxStartTask(taskHandle[i]);
//daqMxErrChk(nRes);
}

//To read data in C, (TaskHandle taskHandle, int32 numSampsPerChan, float64 timeout, bool32 fillMode, float64 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved);
int32 numSampsPerChan = 1000;
float64 timeout = 10.0;
int32 read = 0, nTotalRead=0;
float64 data[3000] = { 0 };
m_bStopReadData = false;
while (!m_bStopReadData) {
for (int i = 0; i < TOTAL_CHNL; i++) {
nRes = DAQmxReadAnalogF64(taskHandle[i], numSampsPerChan, m_dTimeOut, DAQmx_Val_GroupByChannel, data, 3000, &read, NULL);
daqMxErrChk(nRes);

CStringA s,ss;
for (int currSample = 0; currSample < read; currSample++) {
s.Format(" %f ", data[currSample]);	ss += s;
}
TRACE("\n Channel %d: %s \n", i, ss);
if(0 == i) nTotalRead += read;
}
if (nTotalRead >= 3000)m_bStopReadData = true;
//int i = 0;
//for (ChannelListIt currCh = channels.begin(); currCh != channels.end(); currCh++, i++) {
//	currCh->second->partial_sum += (VSUPPLY*SHUNT_GAIN*buffer[currSample] / sampleRatePerChannel); //sum energy
//	currCh->second->partial_total_time += (1 / sampleRatePerChannel); //sum time

//	if (currCh == channels.begin()) output << currCh->second->partial_total_time << "  " << VSUPPLY*SHUNT_GAIN*buffer[currSample] / sampleRatePerChannel << endl;

}

//To stop and clear a task
for (int i = 0; i < TOTAL_CHNL; i++) {
nRes = DAQmxStopTask(taskHandle[i]);
daqMxErrChk(nRes);

nRes = DAQmxClearTask(taskHandle[i]);
daqMxErrChk(nRes);
}


return true;

//analogInTask = new Task();
//AIChannel myChannel;
//myChannel = analogInTask.AIChannels.CreateVoltageChannel(
//	"dev1/ai0", //The physical name of the channel
//	"myChannel", //The name to associate with this channel
//	AITerminalConfiguration.Differential, //Differential wiring
//	-10, //10v minimum
//	10, //10v maximum
//	AIVoltageUnits.Volts //Use volts
//	);

//analogInTask.Timing.ConfigureSampleClock(
//	"/Dev1/PFI0", // external clock source line or use "" for internal clock
//	10000, // expected rate of external clock or actual rate of internal clock
//	SampleClockActiveEdge.Rising, // acquire on rising or falling edge of ticks
//	SampleQuantityMode.ContinuousSamples, // continuous or finite samples
//	1000 // number of finite samples to acquire or used for buffer size if continuous
//	);

//DigitalEdgeStartTriggerEdge triggerEdge = DigitalEdgeStartTriggerEdge.Rising;
//analogInTask.Triggers.StartTrigger.ConfigureDigitalEdgeTrigger("PFI0, triggerEdge);


//Create the reader and attach it to the stream
//AnalogSingleChannelReader reader = new AnalogSingleChannelReader(analogInTask.Stream);
////Perform the read
//double[] data = reader.ReadMultiSample(100);
}


*/

/*
int test();
int testtask01();


int CMeNicDaq9171Driver::test()
{
//To create a task and an analog input channel
int32 numSampsPerChan = 1000, nTotalChl = 3;
TaskHandle taskHandle=NULL;
CStringA nNamePhysical = "cDAQ1Mod1/ai0";
CStringA nNameGiven = "VoltageC0";
int nRes = 0;
nRes = DAQmxCreateTask("MEG", &taskHandle);
daqMxErrChk(nRes);

nRes = DAQmxCreateAIVoltageChan(taskHandle, nNamePhysical, nNameGiven, DAQmx_Val_Diff, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
daqMxErrChk(nRes);
nRes = DAQmxCreateAIVoltageChan(taskHandle, "cDAQ1Mod1/ai1", "VoltageC1", DAQmx_Val_Diff, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
daqMxErrChk(nRes);
nRes = DAQmxCreateAIVoltageChan(taskHandle, "cDAQ1Mod1/ai2", "VotageC2", DAQmx_Val_Cfg_Default, m_dAmpExpectMin, m_dAmpExpectMax, DAQmx_Val_Volts, NULL);
daqMxErrChk(nRes);

//To configure the timing parameters
const char dBuidInClock[] = "";// NULL;   //="";
nRes = DAQmxCfgSampClkTiming(taskHandle, dBuidInClock, m_dSampleRate, DAQmx_Val_Rising, DAQmx_Val_ContSamps, numSampsPerChan);	//DAQmx_Val_FiniteSamps
daqMxErrChk(nRes);

//To configure a start trigger on a rising digital signal coming in on PFI line 0 of the device, use the DAQmxCfgDigEdgeStartTrig function in C:
//nRes = DAQmxCfgDigEdgeStartTrig(taskHandle, "PFI0", DAQmx_Val_Rising);
//	daqMxErrChk(nRes);
//DAQmxCreateLinScale("Scaling1", m=0.3,b= 0.5, DAQmx_Val_Volts, "Volts") );   y = mx+b; //x==signal; y == scaled signal;
float64 dConvRate = 0;
nRes = DAQmxGetAIConvRate(taskHandle, &dConvRate);	  //for channel delay = 1.0/samplingrate;
//	daqMxErrChk(nRes);

//to start a task in C, use the DAQmxStartTask function:
nRes = DAQmxStartTask(taskHandle);
daqMxErrChk(nRes);

//To read data in C, (TaskHandle taskHandle, int32 numSampsPerChan, float64 timeout, bool32 fillMode, float64 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved);
float64 timeout = 10.0;
int32 read = 0, nTotalRead=0;
float64 data[3000] = { 0 };	 //= numSampsPerChan*nChnl;
while (!m_bStopReadData) {
ZeroMemory(data, 3000 * sizeof(float64));
nRes = DAQmxReadAnalogF64(taskHandle, numSampsPerChan, m_dTimeOut, DAQmx_Val_GroupByChannel, data, numSampsPerChan*nTotalChl, &read, NULL);
daqMxErrChk(nRes);
if (numSampsPerChan != read) {
TRACE("Read %d->%d \n", numSampsPerChan, read);
}

for (int c = 0; c < nTotalChl; c++) {
//CStringA s, ss;
//for (int currSample = 0; currSample < read; currSample++) {
//	s.Format(" %f ", data[currSample]);	ss += s;
//}
//TRACE("\n Channel %d: %s \n", c, ss);
double sum = 0;
for (int currSample = 0; currSample < read; currSample++) {
sum += data[c*read + currSample];// TRACE("record data:%f \n", data[currSample]);
}
TRACE("\n Channel %d sum %f \n", c, sum);
}

nTotalRead += read;
if (nTotalRead >= 3000)m_bStopReadData=true;
//int i = 0;
//for (ChannelListIt currCh = channels.begin(); currCh != channels.end(); currCh++, i++) {
//	currCh->second->partial_sum += (VSUPPLY*SHUNT_GAIN*buffer[currSample] / sampleRatePerChannel); //sum energy
//	currCh->second->partial_total_time += (1 / sampleRatePerChannel); //sum time

//	if (currCh == channels.begin()) output << currCh->second->partial_total_time << "  " << VSUPPLY*SHUNT_GAIN*buffer[currSample] / sampleRatePerChannel << endl;

}
//for (int i = 0; i < 1000; i++) TRACE("record data:%f \n", data[i]);

//To stop and clear a task
nRes = DAQmxStopTask(taskHandle);
daqMxErrChk(nRes);

nRes = DAQmxClearTask(taskHandle);
daqMxErrChk(nRes);


return true;

//analogInTask = new Task();
//AIChannel myChannel;
//myChannel = analogInTask.AIChannels.CreateVoltageChannel(
//	"dev1/ai0", //The physical name of the channel
//	"myChannel", //The name to associate with this channel
//	AITerminalConfiguration.Differential, //Differential wiring
//	-10, //10v minimum
//	10, //10v maximum
//	AIVoltageUnits.Volts //Use volts
//	);

//analogInTask.Timing.ConfigureSampleClock(
//	"/Dev1/PFI0", // external clock source line or use "" for internal clock
//	10000, // expected rate of external clock or actual rate of internal clock
//	SampleClockActiveEdge.Rising, // acquire on rising or falling edge of ticks
//	SampleQuantityMode.ContinuousSamples, // continuous or finite samples
//	1000 // number of finite samples to acquire or used for buffer size if continuous
//	);

//DigitalEdgeStartTriggerEdge triggerEdge = DigitalEdgeStartTriggerEdge.Rising;
//analogInTask.Triggers.StartTrigger.ConfigureDigitalEdgeTrigger("PFI0, triggerEdge);


//Create the reader and attach it to the stream
//AnalogSingleChannelReader reader = new AnalogSingleChannelReader(analogInTask.Stream);
////Perform the read
//double[] data = reader.ReadMultiSample(100);
}

int CMeNicDaq9171Driver::testtask01()
{
int32       error = 0;
TaskHandle  taskHandle = 0;
int32       read;
float64     data[1000];
char        errBuff[2048] = { '\0' };

// DAQmx analog voltage channel and timing parameters
DAQmxErrChk(DAQmxCreateTask("", &taskHandle));
DAQmxErrChk(DAQmxCreateAIVoltageChan(taskHandle, "Dev1/ai0", "", DAQmx_Val_Cfg_Default, -10.0, 10.0, DAQmx_Val_Volts, NULL));
DAQmxErrChk(DAQmxCfgSampClkTiming(taskHandle, "", 10000.0, DAQmx_Val_Rising, DAQmx_Val_FiniteSamps, 1000));
// DAQmx Start Code
DAQmxErrChk(DAQmxStartTask(taskHandle));
// DAQmx Read Code
DAQmxErrChk(DAQmxReadAnalogF64(taskHandle, 1000, 10.0, DAQmx_Val_GroupByChannel, data, 1000, &read, NULL));
// Stop and clear task

Error:

if (DAQmxFailed(error))
DAQmxGetExtendedErrorInfo(errBuff, 2048);

if (taskHandle != 0) {
DAQmxStopTask(taskHandle);
DAQmxClearTask(taskHandle);
}

if (DAQmxFailed(error))
TRACE("DAQmx Error: %s\n", errBuff);

return 0;
}

*/