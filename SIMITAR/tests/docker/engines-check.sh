#!/bin/bash
# Runs every component on the loopback interface of the container built by
# tests/docker/Dockerfile (which needs --cap-add NET_ADMIN --cap-add NET_RAW):
# the analyzer, the tins, iperf and ditg engines under the three
# termination criteria, and the round trip of the tins capture through the
# sniffer and the analyzer. It prints, for each run, the data packets sent
# to the server; the Iperf counts leave out its end-of-test datagrams.
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/../.."
source data/config/simitar-workspace-config.sh
OUT=$(mktemp -d)
chmod 777 "$OUT" # dumpcap runs as root
TRACE=http-chunked-gzip

capture_start() { sudo dumpcap -q -i lo -w "$OUT/$1.pcap" -f "$2" 2>/dev/null & CAP=$!; sleep 2; }
capture_stop() { sleep 2; sudo kill -INT $CAP; wait $CAP 2>/dev/null; sudo chmod a+r "$OUT/$1.pcap"; }
server_stop() {
	kill $SRV 2>/dev/null; wait $SRV 2>/dev/null
	pkill -x iperf; pkill -x ITGRecv
	while pgrep -x iperf > /dev/null || pgrep -x ITGRecv > /dev/null; do sleep 0.2; done
	sleep 1
}
# data packets sent to the Iperf server port $2
count() {
	local tcp udp
	tcp=$(tshark -r "$OUT/$1.pcap" -Y "tcp.len > 0 && tcp.dstport == $2" 2>/dev/null | wc -l)
	# Iperf marks its end-of-test datagrams with a negative sequence number
	udp=$(tshark -r "$OUT/$1.pcap" -Y "udp.dstport == $2" -T fields -e data.data 2>/dev/null \
		| awk 'substr($1, 1, 1) !~ /[89a-f]/' | wc -l)
	echo "tcp=$tcp udp=$udp"
}

echo "== analyzer"
trace-analyzer -t $TRACE > "$OUT/analyzer.log" 2>&1; echo "exit=$?"
for XML in data/xml/$TRACE.sec.xml data/xml/arboc.sec.xml; do
	NAME=$(basename "$XML" .sec.xml)
	for CRIT in timeout compromise packet-count; do
		RUN=tins-$NAME-$CRIT
		capture_start $RUN ""
		timeout 300 sudo -E env PATH="$PATH" simitar-gen --tool tins --mode client --ether lo \
			--xml "$XML" --seed 7 -c $CRIT > "$OUT/$RUN.log" 2>&1
		E=$?; capture_stop $RUN
		echo "$RUN exit=$E packets=$(tshark -r "$OUT/$RUN.pcap" 2>/dev/null | wc -l)"
		for TOOL in iperf ditg; do
			RUN=$TOOL-$NAME-$CRIT
			simitar-gen --tool $TOOL --mode server --ether lo --xml "$XML" > "$OUT/$RUN.server.log" 2>&1 & SRV=$!
			# D-ITG signals on port 9000 and sends each flow to its captured port
			[ $TOOL = ditg ] && FILTER="not port 9000" || FILTER=
			capture_start $RUN "$FILTER"
			timeout 300 simitar-gen --tool $TOOL --mode client --ether lo --xml "$XML" \
				--dst-ip 127.0.0.1 --seed 7 -c $CRIT > "$OUT/$RUN.log" 2>&1
			E=$?; capture_stop $RUN; server_stop
			if [ $TOOL = ditg ]; then
				C="tcp=$(tshark -r "$OUT/$RUN.pcap" -Y 'tcp.len > 0' 2>/dev/null | wc -l)"
				C="$C udp=$(tshark -r "$OUT/$RUN.pcap" -Y 'udp' 2>/dev/null | wc -l)"
			else
				C=$(count $RUN 5001)
			fi
			echo "$RUN exit=$E $C"
		done
	done
done

echo "== sniffer round trip"
cp "$OUT/tins-$TRACE-timeout.pcap" /tmp/roundtrip.pcap
uv run sniffer/sniffer-cli.py new roundtrip pcap /tmp/roundtrip.pcap > "$OUT/sniffer.log" 2>&1
echo "sniffer exit=$?"
trace-analyzer -t roundtrip > "$OUT/analyzer2.log" 2>&1; echo "analyzer exit=$?"
grep -o '<flow [^>]*n_packets="[0-9]*"' data/xml/roundtrip.sec.xml | grep -o 'n_packets="[0-9]*"'
echo "logs and captures in $OUT"
