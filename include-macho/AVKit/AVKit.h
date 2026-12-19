/* <AVKit/AVKit.h> for the Mach-O build: HAND-WRITTEN declarations of the public AVKit API that the applications use (QuickTime Player's player view), from the documented API; Apple's header
 * is not open.  The implementation is the Mac's AVKit that dyld loads at run time. */
#import <Cocoa/Cocoa.h>
#import <AVFoundation/AVFoundation.h>
typedef NS_ENUM(NSInteger, AVPlayerViewControlsStyle) { AVPlayerViewControlsStyleNone = 0, AVPlayerViewControlsStyleInline = 1, AVPlayerViewControlsStyleFloating = 2, AVPlayerViewControlsStyleMinimal = 3, AVPlayerViewControlsStyleDefault = AVPlayerViewControlsStyleInline };
@interface AVPlayerView : NSView
@property (strong) AVPlayer *player;
@property AVPlayerViewControlsStyle controlsStyle;
@property (copy) AVLayerVideoGravity videoGravity;
@property BOOL showsFullScreenToggleButton;
@property BOOL allowsPictureInPicturePlayback;
@property (readonly, getter=isReadyForDisplay) BOOL readyForDisplay;
@property (readonly) NSRect videoBounds;
@property (readonly) BOOL canBeginTrimming;
- (void)beginTrimmingWithCompletionHandler:(void (^)(NSInteger result))handler;
@end
