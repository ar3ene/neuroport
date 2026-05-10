#include "stdafx.h"
#include "MeAcgChannel02Acq.h"


CMeAcgChannel02Acq::CMeAcgChannel02Acq()
{
}


CMeAcgChannel02Acq::~CMeAcgChannel02Acq()
{
}


int CMeAcgChannel02Acq::reset4record()
{
	m_i64CurntSample = 0;

	return true;
}


int CMeAcgChannel02Acq::update(const CNeuromoreTime& elapsed, const CNeuromoreTime& delta)
{
	//
	// feed forward all queued samples
	//

	////mQueuedSamplesLock.Lock();
	//	const uint32 numQueuedSamples = mQueuedSamples.Size();

	//// always reset counter before adding the new samples
	////GetInput()->BeginAddSamples();
	//	// add samples to raw sample channel
	//for (uint32 i = 0; i < numQueuedSamples; ++i)
	//	mInputChannel.Add(mQueuedSamples[i]);// GetInput()->AddSample(mQueuedSamples[i]);

	//// clear the queued samples
	//mQueuedSamples.Clear();
	//m_timerx.Reset();

	//mQueuedSamplesLock.Unlock();

	//mResampler.Update(elapsed, delta);

	// increase elapsed time of the channels and update latency
	//GetOutput()->SetElapsedTime(elapsed);
	//GetInput()->SetElapsedTime(elapsed);
	//GetOutput()->UpdateLatency();
	//GetInput()->UpdateLatency();

	//// shift all values one element towards index 0
	//const uint32 numBursts = mBursts.Size();
	//for (uint32 i = 1; i<numBursts; ++i)
	//	mBursts[i - 1] = mBursts[i];

	//// add the new value at the end
	//mBursts[numBursts - 1] = numQueuedSamples;

	//const CNeuromoreTime realElapsedTime = delta.GetTimeDelta();// GetInput()->GetElapsedTime();
	// calculate the real (hardware) sample rate of the sensor
	const uint32 numSamplesReceivedTotal = m_i64CurntSample;// mInputChannel.Size();// GetInput()->GetSampleCounter();
	if (elapsed > 0) {
		m_dRealSampleRate = numSamplesReceivedTotal / elapsed.InSeconds();
	}

	// correct hardware clock drift (iff enabled in sensor and in engine and input channel is of constant sample rate)
	//if (mUseDriftCorrection == true && GetEngine()->GetDriftCorrectionSettings().mIsEnabled == true)
	//	CorrectForDrift();}

	return true;
}

int CMeAcgChannel02Acq::sync(const CNeuromoreTime& time, bool usePadding)
{
	return true;
}


int CMeAcgChannel02Acq::setDriftCorrectEnable(int bEnable)
{
	return true;
}
