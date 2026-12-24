<!--
Technical report of the 2026 closing refactoring of SIMITAR (v0.5.0.0),
written in Markdown for a later LaTeX pass, following the template of the
OpenLiTGen and Swing technical reports.

Citation convention: works are cited by their key in references.bib,
written as (`key`). Converting to LaTeX is a direct replace of each
(`key`) by \cite{key}. The References section lists every cited key with
the text we expect LaTeX to render for it.
-->

# Closing SIMITAR: repairing the modeling pipeline and driving the libtins generator with stochastic models

Anderson Agondi dos Santos Paschoalon

---

**Abstract** — SIMITAR is a flow-oriented traffic generator: a sniffer
stores the packets of a capture in a database, a trace analyzer fits
stochastic models to each flow and writes them to an XML file, the Compact
Trace Descriptor, and a generator recreates the traffic with one thread
per flow. Its last version dates from 2019; on a current Linux host it
did not build, its analyzer crashed on large traces, and its libtins
engine, the only one that crafts packets directly, ignored the models it
was given. This report describes the refactoring that closes the project.
We replaced the build with CMake and the Python setup with uv, fixed the
buffer overflows of the analyzer, organized the library into namespaces
with a uniform code style, repaired the Iperf and D-ITG engines, and
rewrote the libtins engine so that each "on" period draws its
inter-packet times and packet sizes from the fitted models, with a
reproducible seed and a timer that combines `select()` with polling. On a
10-second capture of 3351 flows, the generator runs every flow to the end.
We found two defects of the C++ analyzer that had distorted its fits
since 2017: the Cauchy fit never worked, because of an octal literal, and
the four fits by linear regression paired the samples, in time order, with
a sorted empirical CDF. With both fixed, the gradient descent of these
fits replaced by an exact least-squares solution, a weighted variant of
each fit, and two new candidate models, the lognormal and the gamma, the
generator sends 95.1% of the captured packets of that trace, against
82.9% before. The loss left comes from heavy-tailed fits, whose draws
exceed the "on" window; rather than overriding the models the criterion
selects, we expose this trade-off as one parameter, a limit on how far an
"on" period may extend beyond its captured duration. We also assess the
modeling of the "on" and "off" periods, which the code accommodates
without structural changes but which our traces cannot support
statistically.

**Keywords** — traffic generation, stochastic traffic models, libtins,
software maintenance, information criteria, ON/OFF model.

---

## 1 Introduction

SIMITAR (`paschoalon-masters-thesis`, `simitar`) generates synthetic
traffic that mimics a captured one, flow by flow. Its novelty, published
in (`aic-bic-inter-packet-models`), is the automated choice of the
inter-packet time model of each flow through information criteria (AIC
and BIC), among several candidate families fitted by different methods.
The project was the subject of a master's thesis and was then left as a
prototype, with two features never implemented: a libtins engine that
uses the fitted models, and a stochastic model of the "on" and "off"
periods of each flow.

Since then, two successors took over parts of its goals: OpenLiTGen, an
implementation of the hierarchical LiTGen model
(`litgen-lightweight-traffic-generator`), and a GAN-based generator. Before
archiving SIMITAR, we wanted it in a state that anyone can build, run, and
read, and in which its central idea, generating traffic from the selected
models, works end to end. We set ourselves the same rules as in the
refactoring of Swing: we keep the modeling approach, every change fixes a
defect, completes an unfinished feature, or adds a candidate model that
the information criteria rank like the others, every decision is written
down, and the repository holds no absolute path of any machine.

Our contributions are the following:

- a build from a fresh clone with CMake and uv, with the system packages
  listed in one file (Section 3.2), checked in a clean container
  (Section 4.7);
- the fix of the buffer overflows that crashed the trace analyzer on
  large traces, with an analysis of their root cause, and of two defects
  that distorted the fits by linear regression (Section 3.3);
- one least-squares regression, in closed form, shared by the four
  models fitted by linear regression, a weighted variant of each, the
  lognormal and gamma models, and a registry of the models that replaces
  the chains of conditionals spread over the code (Section 3.4);
- a library organized in namespaces that separate the trace model, the
  statistics, the generator engines, the database, and the utilities,
  with a uniform code style (Section 3.5);
- a libtins engine driven by the stochastic models, with a reproducible
  seed and an accurate timer (Section 3.6);
- an assessment of the modeling of the "on" and "off" periods
  (Section 3.7);
- the repair of the Iperf and D-ITG engines, whose arguments we measured
  against the tools themselves (Section 3.8);
- measurements of the analyzer and the generator on the traces of the
  repository (Section 4).

Section 2 summarizes SIMITAR and its state before this work. Section 3
describes the changes, Section 4 the measurements, and Section 5
concludes. Appendix A lists every change against the previous version,
and Appendix B the known limitations we leave open.

## 2 Background

### 2.1 SIMITAR

SIMITAR has four components (`paschoalon-masters-thesis`):

1. a **sniffer**, written in Python on top of PyShark (`pyshark-pypi`),
   which reads a pcap file or a live capture and stores the traces, flows,
   and packets in a SQLite database;
2. the **database**, `data/db/trace.db`;
3. the **trace analyzer**, in C++ with Armadillo, which reads one trace of
   the database and writes its Compact Trace Descriptor (CTD), an XML file
   with one entry per flow;
4. the **generator**, `simitar-gen`, which reads a CTD and starts one
   thread per flow, each one using an engine: a dummy engine that only
   prints, Iperf (`iperf`), D-ITG (`d-itg-website`), or libtins
   (`libtins`), a C++ library that crafts and sends raw frames.

For each flow, the CTD stores its protocols, addresses and ports, its
"on" and "off" periods, its inter-packet time models, and its packet
size models. The analyzer splits each flow into "on" periods whenever
the gap between two packets exceeds `--min-off` (30 s by default) and
stores the empirical durations. It fits the inter-packet times with the
families of Table 2.1, ranks them by AIC or BIC (`--criterion`), and
stores all of them in order: the first one is the selected model. The
packet sizes are split into two modes, at or below 500 bytes and above,
and each mode is fitted separately (`aic-bic-inter-packet-models`).

**Table 2.1 — Inter-packet time models of the CTD, as the analyzer
fits them, and the meaning of their parameters. The weighted fits
(`-wls`), the lognormal, and the gamma are added by this work
(Section 3.4).**

| Model | Fit | `param1` | `param2` |
|---|---|---|---|
| `weibull`, `weibull-wls` | linear regression, weighted | shape α | scale β |
| `normal` | moments | mean μ | standard deviation σ |
| `exponential-me`, `exponential-lr`, `exponential-wls` | mean, linear regression, weighted | rate λ | — |
| `pareto-ml`, `pareto-lr`, `pareto-wls` | maximum likelihood, linear regression, weighted | shape α | scale x_m |
| `cauchy`, `cauchy-wls` | linear regression, weighted | scale γ | location x_0 |
| `lognormal` (new) | maximum likelihood | mean μ of log t | deviation σ of log t |
| `gamma` (new) | maximum likelihood | shape k | scale θ |
| `constant` | mean | value | — |
| `single-packet`, `no-model` | — | — | — |

### 2.2 State of the code before this work

We started from the last commit of the main branch (2019). On Linux Mint
22.2 (Ubuntu 24.04 base) with gcc 13.3, we found the following:

- **Build.** `build.py` installed packages with `sudo apt-get`, copied
  headers into `/usr/include`, and imported the Python module `imp`,
  removed in Python 3.12. The Makefiles assumed those copies, and `bin/`
  held symbolic links to the absolute paths of the author's machine.
