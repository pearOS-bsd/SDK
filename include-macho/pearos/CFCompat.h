/* The CoreFoundation macros that Apple's public framework headers use and the open CoreFoundation headers of the build lack: the one-argument CF_ENUM (`CF_ENUM(OSStatus) { ... }`, a fixed
 * underlying type without a name) and the nullability brackets.  Force-included by apps/common/build-bsd-generic.sh before any framework header. */
#include <CoreFoundation/CFBase.h>
#ifndef CF_ASSUME_NONNULL_BEGIN
#define CF_ASSUME_NONNULL_BEGIN
#define CF_ASSUME_NONNULL_END
#endif
#ifndef CF_IMPLICIT_BRIDGING_ENABLED
#define CF_IMPLICIT_BRIDGING_ENABLED
#define CF_IMPLICIT_BRIDGING_DISABLED
#endif
#ifndef CF_PEAR_ENUM_PICK
#define CF_PEAR_ENUM_PICK(_1, _2, NAME, ...) NAME
#define CF_PEAR_ENUM_2(_type, _name) enum _name : _type _name; enum _name : _type
#define CF_PEAR_ENUM_1(_type) enum : _type
#undef CF_ENUM
#define CF_ENUM(...) CF_PEAR_ENUM_PICK(__VA_ARGS__, CF_PEAR_ENUM_2, CF_PEAR_ENUM_1)(__VA_ARGS__)
#endif
#ifndef _Nullable
#define _Nullable
#define _Nonnull
#define _Null_unspecified
#endif
#include <Availability.h>
/* the annotations of Apple's framework headers that the open Availability.h / CoreFoundation / Foundation headers do not define: they only describe, the compiler needs none of them */
#define PEAR_EMPTY_MACRO(m, ...)
#ifndef __SPI_DEPRECATED_WITH_REPLACEMENT
#define __SPI_DEPRECATED_WITH_REPLACEMENT(...)
#endif
#ifndef __SPI_DEPRECATED
#define __SPI_DEPRECATED(...)
#endif
#ifndef __API_UNAVAILABLE
#define __API_UNAVAILABLE(...)
#endif
#ifndef API_AVAILABLE
#define API_AVAILABLE(...)
#endif
#ifndef API_UNAVAILABLE
#define API_UNAVAILABLE(...)
#endif
#ifndef API_DEPRECATED
#define API_DEPRECATED(...)
#endif
#ifndef API_DEPRECATED_WITH_REPLACEMENT
#define API_DEPRECATED_WITH_REPLACEMENT(...)
#endif
#ifndef CF_BRIDGED_TYPE
#define CF_BRIDGED_TYPE(T)
#endif
#ifndef CF_BRIDGED_MUTABLE_TYPE
#define CF_BRIDGED_MUTABLE_TYPE(T)
#endif
#ifndef CF_RELATED_TYPE
#define CF_RELATED_TYPE(T,C,I)
#endif
#ifndef CF_SWIFT_UNAVAILABLE
#define CF_SWIFT_UNAVAILABLE(...)
#endif
#ifndef CF_SWIFT_NAME
#define CF_SWIFT_NAME(...)
#endif
#ifndef CF_REFINED_FOR_SWIFT
#define CF_REFINED_FOR_SWIFT
#endif
#ifndef CF_RETURNS_RETAINED
#define CF_RETURNS_RETAINED
#define CF_RETURNS_NOT_RETAINED
#define CF_CONSUMED
#endif
#ifndef CF_ENUM_DEPRECATED
#define CF_ENUM_DEPRECATED(...)
#endif
#ifndef CF_ENUM_AVAILABLE
#define CF_ENUM_AVAILABLE(...)
#endif
#ifndef NS_REFINED_FOR_SWIFT
#define NS_REFINED_FOR_SWIFT
#endif
#ifndef NS_SWIFT_UI_ACTOR
#define NS_SWIFT_UI_ACTOR
#endif
#ifndef NS_SWIFT_SENDABLE
#define NS_SWIFT_SENDABLE
#endif
#ifndef NS_SWIFT_NONISOLATED
#define NS_SWIFT_NONISOLATED
#endif
#ifndef NS_SWIFT_UNAVAILABLE
#define NS_SWIFT_UNAVAILABLE(...)
#endif
#ifndef NS_SWIFT_NAME
#define NS_SWIFT_NAME(...)
#endif
#ifndef NS_SWIFT_ASYNC_NAME
#define NS_SWIFT_ASYNC_NAME(...)
#define NS_SWIFT_ASYNC(...)
#define NS_SWIFT_ASYNC_THROWS_ON_FALSE(...)
#endif
#ifndef NS_NOESCAPE
#define NS_NOESCAPE __attribute__((noescape))
#endif
#ifndef NS_UNAVAILABLE
#define NS_UNAVAILABLE
#endif
#ifndef NS_DESIGNATED_INITIALIZER
#define NS_DESIGNATED_INITIALIZER
#endif
#ifndef NS_REQUIRES_SUPER
#define NS_REQUIRES_SUPER
#endif
#ifndef NS_ASSUME_NONNULL_BEGIN
#define NS_ASSUME_NONNULL_BEGIN
#define NS_ASSUME_NONNULL_END
#endif
#ifndef NS_ERROR_ENUM
#define NS_ERROR_ENUM(_domain, _name) enum _name : NSInteger _name; enum _name : NSInteger
#endif
#ifndef NS_TYPED_ENUM
#define NS_TYPED_ENUM
#define NS_TYPED_EXTENSIBLE_ENUM
#endif
#ifndef NS_SECURE_COPYING
#define NS_SECURE_COPYING
#endif

