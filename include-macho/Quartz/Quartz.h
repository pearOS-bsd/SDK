/* <Quartz/Quartz.h> for the Mach-O build: the umbrella of the SDK repository, plus the hand-written declaration of QLPreviewView (QuickLookUI, documented API). */
#include_next <Quartz/Quartz.h>
@class QLPreviewView;
typedef NS_ENUM(NSUInteger, QLPreviewViewStyle) { QLPreviewViewStyleNormal = 0, QLPreviewViewStyleCompact = 1 };
@interface QLPreviewView : NSView
- (instancetype)initWithFrame:(NSRect)frame style:(QLPreviewViewStyle)style;
@property (strong) id previewItem;
@property BOOL autostarts;
@property BOOL shouldCloseWithWindow;
- (void)close;
@end
