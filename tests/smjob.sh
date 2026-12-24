#!/bin/sh
# builds and runs tests/smjob_test.c with src/ServiceManagement.c (macOS: the signatures are checked against Apple's own ServiceManagement.h; the GNUstep package
# with CoreFoundation headers, gnustep-corebase, is no longer in the FreeBSD 14 repositories)
set -e
D="$(cd "$(dirname "$0")/.." && pwd)"; O="$(mktemp -d)"
cc -Wall -Wno-deprecated-declarations -idirafter "$D/include" "$D/tests/smjob_test.c" "$D/src/ServiceManagement.c" -o "$O/t" -framework CoreFoundation
"$O/t"; rm -rf "$O"
