# SIMITAR release notes

## Version [v0.5.0.0](https://github.com/AndersonPaschoalon/Simitar/releases/tag/v0.5.0.0) — *Eulemur sanfordi*

#### Summary

The closing refactoring of SIMITAR. The project builds again on a current
Linux host, with CMake for the C++ components, uv for the sniffer, and the
system packages listed in `SIMITAR/apt-packages.txt`. The trace analyzer
no longer crashes on large traces, and the libtins engine of the
generator, for the first time, draws its inter-packet times and packet
sizes from the models the analyzer selects. The fits by linear
regression, distorted since 2017, are fixed and exact, and the analyzer
has six new candidate models. The Iperf and D-ITG engines follow the
"on" periods of the descriptor. The library is organized in namespaces,
with a uniform code style, and the repository no longer versions build
outputs. A container built from the installation guide
(`SIMITAR/tests/docker/`) checks the installation and runs every
component on a clean host. The
decisions and measurements are in
`Docs/technical-report/TechnicalReport.md`; the release names are in
`Docs/Releases.md`. Known issues: with heavy-tailed fits whose shape is
below one, an "on" period sends fewer packets than captured unless it may
extend practically forever (`--flow-termination-criteria`); on `lgw10s`
the generator sends 95.1% of the packets; only the D-ITG engine reads
the `.ms.xml` descriptors correctly, so the other engines must use the
`.sec.xml` ones. The release has not been tagged yet. Earlier
releases are listed on the GitHub releases page.

#### Major changes

- None.

#### Minor changes

- **Build with CMake.** `SIMITAR/CMakeLists.txt` replaces `build.py`, the
  Makefiles, `data/config/dependences-install.sh` and the links of `bin/`:
  `cmake -S . -B build && cmake --build build -j`, with the executables in
  `build/bin/`. The system packages are listed in `apt-packages.txt`
  (`xargs -a apt-packages.txt sudo apt-get install -y`). plog and
  rapidxml are versioned as sources in `SIMITAR/third_party/`, one folder
  per library and version (see its `README.md`); tclap comes from the
  system or from `FetchContent`. The `deps/` folder of tarballs is gone.
  The dependencies of the engines (libtins, Iperf 2 >= 2.0.9, D-ITG) are
  optional: when one is missing, CMake warns and builds SIMITAR without
  that engine, and `simitar-gen --tool` refuses it with the package to
  install.
- **Version in one place.** `project(VERSION 0.5.0.0)` and the version
  name in `CMakeLists.txt` generate `utils/Version.h`; the workspace
  script no longer exports `SIMITAR_VERSION_TAG` and
  `SIMITAR_VERSION_NAME`.
- **Workspace script.** `data/config/simitar-workspace-config.sh` derives
  the workspace from its own location, so it can be sourced from any
  directory, and adds `build/bin/` to the `PATH`. It no longer exports the
  stale dependency lists.
- **Python with uv.** `SIMITAR/pyproject.toml` and `uv.lock` manage the
  sniffer: `uv run sniffer/sniffer-cli.py`. It requires Python 3.10 to
  3.13 (PyShark 0.6 does not run on 3.14), and asks for root privilege
  only for live captures.
- **Namespaces.** The library is split into `core/` (`simitar::core`),
  `statistics/` (`simitar::statistics`: the stochastic models, their
  fitting in the new class `ModelFitter`, and the sampler), `flows/`
  (`simitar::flows`), `db/` (`simitar::db`) and `utils/`
  (`simitar::utils`); includes name the folder, e.g.
  `"core/NetworkTrace.h"`.
- **Code style.** Every class with logic is split into header and source
  file, members are private unless another class uses them (53 became
  private), every member access names `this->`, and every public
  declaration has a Doxygen comment.
- **Iperf and D-ITG engines follow the "on" periods.** Each call of
  `ITGSend` or `iperf` sends the packets of one "on" period within its
  duration, extended by the limit k of `--flow-termination-criteria`;
  D-ITG takes its seed from `--seed`, its options by distribution family
  (gamma and exponential added), and the mean payload of the period as
  packet size; the server restarts `ITGRecv` when it aborts.
