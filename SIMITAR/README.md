# SIMITAR: SniffIng ModellIng and TrAffic geneRation
<p align="center">
	<img src="https://github.com/AndersonPaschoalon/ProjetoMestrado/blob/master/Docs/Figures/large.jpg" width="200" title="This is a Scimitar, not a Simitar :P">
</p>

## 1. Introdution

SIMITAR stands for SIMITAR: SnIffing, ModellIng and TrAffic geneRation. SIMITAR is a tool for creating synthetic and realist network traffic. It uses actual netowork traffic (live captures or pcap files) for creating a flow-oriented traffic model. This model is used for creating network traffic, and is provided as parameter for the traffic generator. It is self-configurated because you dont have to care about adjusting stochastic parameters such as exponenetial rates, protocol, ports, or traffic rates as input parameters. It is all contained inside te traffic model created.

<p align="center">
	<img src="https://github.com/AndersonPaschoalon/ProjetoMestrado/blob/master/SIMITAR/data/misc/digram-project-cycle.png" width="400" >
</p>

The traffic generator is not attached to a especific technology. It has a flow scheduler, which creates a thread for each flow. As traffic generator engine we can use from applications to low-level C/C++ lybraries. Currently we have extended it to [Libtins](http://libtins.github.io/)(C++ packet frafter library) and [Iperf](https://iperf.fr/).  

<p align="center">
	<img src="https://github.com/AndersonPaschoalon/ProjetoMestrado/blob/master/SIMITAR/data/misc/arch1.svg" width="400" >
</p>

## 2. Installation Guide

The steps below, in this order, install everything SIMITAR needs on a
fresh Ubuntu or Debian host (tested on Ubuntu 24.04 and Linux Mint 22).

**Step 1 — Clone the repository** and go to the SIMITAR root directory:
```bash
git clone https://github.com/AndersonPaschoalon/Simitar
cd Simitar/SIMITAR/
```

**Step 2 — Install the system packages** listed in `apt-packages.txt`,
one per line: the compiler and CMake, Armadillo and SQLite (required),
libtins, Iperf 2 and D-ITG (optional, one per engine of the generator),
tclap, and tshark (used by the sniffer):
```bash
sudo apt-get update
xargs -a apt-packages.txt sudo apt-get install -y
```
The package `iperf` is Iperf 2; Iperf 3 (`iperf3`) has other options and
is not supported. The package `d-itg` provides `ITGSend` and `ITGRecv`.

**Step 3 — Install uv**, which manages the Python environment of the
sniffer, if it is not installed yet (see the
[uv documentation](https://docs.astral.sh/uv/getting-started/installation/)):
```bash
curl -LsSf https://astral.sh/uv/install.sh | sh
```

**Step 4 — Build the C++ components** with CMake. The executables are
placed at `build/bin/`:
```bash
cmake -S . -B build
cmake --build build -j
```
The header-only dependencies need no installation: plog and rapidxml are
versioned in `third_party/`, and tclap comes from the system package or
is downloaded by CMake. SQLite and Armadillo are required: without them,
the configuration stops. The dependencies of the generator engines are
optional: libtins (`tins` engine), Iperf 2.0.9 or later (`iperf`), and
D-ITG (`ditg`). When one is missing, CMake prints a warning and builds
SIMITAR without that engine; the summary of the configuration lists the
engines built, and so does `simitar-gen --help`. Install the package and
run `cmake` again to add the engine.

**Step 5 — Load the workspace variables.** The script may be sourced from
any directory, and it also puts `build/bin/` in the `PATH`; the
applications and the tests read the paths of the workspace from it:
```bash
source data/config/simitar-workspace-config.sh
```

**Step 6 — Check the installation** with the unit tests, and create the
environment of the sniffer (`uv run` creates it on its first execution,
with Python 3.10 to 3.13: PyShark does not run on 3.14 or later):
```bash
unity-tests
uv run sniffer/sniffer-cli.py --help
```

**Checking a clean installation.** `tests/docker/Dockerfile` follows the
steps above on a fresh Ubuntu 24.04, from a branch cloned from GitHub,
and `tests/docker/engines-check.sh` then runs the analyzer, the three
engines, and the sniffer on the loopback interface of the container:
```bash
cd tests/docker
docker build -t simitar-check --build-arg BRANCH=master .
docker run --rm --cap-add NET_ADMIN --cap-add NET_RAW simitar-check \
    bash tests/docker/engines-check.sh
```

**Privileges.** The `tins` engine sends raw frames, which requires root
(`sudo -E env PATH=$PATH simitar-gen ...`) or, on the loopback interface,
a user and network namespace (`unshare -rn`). The `iperf` and `ditg`
engines need the generator running in server mode on the destination
host (`--mode server`), which starts `iperf -s` or `ITGRecv`.

| component      | executable                                                   |
|----------------|--------------------------------------------------------------|
| Sniffer        | `uv run sniffer/sniffer-cli.py`                              |
| Trace Analyzer | `build/bin/trace-analyzer`                                   |
| Traffic Generator | `build/bin/simitar-gen`                                   |
| Tests          | `build/bin/unity-tests`, `build/bin/integration-tests`       |

## 3. Components and apps

SIMITAR is composed of 4 components:

- Sniffer (`sniffer/sniffer-cli.py`) : Capture data from the pcap files or live captures.
- Database (`data/db/trace.db`): local database for the capture traces.
- Trace Analyzer (`build/bin/trace-analyzer`):  creates the XML file (Compact Trace Descriptor) used by simitar-gen to create a synthetic traffic. The files are placed at the directory `/data/xml/`. Some pre-generated Compact Trace Descriptor files are already placed there. 
- Traffic Generator (`build/bin/simitar-gen`): creates the sysnthetic traffic. A component diagram of the wole project is placed in the image below.

<p align="center">
	<img src="https://github.com/AndersonPaschoalon/ProjetoMestrado/blob/master/SIMITAR/data/misc/architecture-diagram.png" width="400" >
</p>

## 4. Basic Execution

Before executing any command, you must load the enviroment variables:
```bash
source data/config/simitar-workspace-config.sh
```
Sniffer works collecting information about an input traffic such as a pcap file
or a live traffic, and stores it in a sqlite3 database. It can be executed on
the directory `sniffer/`. Eg.:
```bash
uv run sniffer-cli.py new "intrig-traffic" live eth0 --timeout 15
```
This command will start and store a new capture trace on the local database. This capture will least for 15 seconds.  Ather this execution, use this command to show the capture information on the database:
```bash
uv run sniffer-cli.py list
```
Trace Analyzer creates a compact trace descriptor in XML file using a saved 
in the database. It salves the xml on the directory `data/xml/`. It can be 
executed on the directory `trace-analyzer/`. Eg.:
```bash
trace-analyzer --trace "intrig-traffic"
```
The name passed in the `--trace` option must be the same as the one stored in the local database. Many others options are available(you may check tem typing `--help`) but none is mandatory. They may be used to control the parameters on the modelling process. After the execution, you may type on the root directory this command do check if the compact traffic trace was created:
```bash
ls data/xml/* |grep "intrig-traffic"
```
It must show two files:  `intrig-traffic.sec.xml` and `intrig-traffic.ms.xml`. The first was parameterized using a time-scale of seconds, and the second of milliseconds. Some tools, like D-ITG use milliseconds as parameter input for its stochastic models.
The traffic generator simitar-gen is able to create traffic based on the model
created by the traffic generator. It can be executed on the directory 
simitar-gen/. To generate and receive the traffic, execute:
```bash
sudo -E env PATH=$PATH simitar-gen --tool iperf --mode client --ether eth0 --xml ../data/xml/intrig-traffic.sec.xml --dst-ip 10.0.0.2
sudo -E env PATH=$PATH simitar-gen --tool tins --mode client --ether eth0 --xml ../data/xml/intrig-traffic.sec.xml
sudo -E env PATH=$PATH simitar-gen --tool iperf --mode server --ether eth0 --xml ../data/xml/intrig-traffic.sec.xml
```
Iperf and D-ITG  require the use of a client and a server, since it creates a 
connection before sending any packets. Others tools like tins, require
just the operation as a client, since since it crafts packets "on the wire". It is important the use of the `-E` option on `sudo` to export the enviroment variables.


## 5. Demos

### 5.1. 5 minutes (or less) demo (if you already have everything installed)

Open two terminals (we recomend [terminator](https://gnometerminator.blogspot.com/p/introduction.html)). First, lets try `iperf` as packet generator engine. At SIMITAR root directory:
```bash
source data/config/simitar-workspace-config.sh
sudo -E ./build/bin/simitar-gen --tool iperf --mode server --ether lo  --xml data/xml/skype.sec.xml
```
Than, on another terminal, execute:
```bash
source data/config/simitar-workspace-config.sh
sudo -E ./build/bin/simitar-gen --tool iperf --mode client --ether lo  --xml data/xml/skype.sec.xml --dst-ip 127.0.0.1
```
To test Libtins as packet generator engine, just execute:
```bash
source data/config/simitar-workspace-config.sh
sudo -E ./build/bin/simitar-gen --tool tins --mode client --ether lo  --xml data/xml/skype.sec.xml --dst-ip 127.0.0.1
```

### 5.2. OpenDayLight Topology Demo


For running this demo, you must have installed the following tools installed:
- Wireshark
- Mininet
- OpenDayLight (distribution-karaf-0.4.0-Beryllium)
- SIMITAR
We also recoment a XML visualizer, such as XML Tree Editor.

#### 5.2.1. Installing  and running OpenDayLight (Beryllium)

First, we procedute with the follow commans on the terminal
```bash
apt-get update
apt-get install maven git unzip
```
Than, you cd to the directory you want to install OpenDayLight, and execute:
```bash
wget https://nexus.opendaylight.org/content/groups/public/org/opendaylight/integration/distribution-karaf/0.4.0-Beryllium/distribution-karaf-0.4.0-Beryllium.zip
unzip distribution-karaf-0.4.0-Beryllium.zip
export JAVA_HOME=/usr/lib/jvm/java-1.8.0-openjdk-amd64
```
To run OpenDaylight, execute:
```bash
cd distribution-karaf-0.4.0-Beryllium.zip
./bin/karaf
```
On the OpenDayLight terminal, execute
```command
opendaylight-user@root> feature:install odl-restconf odl-l2switch-switch odl-mdsal-apidocs odl-dlux-core
opendaylight-user@root> feature:install odl-dlux-all odl-openflowplugin-flow-services-ui
opendaylight-user@root> feature:install  odl-dlux-core odl-dlux-node odl-dlux-yangui odl-dlux-yangvisualizer
```
You may access the web interface of OpenDayLight using this link and login/passorwds on your browser:
```command
http://localhost:8181/index.html
login: admin
password: admin
```

#### 5.2.2 Running and visualizing our Mininet topology:

From SIMITAR root directory, run: 
```bash
cd Tests/SimulationMininet/
```
First of all, clean up mininet:
```bash
sudo mn -c
```
We first will build the simpler topology:
```bash
sudo ./simple-topo-test.py
```
From Mininet terminal, you have to tell OpenDayLight where are all switches:
```bash
mininet> pingall
```
<p align="center">
	<img src="https://github.com/AndersonPaschoalon/ProjetoMestrado/blob/master/SIMITAR/data/misc/Screenshot1.png" width="700" >
</p>

#### 5.2.3 Finally, SIMITAR

In the screenshot below you will see the topology we just build. To open a terminal for the host h1, type on mininet console:
```bash
mininet> xterm h1 
```
On the h1 terminal, open Wireshark:
```bash
wireshark &
```
and start scanning the interface `h1-eth0`. To run SIMITAR, execute:
```
source data/config/simitar-workspace-config.sh
 ./build/bin/simitar-gen --tool tins --mode client --ether h1-eth0 --xml ./data/xml/skype.sec.xml
```
If you go to the Wireshark window you just oppened, you will the the packets being generated, and how the bandwidth looks like over the time. Simitar will stop its execution once the whole traffic descripted by `skype.sec.xml` is executed. 

<p align="center">
	<img src="https://github.com/AndersonPaschoalon/ProjetoMestrado/blob/master/SIMITAR/data/misc/Screenshot2.png" width="700" >
</p>
<p align="center">
	<img src="https://github.com/AndersonPaschoalon/ProjetoMestrado/blob/master/SIMITAR/data/misc/Screenshot3.png" width="700" >
</p>

Since the implementation of Libtins, specified by the option `--tool tins` works as a packet injector, there is no need for the use of a server-size instantiation of SIMITAR. But if you choose iperf as traffic generator tool, you will need it. This time we will build a funnier topology:
```command
# @ Tests/SimulationMininet/
$ sudo mn -c
$ sudo ./simple-topo-test.py
# @ mininet terminal. IF it fails the first time, just try again
mininet> pingall
```
On the OpenDayLight session you oppened on your favourite bronwnser, reload the page. You will find something like this:

<p align="center">
	<img src="https://github.com/AndersonPaschoalon/ProjetoMestrado/blob/master/SIMITAR/data/misc/Screenshot4.png" width="700" >
</p>

Much cooler.

Now, on the mininet terminal, execute: 
```bash
mininet> xterm h1
mininet> xterm h8
```
Run wireshark on both, and go to SIMITAR directory on both was well.  On the h8 terminal, run the server first:
```bash
# xterm h8
source data/config/simitar-workspace-config.sh
 ./build/bin/simitar-gen --tool tins --mode server --ether h1-eth0 --xml ./data/xml/skype.sec.xml 
```

Iperf need to know the IP addr of the destination, to stablishes contact. Try both commans below (in two different runs). In the first, you will just pass a single Ip address of destinations. For the second, to run properly, you will need to execute the server-side command of simitar on all hosts, from 2 to 8. The argument is a CSV file, in the format <IPAddr>,MACAddr. For iperf, there is no need for the MAC address. The MACs on the file `data/csv/ip-addrs-list1.csv` are not actually used.  
```bash
# xterm h1
source data/config/simitar-workspace-config.sh
 ./build/bin/simitar-gen --tool iperf --mode client --ether h1-eth0 --xml ./data/xml/skype.sec.xml  --dst-ip 10.0.08
```
```bash
# xterm h1
source data/config/simitar-workspace-config.sh
 ./build/bin/simitar-gen --tool iperf --mode client --ether h1-eth0 --xml ./data/xml/skype.sec.xml  --dst-list-ip ./data/csv/ip-addrs-list1.csv
```

## 6. Directories and files

- `CMakeLists.txt`: the build of the C++ components (and the version number).
- `apt-packages.txt`: the system packages, one per line.
- `pyproject.toml` and `uv.lock`: the Python environment of the sniffer.
- `build/`: the CMake build folder (not versioned); executables in `build/bin/`.
- `data/`
	* `config/`: the workspace variables (`simitar-workspace-config.sh`).
	* `csv/`: CSV files of IP/MAC addresses.
	* `db/`: the trace database, `trace.db`.
	* `log/`: the log files of the components.
	* `test/`: files used by the unit and integration tests.
	* `xml/`: the Compact Trace Descriptors.
- `third_party/`: the sources of plog and rapidxml, one folder per library
  and version, with their licenses (see `third_party/README.md`).
- `libsimitar/`: the SIMITAR library, organized in namespaces:
	* `core/` (`simitar::core`): the Compact Trace Descriptor and the
	  analysis of a trace into flows and "on"/"off" periods;
	* `statistics/` (`simitar::statistics`): the stochastic models, their
	  registry and distribution families, their fitting (`ModelFitter`),
	  and the sampler used by the generator;
	* `flows/` (`simitar::flows`): the traffic generator engines (Dummy,
	  Iperf, D-ITG, libtins) and their factory;
	* `db/` (`simitar::db`): the trace database;
	* `utils/` (`simitar::utils`): helper functions, list helpers, logging,
	  timers and the workspace settings.
- `pcaps/`: pcap files.
- `simitar-gen/`: the traffic generator application.
- `sniffer/`: the sniffer component (Python).
- `tests/`: the unit (`unity/`) and integration (`integration/`) tests,
  and the check of a clean installation in a container (`docker/`).
- `trace-analyzer/`: the Trace Analyzer application.

## 7. COMPACT TRACE DESCRIPTOR VERSION 2 - CDTv2
 
The CDTv2 is a newer version of the Original compact trace descriptor. It preserves most of the original XML structure, but all XML tags, XML properties, network protocols, stochastic models and math definitions all to a single character. The conversion tables from the original ones to CDTv2 format are presented donwn below:

### Tag and Properties table for Flow Object

| Tag                 | v2  | Property      | v2 |	
|---------------------|:---:|:-------------:|:--:|
| flow                | F   |               |    |
|                     |     | flow_id       | id |
|                     |     | start_delay   | s  |
|                     |     | duration	    | d  |
|                     |     | ds_byte       | b* |
|                     |     | n_kbytes	    | k  |
|                     |     | n_packets	    | n  |
| link_layer          | L   |               |    |
|                     |     | mac_src       | s  |
|                     |     | mac_dst       | d  |
| network_layer       | N   |               |    |
|                     |     | src_ip        | s  |
|                     |     | dst_ip        | d  |
|                     |     | ttl           | t  |
| transport_layer     | T   |               |	 |
|                     |     | dst_port      | s  |
|                     |     | src_port      | d  |
|                     |     | association_id| i  |
|                     |     | max_streams   | m  |
| application_layer   | A   |               |    | 
| inter_packet_times  | I   |               |    | 
| stochastic_model    | M   |               |    | 
|                     |     | name          | n  |
|                     |     | aic           | a  |
|                     |     | bic           | b  |
|                     |     | param1        | p  |
|                     |     | param2        | q  |
| session_times       | S   |               |    | 
|                     |     | on_times	    | o  |
|                     |     | off_times	    | f  |
|                     |     | n_packets	    | n  |
|                     |     | n_bytes       | b  |
| packet_sizes        | P   |               |    | 
|                     |     | n_packets	    | p  |
|                     |     | n_kbytes	    | k  |
| ps_mode1            | Q   |               |    | 
|                     |     | n_packets	    | p  |
|                     |     | n_kbytes      | k  |
| stochastic_model    | M   |               |    | 
|                     |     | name          | n  |
|                     |     | aic           | a  |
|                     |     | bic           | b  |
|                     |     | param1        | p  |
|                     |     | param2        | q  |
| ps_mode2            | R   |               |    | 
|                     |     | n_packets	    | p  |
|                     |     | n_kbytes	    | k  |
| stochastic_model    | M   |               |    | 
|                     |     | name          | n  |
|                     |     | aic           | a  |
|                     |     | bic           | b  |
|                     |     | param1        | p  |
|                     |     | param2        | q  |
--
(*) deprecated


### Tag and Properties table for Trace Object

Since the Trace object occours only one time it has a more verbose representation, but with few changes:

```xml
<trace info_tracename="" info_captureDate="" info_commentaries="" n_flows="">
```

| Tag                 | v2    | Property           | v2            |	
|---------------------|:-----:|:------------------:|:-------------:|
| trace               | TRACE |                    |               |
|                     |       | info\_tracename    | trace\_name   |
|                     |       | info\_captureDate  | capture\_date |
|                     |       | info_commentaries  | comment       |
|                     |       | n\_flows           | n\_flows      |


### Protocol Conversion Table
 
|                 | Protocol | v2 String | Name                          |
|-----------------|:--------:|:---------:|:-----------------------------:|
| **-**           | NULL     | 0         | No Valid Protocol             |
| **Link**        | ETHERNET | @         | Ethernet protocol             |
| **Network**     | IPV4     | 4         | IPv4 network protocol         |
|                 | IPV6     | 6         | IPv6 network protocol         | 
|                 | ARP      | 1         | ARP protocol                  |
|                 | ICMP     | 5         | ICMP network protocol         |
|                 | ICMPV6   | 7         | ICMPv6 network protocol       |
| **Transport**   | TCP      | T         | TCP transport protocol        |
|                 | UDP      | U         | UDP transport protocol        | 
|                 | DCCP     | D         | DCCP protocol                 |
|                 | GRE      | G         | GRE protocol                  |
|                 | SCTP     | S         | SCTP protocol                 |
| **Application** | HTTP     | h         | HTTP application protocol     |
|                 | HTTPS    | i         | HTTPS application protocol    |
|                 | SNMP     | n         | SNMP application protocol     |
|                 | SMTP     | m         | SMTP application protocol     |
|                 | FTP      | f         | FTP application protocol      |
|                 | BGP      | b         | BGP protocol                  |
|                 | DHCP     | d         | DHCP application protocol     |
|                 | DNS      | e         | DNS application protocol      |
|                 | SSH      | s         | SSH application protocol      |
|                 | Telnet   | t         | Telnet application protocol   |
|                 | TACACS   | c         | TACACS application protocol   |

### Stochastic Model Conversion Name

| Model Name        | v2 String   |
|-------------------|:-----------:|
| weibull           | w           | 
| pareto-lr         | p           | 
| pareto-ml         | q           | 
| exponential-me    | e           | 
| exponential-lr*   | f           | 
| normal            | n           | 
| constant          | c           | 
| cauchy            | h           | 
--
(*) deprecated

### Math

| Math Representation  | v1 String  | v2 String | 
|----------------------|:----------:|:----------|
| Infinite             | inf        | i         | 
| Not a Number         | NaN        | n         | 


### TinyFlows

The idea behide this new object is that flow with few packets may be reprsented with a much simpler model, without significative loose on quality representation of the overhaul model. Support for this object is yet to be done on CDTv2.

```xml
<Y l="" n="" d="" s="" t="" h="" n="" m="" p="" q="" />
```	

| Tag                 | v2  | Property                     | v2 |	
|---------------------|:---:|:----------------------------:|:--:|
| Tiny Flow           | Y   |                              |    |
|                     |     | protocol link layer          | l  |
|                     |     | protocol network layer       | n  |
|                     |     | network address destination  | d  |
|                     |     | network address source       | s  |
|                     |     | protocol transport           | t  |
|                     |     | throughput                   | h  |
|                     |     | number of packets mode 1     | m1 |
|                     |     | number of packets mode 2     | m2 |
|                     |     | avarage packet size mode 1   | p  |
|                     |     | avarage packet size mode 2   | q  |


 