- **Repository.** It versioned build outputs: object files, the static
  library, executables, Python caches, and 429 files of Eclipse
  metadata.
- **Analyzer.** It aborted with `buffer overflow detected` on the largest
  trace of the database (`lgw10s`, 3351 flows), and in the millisecond
  pass of the `skype` trace. A branch, `bugfix/pcap-overflow`, had moved
  the lists of the analyzer from the stack to the heap, but did not find
  the cause.
- **CTD format.** The main branch had enabled `CDT_V2`, a compact XML
  format with one-letter labels introduced for the paper experiments.
  With it, the generator could not read any CTD of `data/xml/`, all
  written with the original labels; one label of the new format also had
  a trailing space (`"trace_name "`).
- **libtins engine.** The engine ignored the models. In each "on" period,
  it sent the total number of packets of the whole flow, at once, all
  with the same size (the first parameter of the first model of each
  mode), with no interval between them. A flow with k "on" periods thus
  sent k times its captured packets, as fast as possible.

## 3 Methodology and Implementation

### 3.1 Principles

We kept the modeling approach of the analyzer: every flow is fitted by
several candidate models, ranked by an information criterion. Until the
changes of the fits, the CTD it writes on the traces of the repository
was the same, byte for byte, before and after this work. The fits then
changed in three steps, each measured separately: the fixes of
Section 3.3, the exact regression, and the new candidates of
Section 3.4. The only part we rewrote is the libtins engine, whose design
was never finished. The version, now
`0.5.0.0`, is declared once, in `SIMITAR/CMakeLists.txt`.

### 3.2 Build and dependencies

**C++ components.** `SIMITAR/CMakeLists.txt` replaces `build.py` and the
Makefiles. It builds the static library `simitar`, the applications
`trace-analyzer` and `simitar-gen`, and the test programs, all in
`build/bin/`:

```bash
xargs -a apt-packages.txt sudo apt-get install -y
cmake -S . -B build && cmake --build build -j
```