/* availability attributes only describe; the open CoreFoundation versions of these macros expand to names (__NSi_10_15) that nothing defines */
#undef CF_AVAILABLE
#undef CF_AVAILABLE_MAC
#undef CF_AVAILABLE_IOS
#undef CF_DEPRECATED
#undef CF_DEPRECATED_MAC
#undef CF_DEPRECATED_IOS
#undef CF_ENUM_AVAILABLE
#undef CF_ENUM_DEPRECATED
#undef CF_ENUM_AVAILABLE_MAC
#undef CF_ENUM_DEPRECATED_MAC
#define CF_AVAILABLE(...)
#define CF_AVAILABLE_MAC(...)
#define CF_AVAILABLE_IOS(...)
#define CF_DEPRECATED(...)
#define CF_DEPRECATED_MAC(...)
#define CF_DEPRECATED_IOS(...)
#define CF_ENUM_AVAILABLE(...)
#define CF_ENUM_DEPRECATED(...)
#define CF_ENUM_AVAILABLE_MAC(...)
#define CF_ENUM_DEPRECATED_MAC(...)
#ifndef CF_STRING_ENUM
#define CF_STRING_ENUM
#define CF_EXTENSIBLE_STRING_ENUM
#endif
#ifndef CF_SWIFT_BRIDGED_TYPEDEF
#define CF_SWIFT_BRIDGED_TYPEDEF
#endif
#ifndef CF_NOESCAPE
#define CF_NOESCAPE __attribute__((noescape))
#endif

#undef __OSX_AVAILABLE_STARTING
#undef __OSX_AVAILABLE_BUT_DEPRECATED
#undef __OSX_AVAILABLE_BUT_DEPRECATED_MSG
#undef __OSX_AVAILABLE
#undef __OSX_DEPRECATED
#define __OSX_AVAILABLE_STARTING(...)
#define __OSX_AVAILABLE_BUT_DEPRECATED(...)
#define __OSX_AVAILABLE_BUT_DEPRECATED_MSG(...)
#define __OSX_AVAILABLE(...)
#define __OSX_DEPRECATED(...)
#ifndef CF_CLOSED_ENUM
#define CF_CLOSED_ENUM(...) CF_ENUM(__VA_ARGS__)
#define CF_OPTIONS_PEAR_UNUSED
#endif
#ifndef __nullable
#define __nullable
#define __nonnull
#define __null_unspecified
#endif

#ifndef NS_HEADER_AUDIT_BEGIN
#define NS_HEADER_AUDIT_BEGIN(...)
#define NS_HEADER_AUDIT_END(...)
#endif
