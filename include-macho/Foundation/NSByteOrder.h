/* <Foundation/NSByteOrder.h> for the Mach-O build of the pearOS applications.  Written by us from the documented API of NSByteOrder.h.
 *
 * Apple's header defines every NSSwap*, NSConvert* and NSHostByteOrder function as an inline function: Foundation exports NO symbol for them.  The open Foundation header of the build tree
 * (ravynOS) declares them as exported functions, so a program built against it imports `_NSSwapHostIntToLittle` and dyld aborts it at start ("symbol not found in flat namespace"; Character
 * Palette, found 2026-12-19 on the first run of the applications built on FreeBSD).  This file comes first on the search path and has the same names as inline functions.
 * Only little-endian hosts exist (x86_64, arm64). */
#ifndef PEAROS_NSBYTEORDER_H
#define PEAROS_NSBYTEORDER_H
#include <stdint.h>
#include <string.h>
#include <Foundation/NSObjCRuntime.h>

enum { NS_UnknownByteOrder = 0, NS_LittleEndian = 1, NS_BigEndian = 2 };

typedef struct { uint32_t v; } NSSwappedFloat;
typedef struct { uint64_t v; } NSSwappedDouble;

#define PEAR_BO static inline __attribute__((always_inline, unused))

PEAR_BO long NSHostByteOrder(void) { return NS_LittleEndian; }

PEAR_BO unsigned short NSSwapShort(unsigned short x) { return __builtin_bswap16(x); }
PEAR_BO unsigned int NSSwapInt(unsigned int x) { return __builtin_bswap32(x); }
PEAR_BO unsigned long NSSwapLong(unsigned long x) { return __builtin_bswap64(x); }
PEAR_BO unsigned long long NSSwapLongLong(unsigned long long x) { return __builtin_bswap64(x); }
PEAR_BO NSSwappedFloat NSSwapFloat(NSSwappedFloat x) { x.v = __builtin_bswap32(x.v); return x; }
PEAR_BO NSSwappedDouble NSSwapDouble(NSSwappedDouble x) { x.v = __builtin_bswap64(x.v); return x; }

PEAR_BO NSSwappedFloat NSConvertHostFloatToSwapped(float x) { NSSwappedFloat r; memcpy(&r.v, &x, 4); return r; }
PEAR_BO float NSConvertSwappedFloatToHost(NSSwappedFloat x) { float r; memcpy(&r, &x.v, 4); return r; }
PEAR_BO NSSwappedDouble NSConvertHostDoubleToSwapped(double x) { NSSwappedDouble r; memcpy(&r.v, &x, 8); return r; }
PEAR_BO double NSConvertSwappedDoubleToHost(NSSwappedDouble x) { double r; memcpy(&r, &x.v, 8); return r; }

PEAR_BO unsigned short NSSwapBigShortToHost(unsigned short x) { return NSSwapShort(x); }
PEAR_BO unsigned int NSSwapBigIntToHost(unsigned int x) { return NSSwapInt(x); }
PEAR_BO unsigned long NSSwapBigLongToHost(unsigned long x) { return NSSwapLong(x); }
PEAR_BO unsigned long long NSSwapBigLongLongToHost(unsigned long long x) { return NSSwapLongLong(x); }
PEAR_BO double NSSwapBigDoubleToHost(NSSwappedDouble x) { return NSConvertSwappedDoubleToHost(NSSwapDouble(x)); }
PEAR_BO float NSSwapBigFloatToHost(NSSwappedFloat x) { return NSConvertSwappedFloatToHost(NSSwapFloat(x)); }
PEAR_BO unsigned short NSSwapHostShortToBig(unsigned short x) { return NSSwapShort(x); }
PEAR_BO unsigned int NSSwapHostIntToBig(unsigned int x) { return NSSwapInt(x); }
PEAR_BO unsigned long NSSwapHostLongToBig(unsigned long x) { return NSSwapLong(x); }
PEAR_BO unsigned long long NSSwapHostLongLongToBig(unsigned long long x) { return NSSwapLongLong(x); }
PEAR_BO NSSwappedDouble NSSwapHostDoubleToBig(double x) { return NSSwapDouble(NSConvertHostDoubleToSwapped(x)); }
PEAR_BO NSSwappedFloat NSSwapHostFloatToBig(float x) { return NSSwapFloat(NSConvertHostFloatToSwapped(x)); }

PEAR_BO unsigned short NSSwapLittleShortToHost(unsigned short x) { return x; }
PEAR_BO unsigned int NSSwapLittleIntToHost(unsigned int x) { return x; }
PEAR_BO unsigned long NSSwapLittleLongToHost(unsigned long x) { return x; }
PEAR_BO unsigned long long NSSwapLittleLongLongToHost(unsigned long long x) { return x; }
PEAR_BO double NSSwapLittleDoubleToHost(NSSwappedDouble x) { return NSConvertSwappedDoubleToHost(x); }
PEAR_BO float NSSwapLittleFloatToHost(NSSwappedFloat x) { return NSConvertSwappedFloatToHost(x); }
PEAR_BO unsigned short NSSwapHostShortToLittle(unsigned short x) { return x; }
PEAR_BO unsigned int NSSwapHostIntToLittle(unsigned int x) { return x; }
PEAR_BO unsigned long NSSwapHostLongToLittle(unsigned long x) { return x; }
PEAR_BO unsigned long long NSSwapHostLongLongToLittle(unsigned long long x) { return x; }
PEAR_BO NSSwappedDouble NSSwapHostDoubleToLittle(double x) { return NSConvertHostDoubleToSwapped(x); }
PEAR_BO NSSwappedFloat NSSwapHostFloatToLittle(float x) { return NSConvertHostFloatToSwapped(x); }

#undef PEAR_BO
#endif