SQLite and Armadillo, which the analyzer and the generator need, are
found with `find_package`; when one is missing, the configuration stops
and names the package to install. The dependencies of the generator
engines are optional: libtins for the `tins` engine, and the programs of
Iperf 2 (2.0.9 or later, the version the engine's options require) and of
D-ITG (`ITGSend`, `ITGRecv`) for the `iperf` and `ditg` engines, all
installed from the system packages. When one is missing, or Iperf is
older or is Iperf 3, CMake prints a warning, does not compile the source
of that engine, and records the engines built in a generated header,
`utils/Engines.h`; the factory of the engines, now a table, and
`simitar-gen --tool` report an engine that was not built, with the
package to install, instead of falling back silently on the dummy engine.
We considered building Iperf and D-ITG from sources, as Git submodules
compiled by CMake, and kept the system packages: D-ITG has no official
repository, and its sources do not build with gcc 11 or later without
the patch the Debian package applies. The Iperf 2.0.9 that the repository
used to version in `deps/` was not a modified one, but a snapshot of June
2016, three months before the release; any Iperf 2 from 2.0.9 on accepts
the options of the engine. The file `apt-packages.txt`
lists every system package, one per line, so that one command installs
them. The header-only dependencies need no installation. The sources of
plog and rapidxml are versioned in `SIMITAR/third_party/`, one folder per
library and version, with their licenses; they used to be tarballs,
extracted at build time. The tarball of plog carried no version: by
comparing it with the upstream history, we identified it as commit
`c92a162` (version 1.1.2 plus nine commits) with a local patch of two
includes, which `third_party/README.md` records. tclap comes from the
system package when present, or is otherwise downloaded with
`FetchContent`, with its hash checked. This is the arrangement we chose for every project in this
workspace: uv for Python, CMake for C++, and a list of system packages
(a declarative environment manager such as pixi is left for a later
evaluation).

The version and its name are set in `project(... VERSION ...)`, and
CMake generates `utils/Version.h` from them; the applications print it
with `--version`. The workspace script,
`data/config/simitar-workspace-config.sh`, now derives the workspace from
its own location instead of the current directory, and adds `build/bin/`
to the `PATH`. The compact format of the CTD became a CMake option,
`-DSIMITAR_CDT_V2=ON`, off by default (Section 3.3).

**Python.** The sniffer is managed by uv: `SIMITAR/pyproject.toml`
declares its dependencies (PyShark, NumPy, fnvhash, termcolor), with the
plotting libraries of the validation scripts in a separate group, and
`uv.lock` pins their versions. `uv run sniffer/sniffer-cli.py` creates the
environment on its first run. Two changes were needed for Python 3.12:
`collections.MutableSet` became `collections.abc.MutableSet`, and an
invalid escape sequence in a docstring was fixed. PyShark 0.6, its latest
release, uses interfaces of `asyncio` that Python 3.14 removed (the event
loop created on demand, the child watchers): on a clean host, where uv
chose Python 3.15, the sniffer read no packet (Section 4.7).
`requires-python` is now bounded below 3.14. The sniffer now asks
for root privilege only for live captures, not to read a pcap file. It
used to catch every exception of its commands, print its help, and exit
with status 0, and a failed capture left in the database a trace without
packets, on which the analyzer aborts. It now reports the error with a
nonzero status, checks that the pcap file exists, and removes the trace
when the capture fails or reads no packet.
tshark remains a system dependency, since PyShark runs it.

**Repository.** We removed the build outputs, the IDE metadata, the
Python caches, and the LaTeX intermediates from version control, and
listed them in `.gitignore`. We did not rewrite the history.

### 3.3 Defects of the analyzer

The analyzer writes the CTD in `NetworkTrace::writeToFile`. The original
function formatted every value with `sprintf` into fixed-size `char`
arrays (120 bytes for a single value, 1000 bytes for a list), kept in two
structures, `flowData` and
`modelData`, and passed pointers to them to rapidxml. Two kinds of value
did not fit: the lists of "on" and "off" times, joined into one string,
which grow with the number of periods of a flow, and numbers printed with
`%f`, whose length grows with their magnitude (a value of `1e+300` printed
with `%f` takes more than 300 characters). The compiler of the
distribution enables `_FORTIFY_SOURCE`, which turns the overflow into the abort we observed.
The overflow depends on the values of a flow, not on the amount of
memory, which explains why the branch `bugfix/pcap-overflow`, which moved
large lists of the analyzer from the stack to the heap, did not fix it.

We rewrote the function. Each value is formatted by a helper that asks
`snprintf` for the required length first, and the strings are allocated
in the memory pool of the rapidxml document, which owns them until the
file is written. The two structures were removed. The same pattern was
applied to the parsing of the lists read back from the XML, now one
template, `parseDelimitedList`, and to the workspace settings, whose
paths were also `char[120]` and overflowed with long paths; they are now
`std::string`. The output formats were kept (`%.15f` for the parameters
of the inter-packet models, `%f` for the sizes, `%.8f` for the "on" and
"off" times), so that the new CTD is identical to the old one wherever
the old one was written.

The rewrite exposed a latent defect: the name of the linear-regression
Pareto model was written as `pareto-lt`, a typo of `pareto-lr`, in one of
the two paths that produce it. We fixed it, and the CTD of the `skype`
trace is now byte for byte identical to the one of the original code. We
also reverted the default format to the original labels (v1), as the
author had already done in a later branch, fixed the trailing space of
the v2 label, and made the reader exit with a clear message when the root
element of the file does not match the format it was built for. Finally,
the destructor of `NetworkFlow` no longer calls `clear()` on lists that
may never have been allocated, and the packet-size models are sorted by
the chosen criterion, as the inter-packet models already were.

A review of the remaining fixed buffers found one more overflow on the
same data. The three variants of `DataProcessor::calcOnOff` joined the
list of "on" and "off" times into a stack array of 1000 bytes, only for a
debug message that had been commented out. A flow with more than about 90
periods overflowed it: the `skype` trace analyzed with `--min-off 0.05`,
which gives 113 periods to one flow, aborted with `stack smashing
detected`. We removed the dead lines; with them gone, the same run
completes, and the default runs write the same CTD.

**The Cauchy fit.** The unit test "All fitting" failed on the Cauchy fit:
the gradient descent returned a location of −43.6 where 0.00575 was
expected. The cause was not the method but a literal. The Cauchy fit
linearizes the empirical CDF F with `tan(π(F − 1/2))`, which diverges at
F = 0 and F = 1, so it first clamps F to `[almost_zero, almost_one]`. In
`DataProcessor.h`, `almost_zero` was written `000001`, an octal literal
equal to 1, not 10⁻⁶: every value of F became 1, every y became
tan(π/2) ≈ 1.6·10¹⁶, and the regression diverged. With `0.000001`, the
test passes with the expected parameters. The thesis
(`paschoalon-masters-thesis`, Chapter 4) describes the clamp at 10⁻⁶, and
its tables come from the Octave prototype, not from the C++ code, so its
results are not affected; its remark that the Cauchy fit is poor because
of "the quick divergence of the tangent function" does apply to the C++
code, through this literal. The default parameters the C++ code falls back
to (γ = 1.94, x₀ = −7.25) are those the prototype found for one of the
thesis traces.

**The order of the samples.** The four fits by linear regression pair
each sample t with its value of the empirical CDF F. The function that
computes F sorts the samples, but the vector of samples passed to the
fits kept the order of the capture: the fits paired the i-th interval in
time with the i-th smallest value of F, so the line went through points
with no relation between x and y. The Octave prototype sorted the samples
(`interArrival = abs(sort(M))`), and so do the unit tests, which is why
they did not catch it; the C++ analyzer has not sorted them since 2017.
The thesis results, which come from the prototype, are not affected. With
unrelated x and y, the slope tends to zero: the Weibull fits, for
instance, had shapes around 0.1, a distribution far heavier than the data,
which explains a large part of the losses of the generator we had
attributed to heavy tails. The samples are now sorted before the fits;
the fits by moments and maximum likelihood do not depend on the order and
are not affected. On `lgw10s`, with the regression of Section 3.4, this
fix alone raises the share of packets the generator sends from 82.9% to
92.0% (Section 4.3).

### 3.4 The fitting of the inter-packet models

**One regression, in closed form.** Four models are fitted by linear
regression: Weibull, Exponential (LR), Pareto (LR), and Cauchy. Each one
linearizes its CDF: with t the sorted samples and F their empirical CDF,
some x = h(t) and y = g(F) lie on a straight line whose intercept and
slope give the parameters (`paschoalon-masters-thesis`, Chapter 4). The
original code shared one gradient descent among the four, with a fixed
step (0.01), a fixed number of iterations (1500), and no convergence
test, which a comment of the author had already flagged. Each model then
repeated the same steps around it: the feature matrix, the conversion of
the line into parameters, the fallback to default parameters, and the
information criteria.

The thesis describes the regression as the method, not the gradient
descent; the latter was a choice of implementation. We therefore
separated the two concerns. `linearRegression` fits the line by least
squares, in closed form: one pass over the data, nothing to tune, and no
possible divergence; it reports when the line is undefined (a constant x,
fewer than two points, or non-finite values). A model is now only a
`LinearizedModel`: its family, its h and g, the derivative g', the
conversion of the line into its parameters, with the domain checks (for
instance γ > 0 for the Cauchy fit), and its defaults. One function,
`linearizedFitting`, fits any of them. When the line or the parameters
are invalid, the model takes its defaults, and the information criteria
rank it as they rank every other fit. We checked the new parameters
against `numpy.polyfit` on the sample of the unit test, which agrees to
ten digits, and updated the expected values of the test, which came from
the unconverged descent.

**The exact line is not the best fit.** The least-squares line in the
linearized space is not the maximum of the likelihood, which the
information criteria judge. On the 108 fitted flows of `lgw10s`, with the
samples sorted (Section 3.3), the descent, which starts from a zero line
and stops early, gives the better AIC in 224 of the 431 comparisons where
the two differ, and the exact line in 207; for the Pareto fit, the
descent wins 96 of 108. The descent acted as an involuntary
regularization. The cause is that ordinary least squares weighs every
point of the line equally, while they are far from equally reliable. By
the delta method, the variance of y = g(F̂) is about g'(F)² F(1 − F)/n:
near the ends of the CDF, the logarithms of the Weibull, Exponential, and
Pareto fits, and above all the tangent of the Cauchy fit, amplify the
noise of F̂. The empirical CDF also reaches F = 1 at the last sample, where
g diverges, which is why the code adds a small constant inside the
logarithms and clamps F in the tangent.

**Weighted least squares.** Two standard corrections of the Weibull
analysis of reliability engineering address both points, with no
parameter to tune. The samples take their median ranks, by Bernard's
approximation F_i = (i − 0.3)/(n + 0.4), which never reach 0 or 1; and
each point weighs the inverse of the variance above,
w = 1/(g'(F)² F(1 − F)). The solution remains in closed form. Rather than
replacing the plain fits, we added the weighted ones as new candidates,
`weibull-wls`, `exponential-wls`, `pareto-wls`, and `cauchy-wls`, and let the
criteria decide. On `lgw10s`, the weighted fit has a better AIC than the
plain one in 108 of 108 flows for the Cauchy, 103 for the Pareto, and 72
for the Weibull; the Exponential is the exception (49 against 59), its
line being nearly unaffected by the tails. Against the former gradient
descent, the weighted fits win for all four models.

**Two new models.** The lognormal and the gamma are among the models most
used for inter-packet times in the literature, and OpenLiTGen draws its
inter-packet times from a lognormal. Both are fitted by maximum
likelihood. For the lognormal, μ and σ are the mean and the standard
deviation (with 1/n) of log t. For the gamma, with
s = log(mean(t)) − mean(log t), the shape k solves log k − ψ(k) = s, where
ψ is the digamma function: Minka's approximation gives a first value, and
Newton's method converges in a few steps; the scale is θ = mean(t)/k. We
implemented ψ and its derivative with their recurrences and asymptotic
series. We did not add the chi-square distribution: it is the gamma with
a scale fixed at 2, so, without a scale parameter, its fit would depend on
the unit of time. A unit test checks the six new fits against
independent implementations, `numpy.polyfit` with weights and the
numerical maximization of `scipy.stats`, to a relative error of 10⁻⁶.

**Effect on the selection.** Table 3.1 gives the model selected for the
108 fitted flows of `lgw10s`, before and after the new candidates. The
lognormal beats the Pareto (ML) fit in 97 flows; the weighted Cauchy fit,
which the plain fit never approached, is selected for 31 flows. On `skype`,
the selection of its four fitted flows moves to the gamma (2), the
lognormal (1), and the Pareto (ML) fit (1). The analysis of `lgw10s`
takes 222 s with the 14 candidates, against 204 s with the 8 former ones
and 330 s with the gradient descent.

**Table 3.1 — Selected inter-packet model of the 108 fitted flows of
`lgw10s` (AIC), with the samples sorted.**

| Candidates | Selected models |
|---|---|
| former (8) | `weibull` 61, `normal` 32, `pareto-ml` 14, `exponential-me` 1 |
| with the new ones (14) | `lognormal` 46, `cauchy-wls` 31, `gamma` 11, `pareto-ml` 10, `weibull` 5, `weibull-wls` 4, `normal` 1 |

**A registry of the models.** Adding a model used to mean adding a branch
to six chains of conditionals, spread over four classes: the label of a
model (twice), the model of a label, the draw of a value (twice), the
likelihood of the information criteria, and the options of the D-ITG
engine. `statistics/StochasticModels.h` replaces them with two pieces. A
`DistributionFamily`, an instance of the Strategy pattern, holds the
density and the draw of one distribution (`statistics/DistributionFamilies.h`);
the models that differ only by
the fitting method share it (`pareto-lr`, `pareto-wls`, and `pareto-ml`
are all Pareto distributions). The registry is a table with one row per
model: its identifier, its label in the CTD, and its family. The draws are
unchanged: with the same seed, 26000 draws of 13 models are identical,
bit for bit, to those of the former sampler. The descriptors already in
the repository were not regenerated: they remain valid outputs of the
previous version, and the generator reads them unchanged.

### 3.5 Namespaces and code style

The 38 source files of the library were in one folder. They are now in
five, each with its own namespace inside `simitar`:

- `core/` (`simitar::core`): the business logic, that is, the CTD
  (`NetworkTrace`, `NetworkFlow`), the analysis of a trace into flows and
  their "on" and "off" periods (`DataProcessor`), and `Protocol`;
  `Defines.h` holds the common types in `simitar` itself;
- `statistics/` (`simitar::statistics`): the stochastic models, that is,
  the registry and the distribution families (`StochasticModels`,
  `DistributionFamilies`), the fitted model (`StochasticModelFit`), the
  fitting of the inter-packet and packet-size models (`ModelFitter`), and
  the sampler of Section 3.6 (`StochasticSampler`); the name avoids the
  `math` of Armadillo, a type in the global namespace;
- `flows/` (`simitar::flows`): the engines (`DummyFlow`, `IperfFlow`,
  `DitgFlow`, `TinsFlow`) and the factory that creates them;
- `db/` (`simitar::db`): the access to the SQLite database;
- `utils/` (`simitar::utils`): helper functions, list helpers
  (`ListUtils.h`), CSV files, logging macros, regression-test helpers,
  the timer of Section 3.6, and the workspace settings.

`ModelFitter` was extracted from `DataProcessor`, which held both the
analysis of a trace and the fitting, in about 4800 lines; `DataProcessor`
now configures a `ModelFitter` and calls it for each flow.

We then applied four rules of style to the whole library. Every class
with any logic, even of one line, is split into a header and a source
file; only data structures may be defined in a header alone, and no class
is defined only in a source file (the distribution families, the table of
the engines, and the table of the D-ITG options moved to headers). Members
are private unless another class needs them: we made every non-virtual
public member private and let the compiler name, over three rounds, the
ones that other classes use; 53 members became private. Every access to a
member names `this->`. Every public declaration of a header has a Doxygen
comment, and every private method a short comment, without removing any
documentation that existed. The moves, the access changes, and the
`this->` were made with libclang, from the syntax tree, not by text
search.

The includes name the folder (`#include "core/NetworkTrace.h"`). None of
these changes altered the behavior: after each step, the CTD written by
the analyzer for every trace of the database is identical, byte for byte,
the same unit tests pass, and the packets sent by the generator, with the
same seed, are the same.

### 3.6 The libtins engine

**Flow of control.** The thread of each flow runs the loop of
`DummyFlow::flowStart`, shared by every engine: it waits for the start
delay of the flow, then alternates between an "on" period, in which it
calls the engine, and an "off" period, in which it sleeps. The engine
receives the duration of the period and the number of packets captured in
it. We kept this loop and rewrote only what the libtins engine does in a
period, `TinsFlow::flowGenerate`:

1. build the frame once: Ethernet, IPv4 or IPv6, TCP, UDP, ICMP, or
   ICMPv6, with the addresses, ports, and TTL of the flow, and an empty
   payload;
2. set the end of the window to the duration of the period, plus a
   tolerance of 1 ms;
3. for each packet, draw its size and its interval, wait until its
   departure time, and send it; stop when the number of packets of the
   period is reached or when the next departure falls outside the window;
4. wait until the end of the window, so that the "off" period starts at
   the right time.

**Drawing the values.** The new class `StochasticSampler` draws a value
from a `StochasticModelFit`, with the parameter conventions of Table 2.1.
The interval comes from the first inter-packet model of the flow, the one
the criterion selected. The size first chooses a mode, with the
probability of each mode in the capture, and then draws from the first
model of that mode, clamped to the range of the mode (1 to 500 bytes, and
501 to 1514). Each value is drawn by the distribution family of the model
(Section 3.4). The normal and Cauchy distributions are truncated at zero
by rejection, with up to 64 attempts. The drawn size is the size of the
frame, as captured; the payload is the size minus the sum of the headers
of each layer. We could not take the size of the built frame as the size
of the headers, because libtins pads an Ethernet frame to its minimum of
60 bytes, which made every small frame 18 bytes shorter than drawn.

**Reproducibility.** The sampler uses a Mersenne Twister of 64 bits.
`simitar-gen --seed <n>` sets a base seed, and each flow derives its own
from the base seed and its position in the trace with the SplitMix64
mixing function, so that the flows draw independent sequences and the result
does not depend on the order in which the threads run. Without `--seed`,
the base seed comes from the operating system, and the generator logs it,
so that any run can be repeated.

**Timing.** `sleep` is not accurate for intervals of a few
microseconds: the kernel may wake the thread much later than asked. The
new class `PreciseTimer` waits until an absolute time of the monotonic
clock in two steps: it blocks in `select()` until 200 µs before the
target, and then polls the clock until the target. The first step frees
the processor during long intervals, the second gives the accuracy of
the clock to the last microseconds. The departure times are absolute
(the previous departure plus the interval), so the errors do not
accumulate. The dummy engine, which only prints, uses the same timer.

**The cost of drawing and sending.** Drawing a value and sending a frame
take time. When a packet leaves later than its departure time, we do not
compress the next intervals to catch up: we shift the departure time and
the end of the window by the delay. The "on" period thus lasts longer
than captured, by the time the host spent working, and every interval
keeps the drawn value.

**Fewer packets than captured: a choice between time and packets.** The models describe
the inter-packet times of the whole flow, not of a single "on" period.
In a short period, the drawn intervals may add up to more than its
duration before the captured number of packets is reached. The engine
must then give up either the duration of the period or its number of
packets. We express the choice as a limit k on the extension of the
window: the period may last up to k times its captured duration (plus
the delays above), and it ends when its captured number of packets has
been sent or when the next packet would fall beyond the limit. The option
`simitar-gen -c/--flow-termination-criteria` names three points of this
curve:

- `timeout`, the default, is k = 1: the window ends at the duration of the
  period, and the remaining packets are not sent, an accepted loss;
- `compromise` is a finite k > 1, set with `-k/--max-window-extension`
  (2 by default): the period may grow, but always ends;
- `packet-count` is k = ∞: the period ends only when its captured number
  of packets has been sent.

The three share one rule in the engine, and only the limit differs.

We considered, and rejected, removing the loss in the analyzer, by
rejecting or truncating the heavy-tailed fits: the model of each flow is
the one the information criterion selects, and that choice is the core of
SIMITAR (`aic-bic-inter-packet-models`). In every mode the engine logs
how many packets it sent out of how many were expected. The
comparison with the window is made in seconds, as a floating-point
number, before converting to a clock duration: a draw from a heavy tail
may exceed the range of the clock type, and the conversion itself clamps
the value for the same reason. The 1 ms tolerance of the window exists
because of the constant model: its n intervals add up exactly to the
duration of the period, and rounding errors made its last packet fall
just outside the window (Section 4.2).

**Two removals.** The engine no longer opens layer-3 sockets, which it
did not use and which failed for IPv6 over UDP ("The provided socket type
is invalid"); every frame is sent at layer 2. The server mode of the
libtins engine remains empty: libtins writes frames to the interface and
needs no receiver.

### 3.7 The "on" and "off" periods

The second unfinished feature is a stochastic model of the "on" and
"off" periods of each flow, in place of the replay of the captured
durations. The replay was a deliberate choice of the thesis
(`paschoalon-masters-thesis`, Chapter 3): as in Harpoon
(`harpoon-flow-level-traffic-generator`), a deterministic sequence of
periods keeps the diurnal behavior of the capture, which a stationary
distribution loses. We assessed the stochastic alternative without
implementing it.

The code accommodates it without structural changes. The fitting
function of the inter-packet times, `DataProcessor::fitModelsInterArrival`,
takes any list of values, and the analyzer already computes the lists of
"on" and "off" durations. `NetworkFlow` stores lists of models in the same
way for the inter-packet times, and the CTD already reserves labels for
these models (`inter_file_times`, `inter_session_times`). In the
generator, the loop of `DummyFlow::flowStart` would draw the durations
instead of reading the next captured one. Two decisions would remain:
when a flow stops (today, at the end of its captured periods; with
models, at its captured duration), and how many packets each period
holds (with models, the window of Section 3.6 is enough, with no limit on
the number of packets).

The data, however, do not support it. The analyzer fits a model only to
a list of at least 30 values (`--min-pkts`); below that, it falls back to
the constant model, that is, the mean. Table 3.2 counts the flows with at
least 30 "on" periods in the traces of the database.

**Table 3.2 — Flows with enough "on" periods for a fit, per trace, with
the default cut (`--min-off` = 30 s) and with a cut of 1 s.**

| Trace | Duration | Flows | ≥ 30 periods (30 s) | ≥ 30 periods (1 s) | Most periods (1 s) |
|---|---|---|---|---|---|
| `lgw10s` | 10 s | 3351 | 0 | 0 | 7 |
| `skype` | 323 s | 168 | 0 | 4 | 59 |
| the other six | ≤ 11 s | ≤ 19 | 0 | 0 | 5 |

With the default cut, no flow can be fitted, and the model of every flow
would be the mean of its periods, which carries less information than the
replay. We therefore kept the replay. A future implementation would need
either much longer captures, or a model per class of flow (for instance,
per application or port) fitted on the periods of many flows, as LiTGen
does for its sessions (`litgen-lightweight-traffic-generator`); the
generator could then compare both strategies, as OpenLiTGen does with its
memoryless test.

### 3.8 The Iperf and D-ITG engines

Both engines run an external program for each "on" period of a flow:
`iperf -c` and `ITGSend`, with the server side (`iperf -s`, `ITGRecv`)
started by `simitar-gen --mode server`. We reviewed how they build the
command line and measured, with D-ITG 2.8.1 on a loopback interface, the
meaning of the arguments that the help of `ITGSend` leaves ambiguous: we
sent 200 packets with each inter-departure option and divided the total
time reported by `ITGDec` by 200. Table 3.3 gives the result.

**Table 3.3 — Inter-departure options of ITGSend 2.8.1, measured.**

| Option | Arguments | Mean IDT measured | Reading |
|---|---|---|---|
| `-C 100` | rate | 10.1 ms | packets per second |
| `-E 100` | mean rate | 11.0 ms | packets per second |
| `-N 10 0.001` | mean, deviation | 10.1 ms | milliseconds |
| `-V 3 10` | shape, scale | 14.7 ms | Pareto mean 15 ms |
| `-G 4 5` | shape, scale | 20.7 ms | gamma mean 20 ms |
| `-Y 10 0.001` | location, scale | 10.1 ms | location first |
| `-W 2 10` | (help: shape, scale) | 1.96 ms | scale 2, shape 10 |
| `-W 10 2` | | 8.73 ms | scale 10, shape 2 |

The distributions thus take inter-departure times in milliseconds, which
is why the D-ITG engine reads the `.ms.xml` descriptor; `-W` takes the
scale before the shape, contrary to its help. The engine had the
following defects, all fixed:

- `-t`, the duration of `ITGSend`, was the duration of the whole flow,
  multiplied by 1000 although the descriptor was already in milliseconds
  (5.4 minutes of the `skype` flow became 3.7 days), and no `-z` bounded
  the number of packets. Each call now sends the packets of its "on"
  period (`-z`), within its duration extended by the limit k of the
  termination criterion (`-t`), as the libtins engine does.
- The Weibull parameters were passed in the order of the help, which is
  the reverse of the one D-ITG uses; `-C` received the constant
  inter-departure time instead of a rate.
- Only five models had an option; a flow whose best model had none fell
  silently on the next one, and a flow of a single packet, whose list of
  models ends at once, read past its end. The options are now chosen by
  distribution family, through the registry of Section 3.4, so that every
  fitting method of a family maps; gamma (`-G`) and exponential (`-E`, as
  a rate) were added; the loop is bounded; and a warning names the model
  skipped. Only the lognormal has no option.
- The packet size (`-c`) was the first parameter of the model, which for
  `exponential-me` is a rate. It is now the mean payload of the "on"
  period, that is, its bytes divided by its packets, less the headers.
- `ITGSend` drew from its own random seed. It accepts one in (0, 1)
  (`-s`); the engine draws one per period from the seed of the flow, so
  that `--seed` reproduces the commands, as with libtins.

The Iperf engine had defects of the same kind: `--num` received a number
of packets, but counts bytes; `--bind` bound the client to the captured
source address, which is not an address of the host, with the
destination port; `--ttl` applies only to multicast; and the rate in
packets per second, which Iperf 2 accepts only for UDP, was also given to
TCP flows. The engine now gives UDP flows the packet rate and the mean
payload of the period (`--len`), and TCP flows its rate in bits per
second; it ends the period at its duration (`--time`) under `timeout`, or
at its bytes (`--num`) otherwise, with `timeout(1)` enforcing the limit k
of `compromise`, since Iperf cannot stop at whichever comes first. On a
clean host (Section 4.7), Iperf 2.1.9 refused the commands of the TCP
flows: it rejects a write length (`--len`) larger than the rate in bytes
per second, and its default, 128 KB, exceeds one second of a slow flow.
We also measured that it sends no data in a TCP test whose write length
is below 92 bytes, the size of its own test header. TCP flows now write
the mean payload of the period, at least 92 bytes, at a rate of at least
one write per second. Both
engines run their commands through one function that copies the output
line by line, without the fixed buffers of 2048 bytes they used.

## 4 Results

### 4.1 Setup

We ran every measurement on one host: Linux Mint 22.2, gcc 13.3, CMake
3.28, libtins 4.5, Armadillo 12.6.7, on an AMD Ryzen 5 2400G with 8
logical processors. The generator sent its frames on the loopback
interface of a user and network namespace (`unshare -rn`), which grants
the privilege to send raw frames without root, and `tcpdump` captured
them in the same namespace. The traces are those of `data/db/trace.db`.

### 4.2 The libtins engine, flow by flow

We built a CTD of four flows of 10 s each, one per kind of model, and
generated it with seed 42 (Table 4.1). The run is reproducible: the same
seed gives the same counts, before and after the namespace refactoring
and with the CMake build.

**Table 4.1 — Four flows with seed 42: packets sent out of the number in
the CTD, and the mean inter-packet time of the generated traffic against
the mean of the model.**

| Flow | Selected model | Sent / expected | Mean interval (generated / model) | Coefficient of variation |
|---|---|---|---|---|
| UDP | exponential | 794 / 802 | 12.65 ms / 12.46 ms | 1.03 |
| UDP | normal | 498 / 500 | 20.06 ms / 20.00 ms | 0.04 |
| TCP | Pareto (ML), α = 0.19 | 4 / 367 | — | — |
| TCP | Weibull, shape 0.12 | 22 / 190 | — | — |

We built this CTD before finding the defect of the order of the samples
(Section 3.3): the Weibull fit of the fourth flow is one of its
artifacts. We kept it as a test of the engine, which must reproduce
whatever model it is given, including an extreme one.

The light-tailed models are reproduced: the mean interval is within 2%
of the model, and the coefficient of variation is that of the family
(1 for the exponential). The heavy-tailed fits send few packets. A
Pareto distribution with α ≤ 1 has an infinite mean, and a Weibull with a
shape of 0.12 has a mean nearly two million times its median: a few draws
exceed the whole window, which then ends. This is the accepted loss of
the `timeout` mode (Section 3.6).

The `packet-count` mode shows the other side of the trade-off. With the
same seed, the exponential and normal flows send all their packets (802
and 500), over 10.0 s, as captured. The two heavy-tailed flows do not end
within five minutes: the Pareto flow stopped after 6 packets, waiting for
a drawn interval of hours, and the Weibull flow sent 52 packets over 70 s
before a similar draw. With such fits, `packet-count` preserves the
number of packets only in principle.

The `compromise` mode, with its default k = 2, keeps the best of both on
these four flows: the exponential and normal flows send all their
packets (802 and 500) in about 10 s, and the heavy-tailed flows end as in
the `timeout` mode, with the same 4 and 22 packets, because the draws that
stop them exceed any reasonable limit.

The constant model motivated the tolerance of the window: before it,
the flows of the `lgw10s` trace with a constant model sent 86.7% of their
packets, the last one of each period falling outside the window by a
rounding error; with 1 ms, they send 98.4%.

### 4.3 The whole `lgw10s` trace

We then generated the CTD of the `lgw10s` trace, 3351 flows over 10 s,
with seed 7, for each step of the changes of the fits. Every flow ran to
its end, with no error, in about 10 s. We counted the packets of each
flow in the capture of the generated traffic, against the captured
number in the CTD (Table 4.2), and grouped the flows of the final CTD by
their selected model (Table 4.3).

**Table 4.2 — `lgw10s`, seed 7: packets sent out of the 24835 captured
packets, for each step of the changes of the fits.**

| CTD | `timeout` | `compromise`, k = 2 |
|---|---|---|
| before: samples in time order, gradient descent | 82.9% | 83.2% |
| samples sorted, exact regression, former candidates | 92.0% | — |
| with the weighted fits, the lognormal, and the gamma | 95.1% | 96.5% |

**Table 4.3 — `lgw10s`, seed 7, final CTD: packets sent out of the
captured packets, per selected inter-packet model.**

| Selected model | Captured packets | `timeout` | `compromise`, k = 2 |
|---|---|---|---|
| `constant` | 13661 | 98.3% | 98.4% |
| `lognormal` | 3753 | 88.5% | 91.0% |
| `cauchy-wls` | 3484 | 98.1% | 99.9% |
| `gamma` | 1408 | 97.1% | 99.4% |
| `single-packet` | 1184 | 99.3% | 99.3% |
| `pareto-ml` | 719 | 64.3% | 74.5% |
| `weibull` | 266 | 82.0% | 94.7% |
| `weibull-wls` | 260 | 51.9% | 60.8% |
| `normal` | 100 | 100% | 100% |

Most of the loss we first attributed to heavy tails was an artifact of
the order of the samples: once sorted, the Weibull fits are no longer
extreme, and the loss falls from 17.1% to 8.0% of the packets. The new
candidates reduce it to 4.9%, mostly because the lognormal and the gamma
replace Pareto and Weibull fits with lighter tails and a better
likelihood. With k = 2, the light-tailed models send nearly all their
packets, and the loss left, 3.5%, is concentrated in the Pareto (ML) and
weighted Weibull fits, whose largest draws exceed any reasonable limit.
Choosing k, or the mode, requires a metric of the quality of the
generated traffic, which we discuss in Section 5.

### 4.4 The analyzer

The analyzer completes the `lgw10s` trace, on which the original code
aborted, with a peak memory of 35 MB: in 5 min 30 s with the gradient
descent, in 3 min 24 s with the exact regression, and in 3 min 42 s with
the 14 candidates of Section 3.4. It processes the `skype` trace in
0.3 s. The time of `lgw10s` grows with its
number of flows; we did not profile it. Before the change of the
regression, the CTD of the traces the original code could process was
identical to the one it wrote (Section 3.3).

To test the analyzer on a long flow, we built a synthetic trace of one
TCP flow with 3.5 million packets, whose inter-packet times are
exponential with a rate of 10 000 packets per second (350 s). The
analyzer completed it in 3 h 02 min, with a peak memory of 1.5 GB; the
time is spent in the fits, which it runs once for each time scale. The
first runs exposed a defect of the original code: the database layer read
the arrival times with `std::stof`, as single-precision floats, whose
resolution is about 30 µs at 350 s. The inter-packet times, 100 µs on
average, were quantized, and the analyzer selected a gamma model of shape
0.70. With the times read in double precision, it selects a gamma of
shape 1.005 and a mean of 99.98 µs, followed by a Weibull of shape 1.0008
and by the exponential (10 001.6 packets per second); the three differ by
less than 60 in an AIC of −5.7 × 10⁷, as expected of the two families
that contain the exponential. On the traces of the repository, which
last at most 10 s and whose times keep a resolution of 1 µs or better as
floats, the correction changes no selected model: in the 3351 flows of
`lgw10s`, the median relative change of the parameters is 6 × 10⁻¹³.

### 4.5 Tests and round trip

All the unit tests pass. "All fitting", which failed since 2017, passed
after the fix of the Cauchy fit (Section 3.3); its expected parameters for
the four regressions are now the exact least-squares lines (Section 3.4),
and the test of the gradient descent gave way to a test of the
regression. A new test checks the weighted fits, the lognormal, and the
gamma (Section 3.4); the 33 tests pass, and the three tests of Appendix A.12 bring them to 36. The test "Read and Write to
the XML" failed because its fixture still had an attribute the CTD no
longer writes (`trafficGenEngine`); we fixed the fixture.

We also closed the loop of the four components. The sniffer read the
pcap captured from the generator in the `timeout` mode of Section 4.2,
in 2.4 s, and the analyzer modeled it again. The selected models of the
two light-tailed flows are recovered: an exponential with a rate of 79.6
packets per second, against 80.3 in the original CTD, and a normal with a
mean of 20.05 ms and a standard deviation of 0.82 ms. The two heavy-tailed
flows sent too few packets to be fitted (fewer than `--min-pkts`), and the
analyzer gives them the constant model.

### 4.6 The D-ITG and Iperf engines

We ran the D-ITG engine on the two traces of the repository with UDP and
TCP flows, `arboc3` (19 flows, 36 packets) and `http-chunked-gzip` (2
TCP flows, 28 packets), with `simitar-gen --mode server` and the client in
the same network namespace. With `http-chunked-gzip`, the engine sent 26
of the 28 packets under `timeout` and all 28 under `packet-count`. With
`arboc3`, it sent 17 at first: `ITGRecv` 2.8.1 aborts on an error of a
single flow ("Cannot send ack closed flow id") and then refuses every
other connection. Run alone, each of the 17 commands of the trace
succeeds, and so do concurrent flows to the same port; the abort depends
on the interleaving of the flows. The server of the engine now restarts
`ITGRecv` when it exits, and the engine sent 26 packets under `timeout`
and 28 under `packet-count`; the rest belong to flows that started while
`ITGRecv` restarted. Two runs with the same seed produced the same
commands.

We ran the Iperf engine, with Iperf 2.1.9, in the container of Section
4.7, where the D-ITG engine sent the 28 packets of `http-chunked-gzip`
under each criterion, and 25 to 28 of the 28 packets of the `arboc`
descriptor of the repository: 9 TCP flows with 11 packets, and 3 UDP
flows and 2 without transport layer, sent as UDP, with 17.
The Iperf engine sent 32 TCP segments with data for the 28 packets of
`http-chunked-gzip`, under each criterion. With `arboc`, it sent 20 to 30
TCP segments for the 11 TCP packets, and 17 to 27 datagrams for the 17
UDP packets. Iperf paces a rate, not inter-departure times: it makes at least
two writes in each TCP test, and ends each UDP test with datagrams of
negative sequence number, repeated until the server reports, which we
did not count. The Iperf engine thus reproduces the volume and the rate
of each "on" period, not its packets one by one.

### 4.7 A clean installation

To check the installation guide, we built a container of Ubuntu 24.04
with only git, curl, sudo, and a regular user, and followed in it Steps 1
to 6 of the README: clone, system packages, uv, build, workspace
variables, and unit tests. The files are in `SIMITAR/tests/docker/`:
`Dockerfile` clones a branch from GitHub, and thus checks what was
pushed, not the local tree; `engines-check.sh` runs, on the loopback
interface of the container, the analyzer, the three engines under the
three termination criteria with two descriptors, and the round trip of
the libtins capture through the sniffer and the analyzer. The build
configured the four engines without warnings, and the 33 unit tests
passed. The check found four defects that our development host had
hidden, all fixed:

- uv chose Python 3.15, under which PyShark reads nothing (Section 3.2);
  the host had an environment of Python 3.12;
- the sniffer reported success when it failed, and left a trace without
  packets in the database (Section 3.2);
- Iperf 2.1.9 refused the TCP commands, or sent no data (Section 3.8);
  Iperf was not installed on the host;
- the libtins engine aborted on the `arboc` descriptor of 2017, whose
  flows without addresses have empty IP strings (`Tins::invalid_address`);
  such an address is now replaced with the unspecified one, with a
  warning.

With these fixes, every run ended with status 0. The libtins engine sent
the 28 packets of each descriptor under each criterion, and the round
trip recovered the two flows of 14 packets of `http-chunked-gzip`.

## 5 Conclusion

SIMITAR builds again from a fresh clone, with CMake, uv, and a list of
system packages, as a clean container confirms; its analyzer processes the largest trace of the
repository; and its libtins engine, for the first time, generates traffic
from the models the analyzer selects. With a light-tailed model, the
generated intervals have the mean and the variability of the model, and
the run is reproducible from its seed. The fits by linear regression,
distorted since 2017 by the order of their samples, are now exact, and
each has a weighted variant; with the lognormal and the gamma as new
candidates, the generator sends 95.1% of the packets of the largest
trace, against 82.9% before. The heavy-tailed fits that remain lose part
of their packets when the duration of each "on" period is kept, and may
not end when its number of packets is kept; a limit k on the extension
of the window spans the two, and the user chooses it. Choosing k well, like choosing between the models, needs a
measure of the quality of the generated traffic. The thesis compared
traces by their Hurst exponent, among other metrics, but kept it outside
the generator; a natural next step is to close that loop, adjusting
parameters such as k while the traffic is generated, so that the Hurst
exponent of the synthetic traffic approaches that of the capture. The
stochastic modeling of the "on" and "off" periods fits the code but not
our traces, and would require longer captures or a model per class of
flow. The Iperf and D-ITG engines, never exercised before, now follow
the "on" periods of the descriptor and the termination criterion, and
D-ITG runs reproduce from their seed. With this release, the project is closed; its ideas continue in
OpenLiTGen and in the GAN-based generator.

## References

* (`paschoalon-masters-thesis`): Paschoalon, Á.d.S.: SIMITAR: Synthetic and Realistic Network Traffic Generation. Master's thesis, Faculty of Electrical and Computer Engineering, University of Campinas (UNICAMP), Campinas, Brazil (2019). Sources and PDF in this repository: `Docs/Thesis/`
* (`aic-bic-inter-packet-models`): Paschoalon, A.d.S., Rothenberg, C.E.: Automated selection of inter-packet time models through information criteria. IEEE Networking Letters (2019), doi:10.1109/LNET.2019.2905364
* (`litgen-lightweight-traffic-generator`): Rolland, C., Ridoux, J., Baynat, B.: LiTGen, a lightweight traffic generator: Application to P2P and mail wireless traffic. In: Proceedings of the 8th International Conference on Passive and Active Network Measurement (PAM'07), pp. 52–62. Springer-Verlag, Berlin, Heidelberg (2007)
* (`harpoon-flow-level-traffic-generator`): Sommers, J., Kim, H., Barford, P.: Harpoon: A flow-level traffic generator for router and network tests. SIGMETRICS Perform. Eval. Rev. 32(1), 392 (2004)
* (`simitar`): Paschoalon, A.: Simitar. https://github.com/AndersonPaschoalon/Simitar
* (`libtins`): libtins: packet crafting and sniffing library. http://libtins.github.io/
* (`iperf`): iPerf, the network bandwidth measurement tool. https://iperf.fr/
* (`d-itg-website`): D-ITG, Distributed Internet Traffic Generator. http://traffic.comics.unina.it/software/ITG/
* (`pyshark-pypi`): PyShark. https://pypi.org/project/pyshark/

## Appendix A Changes Against the Previous Version

This appendix lists every change against the last commit of the main
branch, grouped by kind.

**A.1 Repository: cleanup.** Build outputs, Python caches, Eclipse
metadata, editor swap files, and LaTeX intermediates removed from version
control and listed in `.gitignore`. History not rewritten.

**A.2 Build: replaced.** `SIMITAR/CMakeLists.txt` and
`SIMITAR/apt-packages.txt` replace `build.py`, the Makefiles,
`data/config/dependences-install.sh`, and the links of `bin/`. Version
declared in `project(VERSION 0.5.0.0)` and generated into
`utils/Version.h`; the workspace script no longer exports it. `CDT_V2`
became the option `SIMITAR_CDT_V2`. The workspace script derives its own
location. `popen2` checks the result of `pipe()`. libtins, Iperf 2
(>= 2.0.9), and D-ITG are optional: a missing one disables its engine with
a warning (`utils/Engines.h`, `NetworkFlowFactory::is_available`).

**A.3 Python: uv.** `pyproject.toml` and `uv.lock`; `collections.abc`;
docstring escape; root privilege only for live captures; the sniffer's
log files untracked.

**A.4 Analyzer: fixes and models.** `almost_zero` of the Cauchy fit was the octal
literal `000001`, now `0.000001`; the samples sorted before the fits by
linear regression (Section 3.3); the gradient descent, its cost function
and feature matrices replaced by `linearRegression` (closed form, with
optional weights) and `linearizedFitting`, with one `LinearizedModel` per
model; new candidates `weibull-wls`, `exponential-wls`, `pareto-wls`,
`cauchy-wls` (`weightedLinearizedFitting`), `lognormal`, and `gamma`;
`statistics/StochasticModels.h` and `statistics/DistributionFamilies.h`
with the distribution families and the registry
of the models, used by `StochasticModelFit`, `StochasticSampler`,
`ModelFitter::logLikehood`, and `DitgFlow`; `pdf_uniform`, unused,
removed (Section 3.4); `NetworkTrace::writeToFile` without fixed
buffers; the dead debug string of `calcOnOff` removed; `parseDelimitedList` for the lists read from the XML;
`SimitarWorkspace` with `std::string`; destructor of `NetworkFlow`;
`pareto-lt` corrected to `pareto-lr`; default CTD format back to v1; v2
label without the trailing space; clear error on a format mismatch;
packet-size models sorted by the criterion (Section 3.3).

**A.5 Library: namespaces and style.** Folders `core/`, `statistics/`,
`flows/`, `db/`, `utils/` and the namespaces of Section 3.5;
`ModelFitter` extracted from `DataProcessor`; `utils/ListUtils.h` with
the list helpers; `RegressionTests::compareDouble` static. Every class
with logic split into header and source (`core/Protocol.cpp` new; the
methods of `StochasticModelFit`, `NetworkFlow`, `DummyFlow`, and
`DistributionFamily` moved out of the headers); `NetworkFlowFactory::Engine`,
`DitgFlow::DitgIdtOption`, and `ModelFitter::ExpectedFit` moved to headers;
53 members made private; `this->` on every member access; Doxygen on the
public declarations. No change of behavior.

**A.6 Generator: libtins engine rewritten.** New `StochasticSampler`
(`statistics/`) and `PreciseTimer` (`utils/`); `TinsFlow::flowGenerate` as in
Section 3.6; seed per flow (`NetworkFlow::setRandomSeed`,
`NetworkTrace::setRandomSeed`) and `simitar-gen -s/--seed`; the dummy
engine waits with `PreciseTimer`, which also fixes an uninitialized
variable of its former polling mode. `simitar-gen
-c/--flow-termination-criteria timeout|compromise|packet-count` and
`-k/--max-window-extension`
(`NetworkFlow::setTerminationCriterion`,
`NetworkTrace::setTerminationCriterion`).

**A.9 Generator: Iperf and D-ITG engines.** The fixes of Section 3.8:
the "on" period and the limit k in the commands (`-t`, `-z`; `--time`,
`--num`, `timeout`); the order of the Weibull parameters and the rate of
`-C`; the options by distribution family, with gamma and exponential;
the bounded loop over the models; the mean payload as packet size; the
seed of `ITGSend`; the restart of `ITGRecv`; the removal of `--bind`,
`--ttl`, and the repeated `--nodelay`; `DummyFlow::runCommand`; the
write length of the TCP flows of Iperf.

**A.12 Library: undefined methods and two defects.** Implemented, with
unit tests, the methods that were declared but never defined:
`NetworkTrace::getInfoCaptureInterface`, `setInfoCaptureInterface` and
`getDstIpMac` (which reads, in turn, the "ip,mac" pairs of a file),
`utils::strLog`, `utils::printLog`, `utils::isEquals`, and the template
`utils::list2str`. `ModelFitter::logLikehood` returns −∞, not +∞, for a
model of unknown family, which would otherwise win in the information
criteria; `StochasticModelFit::print` prints both parameters. The unit
tests are now 36.

**A.11 Database: double precision.** `DatabaseSqlite3::string_to_double`
and `DatabaseSqlite3::max` read with `std::stod` instead of `std::stof`
(Section 4.4).

**A.10 Clean installation.** `SIMITAR/tests/docker/` (`Dockerfile`,
`engines-check.sh`); `requires-python` below 3.14; the errors of the
sniffer reported with a nonzero status, the pcap file checked, failed or
empty captures removed from the database; invalid addresses replaced with
the unspecified one in the libtins engine (`TinsFlow::validAddress`).

**A.8 Dependencies: third_party.** plog and rapidxml versioned as sources
in `SIMITAR/third_party/`, with their licenses and origin; the rest of
`deps/` (libtins and iperf tarballs, zip copies of SIMITAR's own sources)
removed.

**A.7 Tests: fixture.** `data/test/test-trace.xml` without the
deprecated `trafficGenEngine` attribute.

## Appendix B Known Limitations

We leave the following points open, in the order in which we would
address them.

1. **A metric to calibrate the generator** (Sections 4.3 and 5): the
   limit k, and the termination criterion itself, are chosen without a
   measure of the quality of the generated traffic. The Hurst exponent of
   the capture is a candidate target for a feedback loop.
2. **A robust Cauchy model, and its truncation**: the location and scale
   of a Cauchy distribution can be estimated by the median and half the
   interquartile range; this would be a new candidate model, competing in
   the information criteria with the regression fits. Now that
   `cauchy-wls` is often selected, one mismatch matters more: its
   likelihood is that of the whole distribution, while the generator
   draws from the distribution truncated at zero. The same holds for the
   normal model.
3. **Time scale of the CTD in milliseconds.** The analyzer writes one CTD
   in seconds (`.sec.xml`) and one in milliseconds (`.ms.xml`), but only
   the D-ITG engine sets the millisecond scale: the other engines read a
   `.ms.xml` as if it were in seconds. Only the `.sec.xml` files should be
   used with them.
4. **Bounds of the model lists.** `NetworkFlow::getInterDepertureTimeModel`
   does not check that the requested position exists in the list.
5. **Speed of the analyzer** on traces with thousands of flows
   (Section 4.4), not profiled.
6. **Iperf and D-ITG engines.** D-ITG has no option for the lognormal model, nor
   for the two modes of the packet sizes: it sends the mean payload of
   each period. `ITGRecv` 2.8.1 aborts on some errors of one flow; the
   engine restarts it, but the flows that start meanwhile are lost. The
   inter-departure times of Iperf are its own, not those of the models,
   and it adds packets of its own protocol to each test (Section 4.6).
   PyShark 0.6 does not run on Python 3.14 or later; the sniffer is
   bounded below 3.14 until PyShark is updated or replaced.
7. **Analyzer on a missing or empty trace.** The analyzer aborts
   (`std::logic_error`) when the trace is not in the database or has no
   packets, as four traces of `data/db/trace.db` (`arboc2`, `bigF`,
   `hootot`, `nathan`). The sniffer no longer creates such traces, but
   the analyzer should report them.
