/*
 * PreciseTimer.cpp
 */

#include <algorithm>
#include <cerrno>
#include <sys/select.h>

#include "utils/PreciseTimer.h"

namespace simitar
{
namespace utils
{

const std::chrono::microseconds PreciseTimer::DEFAULT_SPIN(200);

PreciseTimer::time_point PreciseTimer::now()
{
	return clock::now();
}

PreciseTimer::clock::duration PreciseTimer::toDuration(double seconds)
{
	// keep the conversion inside the clock's range (int64 nanoseconds cover
	// about 292 years): NaN becomes zero and huge values are clamped
	const double MAX_SECONDS = 1.0e9;
	if (!(seconds == seconds))
	{
		seconds = 0.0;
	}
	seconds = std::max(-MAX_SECONDS, std::min(seconds, MAX_SECONDS));
	return std::chrono::duration_cast<clock::duration>(
			std::chrono::duration<double>(seconds));
}

double PreciseTimer::toSeconds(clock::duration d)
{
	return std::chrono::duration<double>(d).count();
}

void PreciseTimer::waitUntil(time_point target, std::chrono::microseconds spin)
{
	// coarse part: select() until `spin` before the target; select() is
	// restarted when a signal interrupts it
	for (;;)
	{
		clock::duration remaining = target - clock::now();
		if (remaining <= spin)
		{
			break;
		}
		std::chrono::microseconds us = std::chrono::duration_cast<
				std::chrono::microseconds>(remaining - spin);
		struct timeval tv;
		tv.tv_sec = static_cast<time_t>(us.count() / 1000000);
		tv.tv_usec = static_cast<suseconds_t>(us.count() % 1000000);
		int ret = select(0, NULL, NULL, NULL, &tv);
		if (ret == -1 && errno != EINTR)
		{
			break;
		}
	}

	// fine part: poll the monotonic clock
	while (clock::now() < target)
	{
	}
}

void PreciseTimer::waitFor(double seconds, std::chrono::microseconds spin)
{
	if (seconds <= 0.0)
	{
		return;
	}
	waitUntil(clock::now() + toDuration(seconds), spin);
}

} // namespace utils
} // namespace simitar
