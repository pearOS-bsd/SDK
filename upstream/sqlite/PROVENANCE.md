# sqlite3.h

* What: `sqlite3.h`, the public interface of SQLite 3.54.1 (`SQLITE_VERSION_NUMBER 3054001`), unmodified.
* Where from: the header of the FreeBSD package `sqlite3-3.54.1,1` (`/usr/local/include/sqlite3.h`), from sqlite.org.
* Licence: public domain.  The header says "The author disclaims copyright to this source code" (SQLite's dedication to the public domain); nothing here is Apple's.
* Used for: `apps/common/build-bsd-generic.sh` puts this directory in the header path of the Mach-O build, because Apple's `/usr/lib/libsqlite3.dylib` (what the programs bind to at run time on pearOS) has the same interface as upstream SQLite and the open header tree of the build has no `sqlite3.h`.
