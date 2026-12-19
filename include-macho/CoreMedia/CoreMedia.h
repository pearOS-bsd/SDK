/* <CoreMedia/CoreMedia.h> for the Mach-O build: HAND-WRITTEN declarations of the public CoreMedia / CoreVideo API that the applications use, from the documented API (Apple's header is not
 * open).  CMTime is the documented struct (value, timescale, flags, epoch).  The implementation is the Mac's CoreMedia that dyld loads at run time. */
#import <CoreFoundation/CoreFoundation.h>
#import <CoreGraphics/CoreGraphics.h>

typedef int64_t CMTimeValue;
typedef int32_t CMTimeScale;
typedef int64_t CMTimeEpoch;
typedef uint32_t CMTimeFlags;
enum { kCMTimeFlags_Valid = 1UL << 0, kCMTimeFlags_HasBeenRounded = 1UL << 1, kCMTimeFlags_PositiveInfinity = 1UL << 2, kCMTimeFlags_NegativeInfinity = 1UL << 3, kCMTimeFlags_Indefinite = 1UL << 4 };
typedef struct { CMTimeValue value; CMTimeScale timescale; CMTimeFlags flags; CMTimeEpoch epoch; } CMTime;
typedef struct { CMTime start; CMTime duration; } CMTimeRange;
extern const CMTime kCMTimeInvalid, kCMTimeIndefinite, kCMTimePositiveInfinity, kCMTimeNegativeInfinity, kCMTimeZero;
CMTime CMTimeMake(int64_t value, int32_t timescale);
CMTime CMTimeMakeWithSeconds(Float64 seconds, int32_t preferredTimescale);
Float64 CMTimeGetSeconds(CMTime time);
CMTime CMTimeAdd(CMTime addend1, CMTime addend2);
CMTime CMTimeSubtract(CMTime minuend, CMTime subtrahend);
int32_t CMTimeCompare(CMTime time1, CMTime time2);
static inline Boolean CMTIME_IS_VALID(CMTime t) { return (t.flags & kCMTimeFlags_Valid) != 0; }
static inline Boolean CMTIME_IS_INDEFINITE(CMTime t) { return CMTIME_IS_VALID(t) && (t.flags & kCMTimeFlags_Indefinite) != 0; }
static inline Boolean CMTIME_IS_NUMERIC(CMTime t) { return (t.flags & (kCMTimeFlags_Valid | kCMTimeFlags_PositiveInfinity | kCMTimeFlags_NegativeInfinity | kCMTimeFlags_Indefinite)) == kCMTimeFlags_Valid; }
typedef struct opaqueCMSampleBuffer *CMSampleBufferRef;
typedef struct __CVBuffer *CVBufferRef;
typedef CVBufferRef CVImageBufferRef;
typedef CVImageBufferRef CVPixelBufferRef;
CVImageBufferRef CMSampleBufferGetImageBuffer(CMSampleBufferRef sbuf);
CMTimeRange CMTimeRangeFromTimeToTime(CMTime start, CMTime end);
CMTimeRange CMTimeRangeMake(CMTime start, CMTime duration);
