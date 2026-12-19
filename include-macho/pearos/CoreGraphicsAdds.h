/* Public CoreGraphics API that the open CoreGraphics headers of the build (ravynOS', from dyld/tools/sdk) do not declare; the implementations are the Mac's CoreGraphics.  Declarations only. */
#import <CoreGraphics/CoreGraphics.h>
extern const CFStringRef kCGColorSpaceITUR_2020, kCGColorSpaceGenericLab, kCGColorSpaceExtendedSRGB, kCGColorSpaceDisplayP3, kCGColorSpaceLinearSRGB;
typedef uint32_t CGWindowID;
typedef uint32_t CGWindowListOption;
enum { kCGWindowListOptionAll = 0, kCGWindowListOptionOnScreenOnly = 1 << 0, kCGWindowListOptionOnScreenAboveWindow = 1 << 1, kCGWindowListOptionOnScreenBelowWindow = 1 << 2,
	kCGWindowListOptionIncludingWindow = 1 << 3, kCGWindowListExcludeDesktopElements = 1 << 4 };
enum { kCGNullWindowID = 0 };
extern const CFStringRef kCGWindowNumber, kCGWindowStoreType, kCGWindowLayer, kCGWindowBounds, kCGWindowSharingState, kCGWindowAlpha, kCGWindowOwnerPID, kCGWindowMemoryUsage, kCGWindowOwnerName, kCGWindowName, kCGWindowIsOnscreen;
CFArrayRef CGWindowListCopyWindowInfo(CGWindowListOption option, CGWindowID relativeToWindow);
bool CGRectMakeWithDictionaryRepresentation(CFDictionaryRef dict, CGRect *rect);
CGContextRef CGPDFContextCreateWithURL(CFURLRef url, const CGRect *mediaBox, CFDictionaryRef auxiliaryInfo);
void CGPDFContextBeginPage(CGContextRef context, CFDictionaryRef pageInfo);
void CGPDFContextEndPage(CGContextRef context);
void CGPDFContextClose(CGContextRef context);

typedef uint32_t CGWindowImageOption;
enum { kCGWindowImageDefault = 0, kCGWindowImageBoundsIgnoreFraming = 1 << 0, kCGWindowImageShouldBeOpaque = 1 << 1, kCGWindowImageOnlyShadows = 1 << 2, kCGWindowImageBestResolution = 1 << 3, kCGWindowImageNominalResolution = 1 << 4 };

/* ImageIO property keys */
extern const CFStringRef kCGImagePropertyExifDictionary, kCGImagePropertyExifDateTimeOriginal, kCGImagePropertyExifDateTimeDigitized, kCGImageSourceCreateThumbnailFromImageAlways,
	kCGImageSourceCreateThumbnailFromImageIfAbsent, kCGImageSourceThumbnailMaxPixelSize, kCGImageSourceCreateThumbnailWithTransform, kCGImagePropertyPixelWidth, kCGImagePropertyPixelHeight, kCGImagePropertyOrientation;

/* ImageIO and CoreText functions the open headers lack */
CGImageRef CGImageSourceCreateThumbnailAtIndex(CGImageSourceRef isrc, size_t index, CFDictionaryRef options);
#ifndef PEAR_CTFONTREF
#define PEAR_CTFONTREF
typedef const struct __CTFont *CTFontRef;
#endif
CTFontRef CTFontCreateForString(CTFontRef currentFont, CFStringRef string, CFRange range);
