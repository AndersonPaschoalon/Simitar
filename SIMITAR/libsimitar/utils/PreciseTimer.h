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

/**
 * @brief Static helpers to wait until a time point, or for a duration, with
 * sub-millisecond precision using the monotonic (steady) clock.
 */
class PreciseTimer
{
public:
	/// Monotonic clock used for all waits.
	typedef std::chrono::steady_clock clock;
	/// Time point of the monotonic clock.
	typedef clock::time_point time_point;

	/**
	 * @brief Returns the current time of the monotonic clock.
	 * @return Current time point.
	 */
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
	 * @param seconds time to wait, in seconds.
	 * @param spin length of the final busy-waiting stretch.
	 */
	static void waitFor(double seconds,
			std::chrono::microseconds spin = DEFAULT_SPIN);

	/**
	 * Convert seconds (double) to the clock's duration. NaN becomes zero and
	 * the value is clamped to +/- 1e9 seconds.
	 * @param seconds time in seconds.
	 * @return equivalent duration of the clock.
	 */
	static clock::duration toDuration(double seconds);

	/**
	 * Convert a duration to seconds (double).
	 * @param d duration to convert.
	 * @return duration in seconds.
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
