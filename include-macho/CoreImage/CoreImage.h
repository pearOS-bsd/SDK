/* <CoreImage/CoreImage.h> for the Mach-O build: HAND-WRITTEN declarations of the public Core Image API that the applications use (Photo Booth: filters on camera frames), from the documented API;
 * Apple's header is not open.  The implementation is the Mac's CoreImage that dyld loads at run time. */
#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
typedef struct __CVBuffer *CVBufferRef;
typedef CVBufferRef CVImageBufferRef;
extern NSString *const kCIInputImageKey, *const kCIInputColorKey, *const kCIOutputImageKey, *const kCIInputRadiusKey, *const kCIInputIntensityKey, *const kCIInputScaleKey;
@class CIImage, CIFilter, CIContext, CIColor;
@interface CIColor : NSObject <NSSecureCoding, NSCopying>
+ (instancetype)colorWithRed:(CGFloat)r green:(CGFloat)g blue:(CGFloat)b alpha:(CGFloat)a;
+ (instancetype)colorWithRed:(CGFloat)r green:(CGFloat)g blue:(CGFloat)b;
+ (instancetype)colorWithCGColor:(CGColorRef)c;
@end
@interface CIImage : NSObject <NSSecureCoding, NSCopying>
+ (CIImage *)imageWithCGImage:(CGImageRef)image;
+ (CIImage *)imageWithCVImageBuffer:(CVImageBufferRef)imageBuffer;
+ (CIImage *)imageWithData:(NSData *)data;
+ (CIImage *)imageWithContentsOfURL:(NSURL *)url;
- (instancetype)initWithCGImage:(CGImageRef)image;
- (instancetype)initWithCVImageBuffer:(CVImageBufferRef)imageBuffer;
@property (readonly) CGRect extent;
- (CIImage *)imageByApplyingTransform:(CGAffineTransform)matrix;
- (CIImage *)imageByApplyingFilter:(NSString *)filterName withInputParameters:(NSDictionary<NSString *, id> *)params;
- (CIImage *)imageByApplyingFilter:(NSString *)filterName;
- (CIImage *)imageByCroppingToRect:(CGRect)rect;
- (CIImage *)imageByClampingToExtent;
@end
@interface CIFilter : NSObject <NSSecureCoding, NSCopying>
+ (CIFilter *)filterWithName:(NSString *)name;
+ (CIFilter *)filterWithName:(NSString *)name withInputParameters:(NSDictionary<NSString *, id> *)params;
@property (readonly, nullable) CIImage *outputImage;
- (void)setValue:(id)value forKey:(NSString *)key;
- (void)setDefaults;
@end
@interface CIContext : NSObject
+ (CIContext *)context;
+ (CIContext *)contextWithOptions:(NSDictionary<NSString *, id> *)options;
- (CGImageRef)createCGImage:(CIImage *)image fromRect:(CGRect)fromRect;
- (void)drawImage:(CIImage *)image inRect:(CGRect)inRect fromRect:(CGRect)fromRect;
- (void)render:(CIImage *)image toCVPixelBuffer:(CVImageBufferRef)buffer;
@end
