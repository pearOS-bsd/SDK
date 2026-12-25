#!/bin/sh
# On a Mac: builds our UniformTypeIdentifiers.framework and runs tests/uttype.m against Apple's and against ours.
#   sh tests/uttype.sh OUTDIR [uti_table.json]	(the table: taken from the LaunchServices repository if not given)
# The differences are printed; the test fails when there are more lines than the known one (public.data's MIME type, README).
set -e
OUT="${1:?output directory}"; D="$(cd "$(dirname "$0")" && pwd)"; mkdir -p "$OUT"
TABLE="${2:-$OUT/uti_table.json}"
[ -f "$TABLE" ] || curl -fsSL -o "$TABLE" https://raw.githubusercontent.com/pearOS-bsd/LaunchServices/main/uti_table.json
sh "$D/../build-uttype.sh" "$OUT"
clang -arch x86_64 -fobjc-arc -w "$D/uttype.m" -o "$OUT/uttype" -framework Foundation -framework UniformTypeIdentifiers
"$OUT/uttype" > "$OUT/apple.txt"
WSBSD_UTI_TABLE="$TABLE" DYLD_FRAMEWORK_PATH="$OUT" DYLD_PRINT_LIBRARIES=1 "$OUT/uttype" > "$OUT/ours.txt" 2> "$OUT/libraries.txt"
grep -q "$OUT/UniformTypeIdentifiers.framework" "$OUT/libraries.txt" || { echo "our framework was not loaded"; exit 1; }
diff "$OUT/apple.txt" "$OUT/ours.txt" > "$OUT/diff.txt" || true
cat "$OUT/diff.txt"
different=$(grep -c '^>' "$OUT/diff.txt" || true)
echo "$different of $(wc -l < "$OUT/apple.txt") lines differ"
[ "$different" -le "${ALLOWED:-1}" ]
