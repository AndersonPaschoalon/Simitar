# Third-party sources

The header-only libraries that SIMITAR compiles with are versioned here,
one folder per library and version, so that a clone builds with no
download and an update shows up as a diff. Their licenses are kept next
to the sources. CMake adds the include folders (`CMakeLists.txt`).

| Folder | Library | Version | Source | License | Local changes |
|---|---|---|---|---|---|
| `plog-1.1.2-c92a162/` | plog, logging | 1.1.2 plus 9 commits, upstream commit `c92a162` (2017-07-21) | https://github.com/SergiusTheBest/plog | MPL-2.0 (`LICENSE`) | `include/plog/Util.h` adds `#include <string>` and `#include <stdio.h>` |
| `rapidxml-1.13/` | RapidXml, XML parser | 1.13 | https://rapidxml.sourceforge.net/ | Boost Software License 1.0 or MIT (`license.txt`) | none; the manual is left out |

The code includes them as `<plog/Log.h>` and `"rapidxml-1.13/rapidxml.hpp"`.
To update a library, add a folder for the new version, point
`CMakeLists.txt` at it, and remove the old folder.

tclap, also header-only, is not versioned here: it comes from the system
package `libtclap-dev`, or CMake downloads a pinned release.
