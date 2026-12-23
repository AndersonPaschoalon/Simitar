/*
 * ConstantsDeinition.h
 *
 *  Created on: 4 de jul de 2016
 *      Author: apaschoalon
 Alguns tutoriais importantes:
 Select ao inves de sleep:
 http://stackoverflow.com/questions/3125645/why-use-select-instead-of-sleep
 Current time thread safe:
 http://stackoverflow.com/questions/3220224/is-the-gettimeofday-function-thread-safe-in-linux
 http://stackoverflow.com/questions/18348383/time-related-functions-and-multiple-threads
 http://stackoverflow.com/questions/10894504/is-there-any-stdchrono-thread-safety-guaranty-even-with-multicore-context
 http://stackoverflow.com/questions/3220224/is-the-gettimeofday-function-thread-safe-in-linux
 http://en.cppreference.com/w/cpp/chrono/system_clock/now
 */

#ifndef DEFINES_H_
#define DEFINES_H_

namespace simitar
{

/**
 * Time scale enumeration used by NetworkFlow
 */
typedef enum
{
	milliseconds, seconds
} time_scale;

/**
 * What ends an ON period of a flow whose generator draws from the models,
 * when the drawn inter-departure times do not fit in its captured duration.
 * Each criterion is a limit k on the extension of the window: the period
 * may last up to k times its captured ON time (plus the generator's own
 * delays), and ends when its captured number of packets is sent or when
 * the next packet would fall beyond the limit.
 * - termination_timeout: k = 1, the captured ON time;
 * - termination_compromise: a finite k > 1 (2 by default);
 * - termination_packet_count: k = infinity, every packet is sent.
 */
typedef enum
{
	termination_timeout, termination_compromise, termination_packet_count
} flow_termination;

/**
 * Default window extension limit k of termination_compromise.
 */
#define DEFAULT_MAX_WINDOW_EXTENSION 2.0


/**
 * Constants
 */
#define CHAR_SMALL_BUFFER 50
#define CHAR_BUFFER 120
#define CHAR_MEDIUM_BUFFER 500
#define CHAR_LARGE_BUFFER 1000
#define CHAR_HUGE_BUFFER 10000
#define MEGA_POWER 1000000
// version of XML Compact trace description
// Compact Trace Descriptor format. The default (v1) uses descriptive XML
// labels and reads every descriptor in data/xml/. CDT_V2 selects the compact
// labels (v2), introduced for the paper experiments: configure with
// -DSIMITAR_CDT_V2=ON.


/**
 * Port number type
 */
typedef unsigned int port_number;

/**
 * Time to live type
 */
typedef unsigned short int ttl_val;

/**
 * Time type
 */
typedef double time_sec;

/**
 * Packet size type
 */
typedef double packet_size;

/**
 * Kbytes type
 */
typedef long int kbytes;

/**
 * Counter type
 */
typedef unsigned int counter;

/**
 * Default file cut time: inter-packet times smaller than this value (in
 * seconds) belong to the same file (burst). Currently not referenced by
 * the library.
 */
const time_sec DEFAULT_FILE_CUT_TIME = 0.1;

/**
 * Default session cut time, in seconds: an inter-packet time larger than
 * this value ends an ON period (session) and starts an OFF period. The
 * DataProcessor uses the same value (30 s) as its default.
 */
const time_sec DEFAULT_SESSION_CUT_TIME = 30;

/**
 * Cut value for packet size modes distributions. A value smaller than
 * PACKET_SIZE_MODE_CUT_VALUE belongs to the first mode, and a larger to the
 * second mode.
 */
const int PACKET_SIZE_MODE_CUT_VALUE = 500;

/**
 * Largest transport-layer port number.
 */
const port_number MAX_TRANSPORT_PORT_NUMBER = 65535;

//const unsigned int MAX_TCP_PACKET_SIZE = 1518;
/**
 * Largest payload, in bytes, of a TCP packet sent by the libtins engine.
 */
const unsigned int MAX_TCP_PACKET_SIZE = 1000;


} // namespace simitar

#endif /* DEFINES_H_ */
