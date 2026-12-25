# SDK

The compatibility frameworks and headers that sources written for the Mac are built against on FreeBSD: `libwsbsdcompat` (`src/`, `include/`, `modules/`), CoreWLAN / CoreWiFi, UserNotifications, XPC, the list of frameworks (`frameworks.list`), the generators and the preferences tool (`defaults/`); the decompiled Foundation classes moved to the `Foundation` repository.

## UniformTypeIdentifiers

`UTType` lives in `src/UTI.m` (table, dynamic identifiers, public class, coding) and `src/UTIPrivate.m` (the underscored members that `libswiftUniformTypeIdentifiers` sends: lookups by identifier, constant index, HFS code, Bluetooth ids, device model and enclosure colour, the file at a URL, declarations, kind strings, enclosure colours). `build-compat.sh` compiles them into the ELF `libwsbsdcompat`; `build-uttype.sh` builds them on a Mac as a Mach-O `UniformTypeIdentifiers.framework` with Apple's export names (constants in `src/UTIConstants.h`, taken from macOS 26.7.2). The table is `uti_table.json` of the LaunchServices repository (`WSBSD_UTI_TABLE` names another path).

`sh tests/uttype.sh OUTDIR` runs `tests/uttype.m` against Apple's framework and against ours on the same Mac and compares the output (CI: `.github/workflows/uttype.yml`). Known differences from Apple:

* `public.data` lists its MIME type in `tags`; Apple's lists no tags for it.
* Kind strings and translations: the system takes them from applications' document claims in Launch Services; here the kind is the description, and a text that `CoreTypes.bundle/.../InfoPlist.loctable` lacks stays English. Without that file every description is English.
* `referenceURL`, `referenceAccessoryURL` and `version` are nil; there are no promise files (`_typeOfPromiseAtFileURL:` always fails as Apple's does for an ordinary file); the current enclosure colour is absent.
* `_setDefaultHandlerToApplicationRecord:` calls `LSSetDefaultRoleHandlerForContentType`; not tested.
