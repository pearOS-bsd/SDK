/* <ImageCaptureCore/ImageCaptureCore.h> for the Mach-O build: HAND-WRITTEN declarations of the public ImageCaptureCore (ICDeviceBrowser, ICDevice) API that the applications of the apps repository use, written from the documented API (Apple's header is not
 * open).  The implementation is the Mac's framework that dyld loads at run time; every signature here must be the documented one.  Only what an application uses is declared. */
#import <Foundation/Foundation.h>
typedef NS_OPTIONS(NSUInteger, ICDeviceTypeMask) { ICDeviceTypeMaskCamera = 0x00000001, ICDeviceTypeMaskScanner = 0x00000002 };
typedef NS_OPTIONS(NSUInteger, ICDeviceLocationTypeMask) { ICDeviceLocationTypeMaskLocal = 0x00000100, ICDeviceLocationTypeMaskShared = 0x00000200, ICDeviceLocationTypeMaskBonjour = 0x00000400,
	ICDeviceLocationTypeMaskBluetooth = 0x00000800, ICDeviceLocationTypeMaskRemote = 0x0000FE00 };
typedef NS_ENUM(NSUInteger, ICDeviceType) { ICDeviceTypeCamera = 0x00000001, ICDeviceTypeScanner = 0x00000002 };
@class ICDevice, ICDeviceBrowser;
@interface ICDevice : NSObject
@property (readonly, copy) NSString *name;
@property (readonly) ICDeviceType type;
@property (readonly, copy) NSString *UUIDString;
@property (readonly, copy) NSString *productKind;
@property (readonly, getter=isRemote) BOOL remote;
@end
@protocol ICDeviceBrowserDelegate <NSObject>
@required
- (void)deviceBrowser:(ICDeviceBrowser *)browser didAddDevice:(ICDevice *)device moreComing:(BOOL)moreComing;
- (void)deviceBrowser:(ICDeviceBrowser *)browser didRemoveDevice:(ICDevice *)device moreGoing:(BOOL)moreGoing;
@end
@interface ICDeviceBrowser : NSObject
@property (assign) id<ICDeviceBrowserDelegate> delegate;
@property ICDeviceTypeMask browsedDeviceTypeMask;
@property (readonly, copy) NSArray<ICDevice *> *devices;
@property (readonly, getter=isBrowsing) BOOL browsing;
- (void)start;
- (void)stop;
@end
