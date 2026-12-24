#!/bin/bash
# Local gate (no GitHub Actions; ticket #27 done as server-side tooling): tests, then tests under ASan/UBSan.
set -e
cd "$(dirname "$0")/.."
make -C core clean >/dev/null
nice -n 15 make -C core check
make -C core clean >/dev/null
nice -n 15 make -C core check CXXFLAGS="-std=c++17 -g -fsanitize=address,undefined"
make -C core clean >/dev/null
