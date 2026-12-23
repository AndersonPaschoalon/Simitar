/*
 * TinsFlow.h
 *
 *  Created on: 3 de out de 2017
 *      Author: anderson
 */

#ifndef TINSFLOW_H_
#define TINSFLOW_H_

#include "flows/DummyFlow.h"
#include "statistics/StochasticSampler.h"
#include <tins/tins.h>

using namespace Tins;

namespace simitar
{
namespace flows
{

/**
 * Flow generator crafted with libtins. Each ON period of the flow (inherited
 * loop of DummyFlow::flowStart) sends its packets with inter-departure times
 * and frame sizes drawn from the flow's stochastic models:
 * - inter-departure times: the best model (position 0, sorted by AIC or BIC
 *   by the trace-analyzer);
 * - frame sizes: each packet belongs to mode 1 or mode 2 with the captured
 *   proportion of packets, and its size is drawn from the best model of that
 *   mode, clamped to the mode's range.
 * The send times are scheduled on the monotonic clock and waited for with
 * PreciseTimer (select() plus polling). When a packet goes out late, the
 * timeline (and the end of the ON window) is shifted by the delay, so the
 * following intervals are not compressed. The period ends when its captured
 * number of packets was sent or when the next departure falls after the end
 * of the window; in the second case the missing packets are not sent (a known
 * loss of the model, which describes the whole flow and not each period).
 */
class TinsFlow: public DummyFlow
{
public:

	/**
	 * Build the engine. The sampler is seeded on the first ON period.
	 */
	TinsFlow();

	/**
	 * Destructor. It does nothing.
	 */
	virtual ~TinsFlow();

	/**
	 * Server mode is not implemented for libtins: the generated packets do
	 * not need a receiver.
	 * @param netInterface
	 * @return 0
	 */
	int server(const std::string& netInterface);

	/**
	 * Send one ON period of the flow.
	 * @param flowId flow identifier, for logs
	 * @param onTime duration of the ON period, in the flow's time scale
	 * @param npackets number of packets captured in this ON period
	 * @param nbytes number of bytes captured in this ON period (unused)
	 * @param netInterface network interface used to send the packets
	 */
	void flowGenerate(const counter& flowId, const time_sec& onTime,
			const uint& npackets, const uint& nbytes,
			const std::string& netInterface);

private:
	/**
	 * Build the headers of the flow's packets, with an empty payload
	 * (RawPDU) when the protocol stack has one.
	 * @return the packet, or NULL if the link protocol is not supported
	 */
	PDU* buildPdu();

	/**
	 * Draw a frame size (bytes) from the best model of one mode.
	 * @param mode1 true for mode 1 (small packets), false for mode 2
	 */
	unsigned int drawFrameSize(bool mode1);

	// the address, or the unspecified one (0.0.0.0 or ::) when libtins
	// cannot parse it, as in descriptors of flows without addresses
	static std::string validAddress(const std::string& address, bool ipv6);

	statistics::StochasticSampler m_sampler;
	bool m_samplerSeeded;
};

} // namespace flows
} // namespace simitar

#endif /* TINSFLOW_H_ */
