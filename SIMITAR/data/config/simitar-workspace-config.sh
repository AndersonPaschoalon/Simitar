###############################################################################
# All applications work relative to the SIMITAR root directory, derived from
# the location of this script, so it may be sourced from any directory:
#   source data/config/simitar-workspace-config.sh
# It also puts the executables built by CMake (build/bin) in the PATH.
###############################################################################
export SIMITAR_WORKSPACE="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
export PATH="${SIMITAR_WORKSPACE}/build/bin:${PATH}"

###############################################################################
# Simitar log dir 
###############################################################################
export SIMITAR_LOG_DIR=${SIMITAR_WORKSPACE}'/data/log/'

###############################################################################
# Test data directory
###############################################################################
export SIMITAR_TEST_DATA_DIR=${SIMITAR_WORKSPACE}'/data/test/'

###############################################################################
# Compact Trace Descriptor XML directory
###############################################################################
export SIMITAR_CTD_XML_DIR=${SIMITAR_WORKSPACE}'/data/xml/'

###############################################################################
# Database version
###############################################################################
export SIMITAR_DATABASE_VERSION='2'

###############################################################################
# Database location and name (V1)
###############################################################################
export SIMITAR_DATABASE_V1=${SIMITAR_WORKSPACE}'/data/db/trace_v1.db'

###############################################################################
# Database location and name (V2)
###############################################################################
export SIMITAR_DATABASE_V2=${SIMITAR_WORKSPACE}'/data/db/trace.db'

###############################################################################
# Current Database version
###############################################################################
export SIMITAR_DATABASE=${SIMITAR_DATABASE_V2}

###############################################################################
# Simitar logfile 
###############################################################################
export SIMITAR_LOGFILE=${SIMITAR_LOG_DIR}'simitar.log'

###############################################################################
# Test database
###############################################################################
export SIMITAR_TEST_DATABASE=${SIMITAR_TEST_DATA_DIR}'regressiontests_trace.db'

###############################################################################
# Test IP and MAC file
###############################################################################
export SIMITAR_TEST_IPMAC=${SIMITAR_TEST_DATA_DIR}'ipmac.csv'

###############################################################################
# Test XML CTD default file
###############################################################################
export SIMITAR_TEST_CTD_XML=${SIMITAR_TEST_DATA_DIR}'test-trace.xml'

###############################################################################
# Test copy of XML CTD default file 
###############################################################################
export SIMITAR_TEST_COPY_CTD_XML=${SIMITAR_TEST_DATA_DIR}'copy-test-trace.xml'

###############################################################################
# Test copy of XML CTD default file 
###############################################################################
export SIMITAR_TEST_COPY2_CTD_XML=${SIMITAR_TEST_DATA_DIR}'copy2-test-trace.xml'

###############################################################################
# Interarrival times following exponential distribution
###############################################################################
export SIMITAR_TEST_EXPONENTIAL_TIMES=${SIMITAR_TEST_DATA_DIR}'exp_interarrival_times.txt'

###############################################################################
# Interarrival times following a uniform distribution
###############################################################################
export SIMITAR_TEST_UNIFORM_TIMES=${SIMITAR_TEST_DATA_DIR}'rand_interarrival_times.txt'

###############################################################################
# Changed IPs and MACs Compact Trace Descriptor XML
###############################################################################
export SIMITAR_TEST_CTD_XML_IPMAC=${SIMITAR_TEST_DATA_DIR}'changed-ips-macs-trace.xml'
