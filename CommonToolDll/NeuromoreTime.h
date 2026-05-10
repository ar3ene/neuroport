#pragma once
#include <chrono>
#include <ctime>
#include <CString>

#include "MeCommonStdIntDefine.h"

using namespace std;
using namespace std::chrono;

class    AFX_EXT_CLASS  CNeuromoreTime {
public:
	//CNeuromoreTime();
	//~CNeuromoreTime();
	// constructors
	CNeuromoreTime();
	CNeuromoreTime(const CNeuromoreTime& time);
	CNeuromoreTime(double seconds);
	CNeuromoreTime(uint64 seconds, uint32 nanoseconds);

	// destructor
	virtual ~CNeuromoreTime();

public:

	// the timestamp data
	uint64	mSeconds;
	uint32	mNanoSeconds;

public:
	//
	// Epoch CNeuromoreTime
	//

	// get current local epoch time
	static CNeuromoreTime Now();

	// converter epoch time to/from ISO 8601 CString representation
	CString AsUtcCString() const;
	static CNeuromoreTime FromUtcCString(const CString& utcCString);

	// absolute time formating
	// replaces %S/%M/%H/%d/%A/%a/%w/%m/%B/%b/%Y and %c // TODO fixme this doesn't support enough replacements to be useful!
	CString Format(const CString& format) const;

	//
	// Operators
	//

	// assignment operators
	CNeuromoreTime& operator=(const CNeuromoreTime& time);
	CNeuromoreTime& operator=(int seconds);
	CNeuromoreTime& operator=(uint64 seconds);
	CNeuromoreTime& operator=(double seconds);

	// mathematical assignment operations
	CNeuromoreTime& operator+=(const CNeuromoreTime& time);
	CNeuromoreTime& operator-=(const CNeuromoreTime& time);
	CNeuromoreTime& operator*=(uint32 factor);

	// mathematical operations
	CNeuromoreTime operator+(const CNeuromoreTime& time) const;
	CNeuromoreTime operator-(const CNeuromoreTime& time) const;
	CNeuromoreTime operator*(uint32 factor) const;

	// compare operators
	bool operator==(const CNeuromoreTime& time) const;
	bool operator!=(const CNeuromoreTime& time) const;
	bool operator<=(const CNeuromoreTime& time) const;
	bool operator>=(const CNeuromoreTime& time) const;
	bool operator<(const CNeuromoreTime& time) const;
	bool operator>(const CNeuromoreTime& time) const;

	bool operator==(double time) const;
	bool operator!=(double time) const;
	bool operator<=(double time) const;
	bool operator>=(double time) const;
	bool operator<(double time) const;
	bool operator>(double time) const;

	// other methods
	CNeuromoreTime Clamp(const CNeuromoreTime& min, const CNeuromoreTime& max) const;

	// time base conversions
	double InMicroseconds() const;
	double InMilliseconds() const;
	double InSeconds() const;
	double InMinutes() const;
	double InHours() const;
	double InDays() const;

private:
	void Format(const CString& format, CString& result) const;
	bool IsValid() const;

	void InitFrom(double seconds);

	// std time helpers
	time_t ToStdTime() const;
	static CNeuromoreTime FromStdTime(time_t stdTime);
};

