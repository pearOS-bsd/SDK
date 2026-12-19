# CUPS public headers

* What: `cups/*.h` of Apple's CUPS (`cups.h`, `ppd.h`, `ipp.h`, `http.h`, `array.h`, ...), unmodified.
* Where from: https://github.com/apple/cups, commit `a8968fc4257322b1e4e191c4bccedea98d7b053e` (2023-10-27, the last commit of the Apple repository).
* Licence: Apache-2.0 with the GPL2/LGPL2 linking exception for the CUPS library (`LICENSE`, `NOTICE`); only headers, which are Apache-2.0, are used.
* Used for: the Mach-O build of Add Printer (`apps/addprinter`); the program binds at run time to the Mac's `/usr/lib/libcups.2.dylib`.
