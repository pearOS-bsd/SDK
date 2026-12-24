#!/bin/sh
# builds and runs tests/smjob_test.c with src/ServiceManagement.c on FreeBSD (pkg install gnustep-corebase gnustep-make)
set -e
D="$(cd "$(dirname "$0")/.." && pwd)"; O="$(mktemp -d)"
. /usr/local/GNUstep/System/Library/Makefiles/GNUstep.sh
clang -fblocks -I"$D/include" $(gnustep-config --objc-flags) -w -c "$D/src/ServiceManagement.c" -o "$O/sm.o"
clang -fblocks -I"$D/include" $(gnustep-config --objc-flags) -w -c "$D/tests/smjob_test.c" -o "$O/t.o"
clang -o "$O/t" "$O/t.o" "$O/sm.o"
"$O/t"; rm -rf "$O"
