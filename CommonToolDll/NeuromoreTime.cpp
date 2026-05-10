#include "stdafx.h"
#include "NeuromoreTime.h"


//
//CNeuromoreTime::CNeuromoreTime()
//{
//}
//
//
//CNeuromoreTime::~CNeuromoreTime()
//{
//}

// default constructor
CNeuromoreTime::CNeuromoreTime()
{
	mSeconds = 0;
	mNanoSeconds = 0;
}


// copy constructor
CNeuromoreTime::CNeuromoreTime(const CNeuromoreTime& time)
{
	*this = time;
}


// constructor
CNeuromoreTime::CNeuromoreTime(double seconds)
{
	InitFrom(seconds);
}


// constructor
CNeuromoreTime::CNeuromoreTime(uint64 seconds, uint32 nanoseconds)
{
	mSeconds = seconds;
	mNanoSeconds = nanoseconds;
}


// destructor
CNeuromoreTime::~CNeuromoreTime()
{
}


// current local epoch time
CNeuromoreTime CNeuromoreTime::Now()
{
	// get the high resolution time time stamp and the milliseconds that passed till then
#if defined(NEUROMORE_PLATFORM_WINDOWS) || defined(NEUROMORE_PLATFORM_ANDROID)

	const uint64 numSeconds = duration_cast<seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
	const uint32 numMilliseconds = duration_cast<milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count() - numSeconds * 1000;

	// return time object, including milliseconds if available
	return CNeuromoreTime(numSeconds, numMilliseconds * 1000 * 1000);
#else
	// don't use millisecond precission
	const time_t systemClockTime = system_clock::to_time_t(std::chrono::system_clock::now());
	return CNeuromoreTime((uint64)systemClockTime);
#endif
}


time_t CNeuromoreTime::ToStdTime() const
{
	return (time_t)mSeconds;
}


CNeuromoreTime CNeuromoreTime::FromStdTime(time_t stdTime)
{
	return CNeuromoreTime((uint64)stdTime, 0);
}


// to make sure we have a valid struct (not all value combinations are valid)
bool CNeuromoreTime::IsValid() const
{
	// only thing that can be invalid is the nanoseconds (it doesn't utilize the full range of the datatype)
	return mNanoSeconds < 1E9;
}


// convert to ISO 8601 CString representation
CString CNeuromoreTime::AsUtcCString() const
{
	// Format is: "yyyy-MM-ddThh:mm:ssZ"
	// example:    2015-10-31T09:15:32Z 

	// use gmtime for this
	time_t time = ToStdTime();
	tm utcDateTime = *gmtime(&time);

	// read out all date time values
	const uint32 year = utcDateTime.tm_year + 1900; // tm_year = years since 1900
	const uint32 month = utcDateTime.tm_mon + 1; // tm_mon = months since january [0, 11]
	const uint32 day = utcDateTime.tm_mday;

	const uint32 hour = utcDateTime.tm_hour;
	const uint32 minute = utcDateTime.tm_min;
	const uint32 second = utcDateTime.tm_sec;

	// construct the CString
	CString result;
#if defined(NEUROMORE_PLATFORM_WINDOWS) || defined(NEUROMORE_PLATFORM_ANDROID)
	// TODO ask a time-zone wizard to check this for correctness:
	const uint32 ms = mNanoSeconds / 1E6;		// gmtime doesn't support milliseconds precision so we take it directly from the timestamp, assuming the seconds lign up in both representations

	result.Format("%i-%02i-%02iT%02i:%02i:%02iZ%04i", year, month, day, hour, minute, second, ms);
#else
	//LogWarning("DateTime::NowUTC: iOS doesnt support high_resolution_clock. Date time stamp will be created at second basis only.");
	//result.Format("%i-%02i-%02iT%02i:%02i:%02iZ", year, month, day, hour, minute, second);
#endif
	return result;
}


// time formating using std::put_time
// replaces %S/%M/%H/%d/%A/%a/%w/%m/%B/%b/%Y and %c
CString CNeuromoreTime::Format(const CString& format) const
{
	CString tmp;
	Format(format, tmp);
	return tmp;
}


