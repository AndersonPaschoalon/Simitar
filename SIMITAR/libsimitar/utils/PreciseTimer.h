/*
 * PreciseTimer.h
 *
 * Waits with sub-millisecond precision. sleep()/usleep() may oversleep by the
 * scheduler's timer slack, so the wait is split in two: select() sleeps while
 * more than a threshold remains, then the monotonic clock is polled until the
 * target time. Only the last stretch busy-waits, which keeps the CPU usage low
 * when many flow threads run at the same time.
 */

#ifndef PRECISETIMER_H_
#define PRECISETIMER_H_

#include <chrono>

namespace simitar
{
namespace utils
{

class PreciseTimer
{
public:
	typedef std::chrono::steady_clock clock;
	typedef clock::time_point time_point;

	static time_point now();

	/**
	 * Block until the target time. Returns immediately if it already passed.
	 * @param target time to wake up.
	 * @param spin length of the final busy-waiting stretch.
	 */
	static void waitUntil(time_point target,
			std::chrono::microseconds spin = DEFAULT_SPIN);

	/**
	 * Block for the given number of seconds (non-positive values return
	 * immediately).
	 */
	static void waitFor(double seconds,
			std::chrono::microseconds spin = DEFAULT_SPIN);

	/**
	 * Convert seconds (double) to the clock's duration. NaN becomes zero and
	 * the value is clamped to +/- 1e9 seconds.
	 */
	static clock::duration toDuration(double seconds);

	/**
	 * Convert a duration to seconds (double).
	 */
	static double toSeconds(clock::duration d);

private:

	/**
	 * Default length of the busy-waiting stretch at the end of a wait.
	 */
	static const std::chrono::microseconds DEFAULT_SPIN;

};

} // namespace utils
} // namespace simitar

#endif /* PRECISETIMER_H_ */
