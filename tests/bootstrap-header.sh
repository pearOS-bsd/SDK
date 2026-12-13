#!/bin/sh
# <servers/bootstrap.h> of the SDK must not stub the bootstrap calls of a Mach-O program: an object built against it has to import bootstrap_check_in and bootstrap_look_up.  Runs on a Mac (CC, NM override clang and nm: a cross build on FreeBSD).
set -e
H="$(cd "$(dirname "$0")/.." && pwd)"; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
mkdir "$T/servers"; cp "$H/include/servers/bootstrap.h" "$T/servers/"
printf '#include <servers/bootstrap.h>\nint f(void) { mach_port_t p; return bootstrap_check_in(bootstrap_port, "a", &p) + bootstrap_look_up(bootstrap_port, "b", &p); }\n' > "$T/t.c"
${CC:-clang} -I"$T" -Werror -c "$T/t.c" -o "$T/t.o"
for s in _bootstrap_check_in _bootstrap_look_up; do ${NM:-nm} -u "$T/t.o" | grep -qx "$s" || { echo "FAIL: $s is stubbed"; exit 1; }; done
echo "PASS: the bootstrap calls are Apple's"