- **libtins engine driven by the models.** In each "on" period, the
  engine draws the interval of each packet from the selected inter-packet
  model and its size from the packet-size models, waits with `select()`
  followed by polling of a monotonic clock, shifts the window by its own
  delays, and stops at the end of the window, logging the packets sent
  against the packets expected. It used to send the packets of the whole
  flow at once, in every period, with a fixed size.
- **`simitar-gen -c/--flow-termination-criteria timeout|compromise|packet-count`
  and `-k/--max-window-extension <k>`.** What ends an "on" period when the
  drawn intervals do not fit in it, as a limit on how far the period may
  extend: `timeout` (default) keeps the captured duration (k = 1) and drops
  the packets left; `compromise` lets the period last up to k times its
  captured duration (default k = 2); `packet-count` keeps every captured
  packet, however long it takes.
- **Linear regression in closed form.** The four models fitted by linear
  regression (Weibull, Exponential LR, Pareto LR, Cauchy) share one exact
  least-squares fit, `linearRegression`, and are each described by their
  linearization (`LinearizedModel`); the gradient descent (fixed step, 1500
  iterations, no convergence test) is gone, and the analysis is about 40%
  faster. The descriptors in `data/xml/` were not regenerated.
- **New candidate models.** Weighted least-squares variants of the four
  regression fits (`weibull-wls`, `exponential-wls`, `pareto-wls`,
  `cauchy-wls`), with median ranks and inverse-variance weights, and the
  `lognormal` and `gamma` models, fitted by maximum likelihood. On
  `lgw10s`, the lognormal, `cauchy-wls`, and the gamma become the selected
  model of 88 of the 108 fitted flows, and the generator sends 95.1% of
  the captured packets, against 92.0% with the former candidates. The
  generators read the new labels; older descriptors remain valid.
- **`simitar-gen -s/--seed <n>`.** Each flow derives its own seed from
  it, so a run can be repeated; without it, the seed comes from the
  operating system and is logged.
- **CTD format v1 by default.** The compact format (v2) is now the CMake
  option `-DSIMITAR_CDT_V2=ON`, off by default, so that the descriptors of
  `data/xml/` can be read again.

#### Features

- The packet-size models are sorted by the chosen criterion (AIC or
  BIC), as the inter-packet models already were.
- New classes `statistics::StochasticSampler` and `utils::PreciseTimer`; the
  dummy engine also waits with `PreciseTimer`.
- `statistics/StochasticModels.h` and `statistics/DistributionFamilies.h`:
  one `DistributionFamily` per distribution
  (density and draw) and a registry with one row per model, which replace
  the chains of conditionals on the model in `StochasticModelFit`,
  `StochasticSampler`, `ModelFitter` and `DitgFlow`. Draws are unchanged
  for a given seed.
- `SIMITAR/tests/docker/`: a `Dockerfile` that follows the installation
  guide on a clean Ubuntu 24.04, and `engines-check.sh`, which runs the
  analyzer, the three engines under the three termination criteria, and
  the round trip through the sniffer, on the loopback interface of the
  container.
- `Docs/technical-report/TechnicalReport.md`: the technical report of this
  refactoring. `Docs/Releases.md`: the releases and their lemurs.

#### Fixes

- The Cauchy fit never converged in the C++ code: the lower clamp of its
  CDF, `almost_zero`, was written `000001`, an octal literal equal to 1.
  It is now `0.000001`, and the unit test "All fitting" passes. The
  thesis results, computed by the Octave prototype, are not affected.
- The four fits by linear regression paired the samples, in time order,
  with their empirical CDF, which is sorted: the samples are now sorted
  first, as in the Octave prototype. Their Weibull fits were far too
  heavy-tailed; on `lgw10s`, the generator sends 92.0% of the packets
  instead of 82.9%. The thesis results are not affected.
- The trace analyzer aborted with `buffer overflow detected` on large
  traces (for instance `lgw10s`): `NetworkTrace::writeToFile` formatted
  values into fixed-size buffers. It now sizes every string and allocates
  it in the XML document.
- The trace analyzer aborted with `stack smashing detected` on flows with
  more than about 90 on/off periods: `calcOnOff` filled a fixed buffer for
  a debug message that was no longer printed.