// time formating using std::put_time
// replaces %S/%M/%H/%d/%A/%a/%w/%m/%B/%b/%Y and %c
void CNeuromoreTime::Format(const CString& format, CString& result) const
{
	//result = format;

	//// format CString doesn't contain any literals
	//if (format.Contains("%") == false)
	//	return;

	//// strftime literals
	//const uint32 numLiterals = 15;
	//const char* literals[numLiterals] = { "%S", "%M", "%H", "%d", "%A", "%a", "%w", "%m", "%B", "%b", "%Y", "%c" };

	//// start with format CString

	//// holds the replacement CStrings
	//CString tempCString;

	//// convert to std::time_t (has 1 second resolution)
	//time_t stdTime = ToStdTime();

	//for (uint32 i = 0; i < numLiterals; ++i) {
	//	// check if literal is present first
	//	if (result.Contains(literals[i]) == false)
	//		continue;

	//	// evaluate literal with strftime
	//	tempCString.Resize(256);
	//	size_t length = std::strftime(tempCString.AsChar(), tempCString.GetMaxLength(), literals[i], std::localtime(&stdTime));
	//	tempCString.Resize((uint32)length);

	//	// replace text
	//	result.Replace(literals[i], tempCString.AsChar());
	//}

	//// special microsecond literal (not part of strftime)
	//const char* msLiteral = "%f";
	//if (result.Contains(msLiteral) == true) {
	//	const uint32 ms = (*this - FromStdTime(stdTime)).mNanoSeconds / 1000 / 1000;
	//	tempCString.Format("%03i", ms);
	//	result.Replace(msLiteral, tempCString.AsChar());
	//}

}


CNeuromoreTime CNeuromoreTime::FromUtcCString(const CString& utcCString)
{
	// Format is: "yyyy-MM-ddThh:mm:ssZ"
	// example:    2015-10-31T09:15:32Z 

	// parse CString with sscanf
	//tm time;
	//int year;
	//const int numParsed = sscanf(utcCString.AsChar(), "%4i-%2i-%2iT%2i:%2i:%2i", &year, &time.tm_mon, &time.tm_mday, &time.tm_hour, &time.tm_min, &time.tm_sec);
	//if (numParsed == 6) {
	//	// calculate year
	//	time.tm_year = year - 1900;

	//	return CNeuromoreTime::FromStdTime(std::mktime(&time));
	//}

	return CNeuromoreTime(0);
}


void CNeuromoreTime::InitFrom(double seconds)
{
	mSeconds = (uint64)seconds;											// cast to integer rounds down
	mNanoSeconds = (uint32)((seconds - (double)mSeconds) * 1E9);		// convert remainder to microseconds
}


// assignment operator
CNeuromoreTime& CNeuromoreTime::operator=(const CNeuromoreTime& time)
{
	mSeconds = time.mSeconds;
	mNanoSeconds = time.mNanoSeconds;

	return *this;
}


// int 
CNeuromoreTime& CNeuromoreTime::operator=(int seconds)
{
	mSeconds = seconds;
	mNanoSeconds = 0;

	return *this;
}


// uint64
CNeuromoreTime& CNeuromoreTime::operator=(uint64 seconds)
{
	mSeconds = seconds;
	mNanoSeconds = 0;

	return *this;
}


// set from double
CNeuromoreTime& CNeuromoreTime::operator=(double seconds)
{
	InitFrom(seconds);
	return *this;
}


// add assignment
CNeuromoreTime& CNeuromoreTime::operator+=(const CNeuromoreTime& time)
{
	mSeconds += time.mSeconds;
	mNanoSeconds += time.mNanoSeconds;

	// handle the overflow in microseconds
	if (mNanoSeconds >= 1E9) {
		mSeconds++;
		mNanoSeconds -= 1E9;
	}

	return *this;
}


// subtract assignment
CNeuromoreTime& CNeuromoreTime::operator-=(const CNeuromoreTime& time)
{
	// make sure we do not not underflow
	if (time >= *this) {
		mSeconds = 0;
		mNanoSeconds = 0;
	} else {
		mSeconds -= time.mSeconds;

		// again, make sure we do not underflow
		if (time.mNanoSeconds > mNanoSeconds) {
			// note: the underflow can occur only once per operation
			const uint32 nanoSecondsToSubtract = time.mNanoSeconds - mNanoSeconds;

			// clamp to 0
			if (mSeconds == 0) {
				mNanoSeconds = 0;
			} else {
				mSeconds--;
				mNanoSeconds = 1E9 - nanoSecondsToSubtract;
			}
		} else {
			mNanoSeconds -= time.mNanoSeconds;
		}
	}

	return *this;
}


