#pragma once
#include <mutex>
#include <math.h>
#include "..\CommonToolDll\NeuromoreTime.h" //"NeuromoreTime.h"
#include "..\CommonToolDll\NeuromoreArray.h" //#include "NeuromoreArray.h"
#include "..\CommonToolDll\NeuromoreTimerx.h"

//#include "NeuromoreDeviceTypeIDs.h" 
//#include "NeuromoreOpenBciCommand.h"



class     AFX_EXT_CLASS  CNeuromoreSensor {

public:
	CNeuromoreSensor();
	CNeuromoreSensor(const CNeuromoreSensor& sensor); // copy constructor
	CNeuromoreSensor(const char* name, double sampleRate);
	CNeuromoreSensor(CString name, double sampleRate);
	CNeuromoreSensor(const char* name, double sampleRateOut, double sampleRateIn);
	virtual ~CNeuromoreSensor();
public:
	//
	// Contact Quality 
	//

	enum EContactQuality {
		CONTACTQUALITY_NOT_AVAILABLE = 0,
		CONTACTQUALITY_NO_SIGNAL = 1,
		CONTACTQUALITY_VERY_BAD = 2,
		CONTACTQUALITY_POOR = 3,
		CONTACTQUALITY_FAIR = 4,
		CONTACTQUALITY_GOOD = 5,
	};
public:
	CNeuromoreArray<double>		mInputChannel;		//Channel<double>	 the raw sensor data (before drift correction and upsampling)
	CNeuromoreArray<double>		mOutputChannel;		//Channel<double>	 the raw sensor data (before drift correction and upsampling)

	double					mSampleRate;		// the sensors sample rate (rate of the output channel)
	//ResampleProcessor		mResampler;			// the resampler

	uint32					mID;

	double					mLatency;			// sample latency in seconds
	double					mExpectedJitter;	// jitter in seconds that will be tolerated before starting drift correction

	EContactQuality			mContactQuality;	// quality of the sensor signal
	bool					mHasContactQuality;

	bool					mIsEnabled;			// enable/disable sensor (device definitions are static, but we can skip sensors if we want to, using the device config files)

 

	// the input sample queue
	CNeuromoreArray<double> mQueuedSamples;
	std::mutex		mQueuedSamplesLock;		// lock for queued samples queue Core::Mutex
	bool		mUseDriftCorrection;

	// sensor input stats
	double		mRealSampleRate;				// the actual sample rate of the input stream that goes into the sensor
	uint32		mNumDriftSamplesAdded;			// samples added to correct drift
	uint32		mNumDriftSamplesRemoved;		// samples removed to correct drift
	uint32		mNumLostSamples;

	// array of burst sizes of the last Update() calls for max burst delay calculation
	CNeuromoreArray<uint32> mBursts;

	//by jing
	CString m_sName;
 	int Independent;
	CNeuromoreTimerx m_timerx;

	double m_dChnlValueMin;
	double m_dChnlValueMax;
	CString m_sChnlUnit;
public:

	void FeedQueuedSamples();					// push queued samples into channel
	void ClearQueuedSamples();					// remove all queued samples

	// drift correction 
	void CorrectForDrift();						// performs the drift correction 
	
	// main update function
	void Update(const CNeuromoreTime& elapsed, const CNeuromoreTime& delta);

	// reset sensor
	void Reset();

	// synchronize the sensor so the next sample that is received falls on the given relative time
	void Sync(const CNeuromoreTime& time, bool usePadding = true);

	// set sensor start time (required for setting resampler clock start time)
	void SetStartTime(const CNeuromoreTime& seconds);

	void SetEnabled(bool enable = true) { mIsEnabled = enable; }
	bool IsEnabled() const { return mIsEnabled; }

	// input sample queue
	void AddQueuedSample(double value);
	uint32 GetNumQueuedSamples() const { return mQueuedSamples.Size(); }

	// the output channel
	//Channel<double>* GetOutput() { return mResampler.GetOutput()->AsType<double>(); }
	//Channel<double>* GetOutput() const { return mResampler.GetOutput()->AsType<double>(); }
	// legacy
	//Channel<double>* GetChannel() { return GetOutput(); }

	// the input channel
	//Channel<double>* GetInput() { return &mInputChannel; }

	//
	// Config
	//

	// naming helpers
	//void SetName(const char* name) { GetOutput()->SetName(name); GetInput()->SetName(name); }
	//const char* GetName() const { return GetOutput()->GetName(); }
	//const Core::CString& GetNameCString() const { return GetOutput()->GetNameCString(); }

	// identification
	uint32 GetID() const { return mID; }

	// drift correction
	void SetDriftCorrectionEnabled(bool enable = true) { mUseDriftCorrection = enable; }
	bool GetDriftCorrectionEnabled() const { return mUseDriftCorrection; }
	int32 CalculateDrift() const;



	bool HasContactQuality() const { return mContactQuality != CONTACTQUALITY_NOT_AVAILABLE; }
	void SetContactQuality(EContactQuality contactQuality) { mContactQuality = contactQuality; }
	EContactQuality GetContactQuality() const { return mContactQuality; }
	const char* GetContactQualityAsCString() const;
	static const char* GetContactQualityDescription(EContactQuality quality);
	//Core::Color GetContactQualityColor() const;

	// set output sample rate (doesn't change input rate)
	double GetSampleRate() const { return mSampleRate; }
	void SetSampleRate(double sampleRate);

	// measured input sample rate 
	double GetRealSampleRate() const { return mRealSampleRate; }

	// handle lost samples (from lost packets or similar) by adding dummy samples
	void HandleLostSamples(uint32 numLostSamples);
	uint32 GetNumLostSamples() const { return mNumLostSamples; }

	// the current sensor latency in seconds
	double GetLatency()	const { return mLatency; }
	void SetLatency(double latency) { mLatency = latency; }

	// the sensors current tolerated jitter
	double GetExpectedJitter() const;
	void SetExpectedJitter(double seconds) { mExpectedJitter = seconds; }

	// burst rate calculation
	uint32 GetLastBurstSize();
	uint32 FindMaxBurstSize() const;
	double CalculateAverageBurstSize() const;

	uint32 GetNumDriftSamplesAdded() const { return mNumDriftSamplesAdded; }
	uint32 GetNumDriftSamplesRemoved() const { return mNumDriftSamplesRemoved; }



};

