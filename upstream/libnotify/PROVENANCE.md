# Libnotify public headers

* What: `notify.h` and `notify_keys.h`, unmodified.
* Where from: https://github.com/apple-oss-distributions/Libnotify, commit `715d461778f6b93c821d99390a0078bd6f6d8c04` (read 2026-12-19).
* Licence: APSL 2.0 (`APPLE_LICENSE`).
* Used for: the Mach-O build of Power Chime (`apps/powerchime`); it binds at run time to the Mac's `libnotify` (part of libSystem), `common/build-bsd-generic.sh` puts this directory on the header path.
