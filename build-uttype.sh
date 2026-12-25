#!/bin/sh
# UniformTypeIdentifiers.framework as Mach-O, built on a Mac (or CI) with Apple's compiler: sh sdk/build-uttype.sh OUTDIR
#   OUTDIR/UniformTypeIdentifiers.framework, install name and compatibility version of Apple's; the table it reads is
#   launchservices/uti_table.json (installed in CoreTypes.bundle; WSBSD_UTI_TABLE names another one).
set -e
OUT="${1:?output directory}"; D="$(cd "$(dirname "$0")" && pwd)"
V="$OUT/UniformTypeIdentifiers.framework/Versions/A"; mkdir -p "$V" "$OUT/include/UniformTypeIdentifiers"
cp "$D/include/UniformTypeIdentifiers/UniformTypeIdentifiers.h" "$OUT/include/UniformTypeIdentifiers/"
# Apple's export names: the classes, the tag classes and the constants (the C API of UTType.h is CoreServices' on the Mac and stays inside)
{ for c in UTType _UTConstantType; do echo "_OBJC_CLASS_\$_$c"; echo "_OBJC_METACLASS_\$_$c"; done
  for c in FilenameExtension MIMEType; do echo "_UTTagClass$c"; done
  for c in BluetoothVendorProductID DeviceModelCode HFSTypeCode PasteboardType; do echo "__UTTagClass$c"; done
  echo __UTHardwareColorGetCurrentEnclosureColor
  sed -n 's/^.X(\([A-Za-z0-9_]*\),.*/_\1/p' "$D/src/UTIConstants.h"; } > "$OUT/exports.txt"
clang -dynamiclib -arch x86_64 -mmacosx-version-min=14.0 -fobjc-arc -fblocks -Wall -Wno-deprecated-declarations -Wno-objc-protocol-method-implementation \
	-Wno-incomplete-implementation -Wl,-exported_symbols_list,"$OUT/exports.txt" -Wl,-no_warn_inits -I"$OUT/include" \
	-install_name /System/Library/Frameworks/UniformTypeIdentifiers.framework/Versions/A/UniformTypeIdentifiers \
	-compatibility_version 1.0.0 -current_version 1.0.0 -framework Foundation -framework CoreFoundation \
	-o "$V/UniformTypeIdentifiers" "$D/src/UTI.m" "$D/src/UTIPrivate.m" "$D/src/UTIExports.m"
ln -sfn A "$OUT/UniformTypeIdentifiers.framework/Versions/Current"
ln -sfn Versions/Current/UniformTypeIdentifiers "$OUT/UniformTypeIdentifiers.framework/UniformTypeIdentifiers"
codesign -f -s - "$V/UniformTypeIdentifiers"