// multiply assignment
CNeuromoreTime& CNeuromoreTime::operator*=(uint32 factor)
{
	// naive way, just to be safe
	while (factor > 1) {
		factor--;
		*this += *this;
	}

	return *this;
}


// add
CNeuromoreTime CNeuromoreTime::operator+(const CNeuromoreTime& time) const
{
	CNeuromoreTime result = *this;
	result += time;
	return result;
}


// subtract
CNeuromoreTime CNeuromoreTime::operator-(const CNeuromoreTime& time) const
{
	CNeuromoreTime result = *this;
	result -= time;
	return result;
}


// multiply by integer
CNeuromoreTime CNeuromoreTime::operator*(uint32 factor) const
{
	CNeuromoreTime result = *this;
	result *= factor;
	return result;
}


/////////////////////////////////////

// equality operator 
bool CNeuromoreTime::operator==(const CNeuromoreTime& time) const
{
	return ((mSeconds == time.mSeconds) && (mNanoSeconds == time.mNanoSeconds));
}


// inequality operator
bool CNeuromoreTime::operator!=(const CNeuromoreTime& time) const
{
	return ((mSeconds != time.mSeconds) || (mNanoSeconds != time.mNanoSeconds));
}


// comparison operator
bool CNeuromoreTime::operator<=(const CNeuromoreTime& time) const
{
	return ((*this < time) || (*this == time));
}


// comparison operator
bool CNeuromoreTime::operator>=(const CNeuromoreTime& time) const
{
	return ((*this > time) || (*this == time));
}


// comparison operator
bool CNeuromoreTime::operator<(const CNeuromoreTime& time) const
{
	if (mSeconds < time.mSeconds)
		return true;

	if (mSeconds == time.mSeconds)
		if (mNanoSeconds < time.mNanoSeconds)
			return true;

	return false;
}


// comparison operator
bool CNeuromoreTime::operator>(const CNeuromoreTime& time) const
{
	if (mSeconds > time.mSeconds)
		return true;

	if (mSeconds == time.mSeconds)
		if (mNanoSeconds > time.mNanoSeconds)
			return true;

	return false;
}

/////////////////////////////////////


// equality operator 
bool CNeuromoreTime::operator==(double time) const
{
	return (InSeconds() == time);
}


// inequality operator
bool CNeuromoreTime::operator!=(double time) const
{
	return (InSeconds() != time);
}


// comparison operator
bool CNeuromoreTime::operator<=(double time) const
{
	return (InSeconds() <= time);
}


// comparison operator
bool CNeuromoreTime::operator>=(double time) const
{
	return (InSeconds() >= time);
}


// comparison operator
bool CNeuromoreTime::operator<(double time) const
{
	return (InSeconds() < time);
}


// comparison operator
bool CNeuromoreTime::operator>(double time) const
{
	return (InSeconds() > time);
}

//////////////////////////////////////////


// convert to microseconds
double CNeuromoreTime::InMicroseconds() const
{
	return ((double)mSeconds * (double)1E6) + ((double)mNanoSeconds / (double)1E3);
}


// convert to milliseconds
double CNeuromoreTime::InMilliseconds() const
{
	return ((double)mSeconds * (double)1E3) + ((double)mNanoSeconds / (double)1E6);
}


// convert to seconds (is also the standard double conversion)
double CNeuromoreTime::InSeconds() const
{
	return (double)mSeconds + (double)(mNanoSeconds / 1E9);
}


// convert to minutes
double CNeuromoreTime::InMinutes() const
{
	// FIXME implement a more precise version that operates directly on integer?
	return InSeconds() / 60.0;
}


// convert to hours
double CNeuromoreTime::InHours() const
{
	// FIXME implement a more precise version that operates directly on integer?
	return InSeconds() / 3600.0;
}


// convert to days
double CNeuromoreTime::InDays() const
{
	// FIXME implement a more precise version that operates directly on integer?
	return InSeconds() / (3600.0 * 24.0);
}

//////////////////////////////////////////


// clamp
CNeuromoreTime CNeuromoreTime::Clamp(const CNeuromoreTime& min, const CNeuromoreTime& max) const
{
	if (*this < min)
		return min;

	else if (*this > max)
		return max;

	return *this;
}