- The workspace paths were limited to 120 characters; they are now
  `std::string`.
- The linear-regression Pareto model was written as `pareto-lt` in one
  path; it is `pareto-lr`.
- The v2 label `trace_name` had a trailing space; the reader now stops
  with a clear message when the file does not match its format.
- `~NetworkFlow` no longer calls `clear()` on lists that were never
  allocated.
- The libtins engine no longer opens unused layer-3 sockets, which failed
  for IPv6 over UDP, and its frames have the drawn size (libtins padded
  small frames, which made them 18 bytes short).
- The dummy engine's polling mode read an uninitialized start time.
- D-ITG engine: `-t` was the duration of the whole flow, 1000 times too
  large with the `.ms.xml` descriptors; the Weibull shape and scale were
  swapped (`ITGSend -W` takes the scale first, contrary to its help);
  `-C` received an inter-departure time instead of a rate; `-c` received
  the first parameter of the packet-size model (a rate, for
  `exponential-me`); flows of a single packet read past the end of their
  list of models.
- Iperf engine: `--num` received a number of packets but counts bytes;
  `--bind` used the captured source address and the destination port;
  `--ttl`, which applies only to multicast, and a repeated `--nodelay`
  were removed; the packet rate is given only to UDP flows. Iperf 2.1.9
  refused the TCP commands (its 128 KB default write exceeded one second
  of a slow flow) or sent no data (writes below 92 bytes): TCP flows now
  write the mean payload, at least 92 bytes.
- The analyzer read the arrival times of the database as single-precision
  floats (`std::stof`), with a resolution of about 30 µs at 350 s, which
  quantized the inter-packet times of long traces; they are now read in
  double precision. No selected model of the traces of the repository
  changes.
- `ModelFitter::logLikehood` returned +∞ for a model of unknown family,
  which gives it an AIC and a BIC of −∞, the best; it returns −∞.
- `StochasticModelFit::print` printed the first parameter twice.
- Methods declared but never defined are implemented, with unit tests:
  `NetworkTrace::getInfoCaptureInterface`/`setInfoCaptureInterface`,
  `NetworkTrace::getDstIpMac` (now with `std::string` outputs),
  `utils::strLog`, `utils::printLog`, `utils::isEquals`, and the template
  `utils::list2str` (whose output string was passed by value).
- The sniffer read no packet under Python 3.14 or later, which uv chooses
  on a clean host; `requires-python` is now below 3.14.
- The sniffer printed its help and exited with status 0 on any error,
  and a failed or empty capture left in the database a trace without
  packets, on which the analyzer aborts. Errors now exit with a nonzero
  status, a missing pcap file is reported, and such traces are removed.
- The libtins engine aborted on descriptors with empty IP addresses
  (`Tins::invalid_address`); it now uses the unspecified address, with a
  warning.
- The fixture of the unit test "Read and Write to the XML" had an
  attribute the descriptor no longer writes.
- `popen2` checks the result of `pipe()`.
- Build outputs, Python caches, IDE metadata and LaTeX intermediates are
  no longer versioned (history not rewritten).

----

## Template for new entries

The rules of this file (version numbers, sections, layout) are in the
release notes style of our projects. A new version copies the template
below to the top of the file.

```markdown
## Version [vX.Y.Z.W](link-to-the-tag)

#### Summary

One short paragraph: what this release is about. Known issues, if any.

#### Major changes

- Changes listed here increment X.
- From v1 on: changes that break the API or the behavior.
- The v1 milestone: the release that sets the API and the behavior in
  stone ("this is already a stable application"). It moves the version
  from v0.* to v1.

#### Minor changes

- Changes listed here increment Y.
- Business-level changes that required internal refactoring.
- New API parameters that keep backward compatibility.
- Any API change before v1: in a v0.* version, an API change increments
  Y, not X.

#### Features

- Changes listed here increment Z.
- New functionality or improvements that require no refactoring.

#### Fixes

- Changes listed here increment W.
- No new feature, behavior or business logic: only fixes to something
  that is broken, or might break. A fix may still require refactoring.
```

A section with no changes keeps its heading and lists `None.`. The newest
version is always at the top, previous entries are never removed, and
entries are separated by `----`.
