/* AppKit declarations for the Mach-O build of pearOS applications (clang -target x86_64-apple-macosx + ld64.lld, apps/common/build-bsd-generic.sh).
 * DECLARATIONS ONLY: the implementations are the Mac's AppKit that dyld loads at run time, so every signature, type and constant here has to be exactly the one Apple documents (the
 * compiler turns them into the calls: a wrong argument type is a wrong call).  Written by us from the public API documentation and the behaviour of the frameworks; no file of Apple's
 * is copied.  Only the API that the applications of the apps repository use is here: a name that is missing is added, not guessed.  See README.md of this directory. */
#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <pearos/FoundationAdds.h>
#import <pearos/CoreGraphicsAdds.h>
#import <QuartzCore/QuartzCore.h>
#if __has_include(<Security/AuthorizationTags.h>)
#import <Security/AuthorizationTags.h>
#endif

#ifndef NS_ASSUME_NONNULL_BEGIN
#define NS_ASSUME_NONNULL_BEGIN
#define NS_ASSUME_NONNULL_END
#endif

@class NSApplication, NSWindow, NSView, NSViewController, NSResponder, NSScreen, NSMenu, NSMenuItem, NSEvent, NSColor, NSFont, NSImage, NSImageRep, NSBitmapImageRep, NSCursor, NSPasteboard;
@class NSControl, NSButton, NSButtonCell, NSCell, NSTextField, NSTextFieldCell, NSSecureTextField, NSSearchField, NSImageView, NSBox, NSScrollView, NSClipView, NSScroller, NSSlider, NSStepper, NSSwitch;
@class NSTableView, NSTableColumn, NSTableRowView, NSTableCellView, NSOutlineView, NSTableHeaderView, NSSplitView, NSSplitViewController, NSSplitViewItem, NSTabView, NSTabViewItem, NSTabViewController;
@class NSToolbar, NSToolbarItem, NSToolbarItemGroup, NSMenuToolbarItem, NSSearchToolbarItem, NSTitlebarAccessoryViewController, NSPopUpButton, NSSegmentedControl, NSProgressIndicator, NSPopover;
@class NSText, NSTextView, NSTextStorage, NSLayoutManager, NSTextContainer, NSParagraphStyle, NSMutableParagraphStyle, NSBezierPath, NSGradient, NSGraphicsContext, NSShadow, NSAppearance;
@class NSWorkspace, NSRunningApplication, NSStatusBar, NSStatusItem, NSDocument, NSDocumentController, NSWindowController, NSAlert, NSPanel, NSOpenPanel, NSSavePanel, NSColorPanel, NSFontManager;
@class NSTrackingArea, NSLayoutConstraint, NSStackView, NSGridView, NSCollectionView, NSVisualEffectView, NSDatePicker, NSComboBox, NSColorWell, NSMatrix, NSRulerView, NSSound, NSNib, NSSharingService;
@protocol NSApplicationDelegate, NSWindowDelegate, NSMenuDelegate, NSMenuItemValidation, NSUserInterfaceValidations, NSTableViewDataSource, NSTableViewDelegate, NSOutlineViewDataSource, NSOutlineViewDelegate;
@protocol NSTextFieldDelegate, NSTextViewDelegate, NSSplitViewDelegate, NSToolbarDelegate, NSTabViewDelegate, NSSearchFieldDelegate, NSDraggingInfo, NSPopoverDelegate, NSSharingServicePickerToolbarItemDelegate;
@protocol NSCollectionViewDataSource, NSCollectionViewDelegate, NSTextDelegate, NSControlTextEditingDelegate, NSDraggingDestination, NSDraggingSource, NSValidatedUserInterfaceItem, NSAccessibility;

@class CIContext, NSPrintInfo, NSTableViewRowAction, NSSharingServicePickerToolbarItem, NSGridCell, NSGridRow, NSGridColumn, NSDockTile, NSCollectionViewItem, NSCollectionViewLayout, NSCollectionViewFlowLayout, NSTextAttachment, CALayer, CIFilter, CAAnimation, NSDraggingSession, NSDraggingItem, NSStoryboard, NSLayoutGuide, NSWindowTabGroup, NSStatusBarButton, UTType, NSAppleEventDescriptor, NSAttributedString, NSAffineTransform;
@protocol NSUserInterfaceItemIdentification <NSObject>
@property (copy) NSString *identifier;
@end
@protocol NSSeguePerforming <NSObject>
@end
@protocol NSAnimatablePropertyContainer <NSObject>
- (instancetype)animator;
@property (copy) NSDictionary<NSString *, id> *animations;
- (id)animationForKey:(NSString *)key;
+ (id)defaultAnimationForKey:(NSString *)key;
@end
typedef NSString *NSPasteboardType;
typedef NSString *NSPasteboardName;
typedef NSString *NSToolbarItemIdentifier;
typedef NSString *NSAppearanceName;
typedef NSString *NSWindowFrameAutosaveName;
typedef NSString *NSAccessibilityRole;
typedef NSString *NSAccessibilitySubrole;
typedef NSString *NSUserInterfaceItemIdentifier;
typedef NSString *NSImageName;
typedef NSString *NSWindowTabbingIdentifier;
typedef NSString *NSToolbarIdentifier;
typedef CGFloat NSFontWeight;
typedef CGFloat NSLayoutPriority;
typedef NSInteger NSWindowLevel;
typedef NSInteger NSModalResponse;
typedef NSInteger NSControlStateValue;
typedef NSUInteger NSEventMask;
typedef NSInteger NSTrackingRectTag;
typedef NSInteger NSToolTipTag;
typedef NSUInteger NSBitmapFormat;
typedef NSUInteger NSWindowNumberListOptions;

typedef NS_ENUM(NSInteger, NSLayoutConstraintOrientation) { NSLayoutConstraintOrientationHorizontal = 0, NSLayoutConstraintOrientationVertical = 1 };
typedef struct __NSModalSession *NSModalSession;
typedef NS_ENUM(NSInteger, NSBackgroundStyle) { NSBackgroundStyleNormal = 0, NSBackgroundStyleEmphasized = 1, NSBackgroundStyleRaised = 2, NSBackgroundStyleLowered = 3 };
typedef struct __CGEvent *CGEventRef;
typedef NSString *NSAttributedStringKey;
typedef NSString *NSRunLoopMode;
/* ---- windows ---- */
typedef NS_OPTIONS(NSUInteger, NSWindowStyleMask) {
	NSWindowStyleMaskBorderless = 0, NSWindowStyleMaskTitled = 1 << 0, NSWindowStyleMaskClosable = 1 << 1, NSWindowStyleMaskMiniaturizable = 1 << 2, NSWindowStyleMaskResizable = 1 << 3,
	NSWindowStyleMaskUtilityWindow = 1 << 4, NSWindowStyleMaskDocModalWindow = 1 << 6, NSWindowStyleMaskNonactivatingPanel = 1 << 7, NSWindowStyleMaskTexturedBackground = 1 << 8,
	NSWindowStyleMaskUnifiedTitleAndToolbar = 1 << 12, NSWindowStyleMaskHUDWindow = 1 << 13, NSWindowStyleMaskFullScreen = 1 << 14, NSWindowStyleMaskFullSizeContentView = 1 << 15
};
enum { NSBorderlessWindowMask = 0, NSTitledWindowMask = 1 << 0, NSClosableWindowMask = 1 << 1, NSMiniaturizableWindowMask = 1 << 2, NSResizableWindowMask = 1 << 3, NSUtilityWindowMask = 1 << 4 };
typedef NS_ENUM(NSUInteger, NSBackingStoreType) { NSBackingStoreRetained = 0, NSBackingStoreNonretained = 1, NSBackingStoreBuffered = 2 };
typedef NS_OPTIONS(NSUInteger, NSWindowCollectionBehavior) {
	NSWindowCollectionBehaviorDefault = 0, NSWindowCollectionBehaviorCanJoinAllSpaces = 1 << 0, NSWindowCollectionBehaviorMoveToActiveSpace = 1 << 1, NSWindowCollectionBehaviorManaged = 1 << 2,
	NSWindowCollectionBehaviorTransient = 1 << 3, NSWindowCollectionBehaviorStationary = 1 << 4, NSWindowCollectionBehaviorParticipatesInCycle = 1 << 5, NSWindowCollectionBehaviorIgnoresCycle = 1 << 6,
	NSWindowCollectionBehaviorFullScreenPrimary = 1 << 7, NSWindowCollectionBehaviorFullScreenAuxiliary = 1 << 8, NSWindowCollectionBehaviorFullScreenNone = 1 << 9,
	NSWindowCollectionBehaviorFullScreenAllowsTiling = 1 << 11, NSWindowCollectionBehaviorFullScreenDisallowsTiling = 1 << 12, NSWindowCollectionBehaviorPrimary = 1 << 16,
	NSWindowCollectionBehaviorAuxiliary = 1 << 17, NSWindowCollectionBehaviorCanJoinAllApplications = 1 << 18
};
typedef NS_ENUM(NSInteger, NSWindowTitleVisibility) { NSWindowTitleVisible = 0, NSWindowTitleHidden = 1 };
typedef NS_ENUM(NSInteger, NSWindowToolbarStyle) { NSWindowToolbarStyleAutomatic = 0, NSWindowToolbarStyleExpanded = 1, NSWindowToolbarStylePreference = 2, NSWindowToolbarStyleUnified = 3, NSWindowToolbarStyleUnifiedCompact = 4 };
typedef NS_ENUM(NSInteger, NSWindowTabbingMode) { NSWindowTabbingModeAutomatic = 0, NSWindowTabbingModePreferred = 1, NSWindowTabbingModeDisallowed = 2 };
typedef NS_ENUM(NSUInteger, NSWindowButton) { NSWindowCloseButton = 0, NSWindowMiniaturizeButton = 1, NSWindowZoomButton = 2, NSWindowToolbarButton = 3, NSWindowDocumentIconButton = 4, NSWindowDocumentVersionsButton = 6, NSWindowFullScreenButton = 7 };
typedef NS_ENUM(NSInteger, NSTitlebarSeparatorStyle) { NSTitlebarSeparatorStyleAutomatic = 0, NSTitlebarSeparatorStyleNone = 1, NSTitlebarSeparatorStyleLine = 2, NSTitlebarSeparatorStyleShadow = 3 };
typedef NS_ENUM(NSInteger, NSWindowOrderingMode) { NSWindowAbove = 1, NSWindowBelow = -1, NSWindowOut = 0 };
typedef NS_OPTIONS(NSUInteger, NSWindowOcclusionState) { NSWindowOcclusionStateVisible = 1 << 1 };
static const NSWindowLevel NSNormalWindowLevel = 0, NSFloatingWindowLevel = 3, NSSubmenuWindowLevel = 3, NSTornOffMenuWindowLevel = 3, NSMainMenuWindowLevel = 24, NSStatusWindowLevel = 25,
	NSModalPanelWindowLevel = 8, NSPopUpMenuWindowLevel = 101, NSScreenSaverWindowLevel = 1000, NSDockWindowLevel = 20;
extern NSString *const NSWindowDidBecomeKeyNotification, *const NSWindowDidResignKeyNotification, *const NSWindowDidBecomeMainNotification, *const NSWindowDidResignMainNotification,
	*const NSWindowWillCloseNotification, *const NSWindowDidResizeNotification, *const NSWindowDidMoveNotification, *const NSWindowDidMiniaturizeNotification, *const NSWindowDidDeminiaturizeNotification,
	*const NSWindowDidChangeScreenNotification, *const NSWindowDidEnterFullScreenNotification, *const NSWindowDidExitFullScreenNotification, *const NSWindowWillEnterFullScreenNotification,
	*const NSWindowWillExitFullScreenNotification, *const NSWindowDidChangeOcclusionStateNotification, *const NSWindowDidChangeBackingPropertiesNotification, *const NSWindowDidExposeNotification;

/* ---- application ---- */
typedef NS_ENUM(NSInteger, NSApplicationActivationPolicy) { NSApplicationActivationPolicyRegular = 0, NSApplicationActivationPolicyAccessory = 1, NSApplicationActivationPolicyProhibited = 2 };
typedef NS_ENUM(NSUInteger, NSApplicationTerminateReply) { NSTerminateCancel = 0, NSTerminateNow = 1, NSTerminateLater = 2 };
typedef NS_ENUM(NSUInteger, NSApplicationDelegateReply) { NSApplicationDelegateReplySuccess = 0, NSApplicationDelegateReplyCancel = 1, NSApplicationDelegateReplyFailure = 2 };
typedef NS_OPTIONS(NSUInteger, NSApplicationPresentationOptions) { NSApplicationPresentationDefault = 0, NSApplicationPresentationAutoHideDock = 1 << 0, NSApplicationPresentationHideDock = 1 << 1,
	NSApplicationPresentationAutoHideMenuBar = 1 << 2, NSApplicationPresentationHideMenuBar = 1 << 3 };
typedef NS_OPTIONS(NSUInteger, NSApplicationActivationOptions) { NSApplicationActivateAllWindows = 1 << 0, NSApplicationActivateIgnoringOtherApps = 1 << 1 };
typedef NS_ENUM(NSInteger, NSRequestUserAttentionType) { NSCriticalRequest = 0, NSInformationalRequest = 10 };
extern NSString *const NSApplicationDidFinishLaunchingNotification, *const NSApplicationDidBecomeActiveNotification, *const NSApplicationDidResignActiveNotification, *const NSApplicationWillTerminateNotification,
	*const NSApplicationDidChangeScreenParametersNotification, *const NSApplicationWillFinishLaunchingNotification, *const NSApplicationDidHideNotification, *const NSApplicationDidUnhideNotification;
extern const double NSAppKitVersionNumber;
extern NSApplication *NSApp;

/* ---- events ---- */
typedef NS_OPTIONS(NSUInteger, NSEventModifierFlags) {
	NSEventModifierFlagCapsLock = 1 << 16, NSEventModifierFlagShift = 1 << 17, NSEventModifierFlagControl = 1 << 18, NSEventModifierFlagOption = 1 << 19, NSEventModifierFlagCommand = 1 << 20,
	NSEventModifierFlagNumericPad = 1 << 21, NSEventModifierFlagHelp = 1 << 22, NSEventModifierFlagFunction = 1 << 23, NSEventModifierFlagDeviceIndependentFlagsMask = 0xffff0000UL
};
enum { NSAlphaShiftKeyMask = 1 << 16, NSShiftKeyMask = 1 << 17, NSControlKeyMask = 1 << 18, NSAlternateKeyMask = 1 << 19, NSCommandKeyMask = 1 << 20, NSNumericPadKeyMask = 1 << 21, NSFunctionKeyMask = 1 << 23, NSDeviceIndependentModifierFlagsMask = 0xffff0000UL };
typedef NS_ENUM(NSUInteger, NSEventType) {
	NSEventTypeLeftMouseDown = 1, NSEventTypeLeftMouseUp = 2, NSEventTypeRightMouseDown = 3, NSEventTypeRightMouseUp = 4, NSEventTypeMouseMoved = 5, NSEventTypeLeftMouseDragged = 6,
	NSEventTypeRightMouseDragged = 7, NSEventTypeMouseEntered = 8, NSEventTypeMouseExited = 9, NSEventTypeKeyDown = 10, NSEventTypeKeyUp = 11, NSEventTypeFlagsChanged = 12,
	NSEventTypeAppKitDefined = 13, NSEventTypeSystemDefined = 14, NSEventTypeApplicationDefined = 15, NSEventTypePeriodic = 16, NSEventTypeCursorUpdate = 17, NSEventTypeScrollWheel = 22,
	NSEventTypeTabletPoint = 23, NSEventTypeTabletProximity = 24, NSEventTypeOtherMouseDown = 25, NSEventTypeOtherMouseUp = 26, NSEventTypeOtherMouseDragged = 27, NSEventTypeGesture = 29,
	NSEventTypeMagnify = 30, NSEventTypeSwipe = 31, NSEventTypeRotate = 18, NSEventTypeBeginGesture = 19, NSEventTypeEndGesture = 20, NSEventTypeSmartMagnify = 32, NSEventTypeQuickLook = 33, NSEventTypePressure = 34
};
enum { NSKeyDown = 10, NSKeyUp = 11, NSLeftMouseDown = 1, NSLeftMouseUp = 2, NSRightMouseDown = 3, NSMouseMoved = 5, NSLeftMouseDragged = 6, NSFlagsChanged = 12, NSScrollWheel = 22, NSApplicationDefined = 15 };
enum : NSEventMask { NSEventMaskLeftMouseDown = 1 << 1, NSEventMaskLeftMouseUp = 1 << 2, NSEventMaskRightMouseDown = 1 << 3, NSEventMaskRightMouseUp = 1 << 4, NSEventMaskMouseMoved = 1 << 5,
	NSEventMaskLeftMouseDragged = 1 << 6, NSEventMaskRightMouseDragged = 1 << 7, NSEventMaskKeyDown = 1 << 10, NSEventMaskKeyUp = 1 << 11, NSEventMaskFlagsChanged = 1 << 12,
	NSEventMaskScrollWheel = 1 << 22, NSEventMaskOtherMouseDown = 1 << 25, NSEventMaskAny = NSUIntegerMax };
#define NSEventMaskAny NSUIntegerMax
#define NSAnyEventMask NSUIntegerMax
#define NSUpArrowFunctionKey 0xF700
#define NSDownArrowFunctionKey 0xF701
#define NSLeftArrowFunctionKey 0xF702
#define NSRightArrowFunctionKey 0xF703
#define NSF1FunctionKey 0xF704
#define NSF2FunctionKey 0xF705
#define NSF3FunctionKey 0xF706
#define NSF4FunctionKey 0xF707
#define NSF5FunctionKey 0xF708
#define NSF6FunctionKey 0xF709
#define NSF7FunctionKey 0xF70A
#define NSF8FunctionKey 0xF70B
#define NSF9FunctionKey 0xF70C
#define NSF10FunctionKey 0xF70D
#define NSF11FunctionKey 0xF70E
#define NSF12FunctionKey 0xF70F
#define NSDeleteFunctionKey 0xF728
#define NSHomeFunctionKey 0xF729
#define NSEndFunctionKey 0xF72B
#define NSPageUpFunctionKey 0xF72C
#define NSPageDownFunctionKey 0xF72D
#define NSDeleteCharacter 0x007F
#define NSBackspaceCharacter 0x0008
#define NSTabCharacter 0x0009
#define NSCarriageReturnCharacter 0x000d
#define NSEnterCharacter 0x0003
typedef NS_ENUM(NSInteger, NSTextMovement) { NSTextMovementReturn = 0x10, NSTextMovementTab = 0x11, NSTextMovementBacktab = 0x12, NSTextMovementLeft = 0x13, NSTextMovementRight = 0x14, NSTextMovementUp = 0x15, NSTextMovementDown = 0x16, NSTextMovementCancel = 0x17, NSTextMovementOther = 0 };
enum { NSReturnTextMovement = 0x10, NSTabTextMovement = 0x11, NSBacktabTextMovement = 0x12, NSCancelTextMovement = 0x17 };

/* ---- controls and cells ---- */
typedef NS_ENUM(NSUInteger, NSControlSize) { NSControlSizeRegular = 0, NSControlSizeSmall = 1, NSControlSizeMini = 2, NSControlSizeLarge = 3 };
enum { NSRegularControlSize = 0, NSSmallControlSize = 1, NSMiniControlSize = 2 };
enum { NSControlStateValueMixed = -1, NSControlStateValueOff = 0, NSControlStateValueOn = 1 };
enum { NSMixedState = -1, NSOffState = 0, NSOnState = 1 };
typedef NS_ENUM(NSUInteger, NSBezelStyle) {
	NSBezelStyleAutomatic = 0, NSBezelStyleRounded = 1, NSBezelStylePush = 1, NSBezelStyleRegularSquare = 2, NSBezelStyleFlexiblePush = 2, NSBezelStyleDisclosure = 5, NSBezelStyleShadowlessSquare = 6,
	NSBezelStyleCircular = 7, NSBezelStyleTexturedSquare = 8, NSBezelStyleHelpButton = 9, NSBezelStyleSmallSquare = 10, NSBezelStyleTexturedRounded = 11, NSBezelStyleToolbar = 11,
	NSBezelStyleRoundRect = 12, NSBezelStyleAccessoryBarAction = 12, NSBezelStyleRecessed = 13, NSBezelStyleAccessoryBar = 13, NSBezelStyleRoundedDisclosure = 14, NSBezelStylePushDisclosure = 14,
	NSBezelStyleInline = 15, NSBezelStyleBadge = 15
};
enum { NSRoundedBezelStyle = 1, NSRegularSquareBezelStyle = 2, NSRoundRectBezelStyle = 12, NSTexturedRoundedBezelStyle = 11, NSSmallSquareBezelStyle = 10, NSCircularBezelStyle = 7 };
typedef NS_ENUM(NSUInteger, NSButtonType) { NSButtonTypeMomentaryLight = 0, NSButtonTypePushOnPushOff = 1, NSButtonTypeToggle = 2, NSButtonTypeSwitch = 3, NSButtonTypeRadio = 4, NSButtonTypeMomentaryChange = 5,
	NSButtonTypeOnOff = 6, NSButtonTypeMomentaryPushIn = 7, NSButtonTypeAccelerator = 8, NSButtonTypeMultiLevelAccelerator = 9 };
enum { NSMomentaryLightButton = 0, NSToggleButton = 2, NSSwitchButton = 3, NSRadioButton = 4, NSMomentaryPushInButton = 7 };
typedef NS_ENUM(NSUInteger, NSCellImagePosition) { NSNoImage = 0, NSImageOnly = 1, NSImageLeft = 2, NSImageRight = 3, NSImageBelow = 4, NSImageAbove = 5, NSImageOverlaps = 6, NSImageLeading = 7, NSImageTrailing = 8 };
typedef NS_ENUM(NSUInteger, NSImageScaling) { NSImageScaleProportionallyDown = 0, NSImageScaleAxesIndependently = 1, NSImageScaleNone = 2, NSImageScaleProportionallyUpOrDown = 3 };
typedef NS_ENUM(NSUInteger, NSImageAlignment) { NSImageAlignCenter = 0, NSImageAlignTop = 1, NSImageAlignTopLeft = 2, NSImageAlignTopRight = 3, NSImageAlignLeft = 4, NSImageAlignBottom = 5, NSImageAlignBottomLeft = 6, NSImageAlignBottomRight = 7, NSImageAlignRight = 8 };
typedef NS_ENUM(NSUInteger, NSImageFrameStyle) { NSImageFrameNone = 0, NSImageFramePhoto = 1, NSImageFrameGrayBezel = 2, NSImageFrameGroove = 3, NSImageFrameButton = 4 };
typedef NS_ENUM(NSInteger, NSTextFieldBezelStyle) { NSTextFieldSquareBezel = 0, NSTextFieldRoundedBezel = 1 };
typedef NS_ENUM(NSUInteger, NSFocusRingType) { NSFocusRingTypeDefault = 0, NSFocusRingTypeNone = 1, NSFocusRingTypeExterior = 2 };
typedef NS_ENUM(NSUInteger, NSSegmentStyle) { NSSegmentStyleAutomatic = 0, NSSegmentStyleRounded = 1, NSSegmentStyleTexturedRounded = 2, NSSegmentStyleRoundRect = 3, NSSegmentStyleTexturedSquare = 4,
	NSSegmentStyleCapsule = 5, NSSegmentStyleSmallSquare = 6, NSSegmentStyleSeparated = 8 };
typedef NS_ENUM(NSUInteger, NSSegmentSwitchTracking) { NSSegmentSwitchTrackingSelectOne = 0, NSSegmentSwitchTrackingSelectAny = 1, NSSegmentSwitchTrackingMomentary = 2, NSSegmentSwitchTrackingMomentaryAccelerator = 3 };
typedef NS_ENUM(NSUInteger, NSProgressIndicatorStyle) { NSProgressIndicatorStyleBar = 0, NSProgressIndicatorStyleSpinning = 1 };
enum { NSProgressIndicatorBarStyle = 0, NSProgressIndicatorSpinningStyle = 1 };
typedef NS_ENUM(NSUInteger, NSBoxType) { NSBoxPrimary = 0, NSBoxSeparator = 2, NSBoxOldStyle = 3, NSBoxCustom = 4 };
typedef NS_ENUM(NSUInteger, NSTitlePosition) { NSNoTitle = 0, NSAboveTop = 1, NSAtTop = 2, NSBelowTop = 3, NSAboveBottom = 4, NSAtBottom = 5, NSBelowBottom = 6 };
typedef NS_ENUM(NSUInteger, NSBorderType) { NSNoBorder = 0, NSLineBorder = 1, NSBezelBorder = 2, NSGrooveBorder = 3 };
typedef NS_ENUM(NSUInteger, NSTabViewType) { NSTopTabsBezelBorder = 0, NSLeftTabsBezelBorder = 1, NSBottomTabsBezelBorder = 2, NSRightTabsBezelBorder = 3, NSNoTabsBezelBorder = 4, NSNoTabsLineBorder = 5, NSNoTabsNoBorder = 6 };
typedef NS_ENUM(NSInteger, NSTabViewControllerTabStyle) { NSTabViewControllerTabStyleSegmentedControlOnTop = 0, NSTabViewControllerTabStyleSegmentedControlOnBottom = 1, NSTabViewControllerTabStyleToolbar = 2, NSTabViewControllerTabStyleUnspecified = -1 };
typedef NS_ENUM(NSInteger, NSDatePickerStyle) { NSDatePickerStyleTextFieldAndStepper = 0, NSDatePickerStyleClockAndCalendar = 1, NSDatePickerStyleTextField = 2 };
typedef NS_OPTIONS(NSUInteger, NSDatePickerElementFlags) { NSDatePickerElementFlagHourMinute = 0xc, NSDatePickerElementFlagHourMinuteSecond = 0xe, NSDatePickerElementFlagTimeZone = 0x10,
	NSDatePickerElementFlagYearMonth = 0xc0, NSDatePickerElementFlagYearMonthDay = 0xe0, NSDatePickerElementFlagEra = 0x100 };
typedef NS_ENUM(NSInteger, NSPopoverBehavior) { NSPopoverBehaviorApplicationDefined = 0, NSPopoverBehaviorTransient = 1, NSPopoverBehaviorSemitransient = 2 };
typedef NS_ENUM(NSInteger, NSScrollerStyle) { NSScrollerStyleLegacy = 0, NSScrollerStyleOverlay = 1 };
typedef NS_ENUM(NSInteger, NSScrollElasticity) { NSScrollElasticityAutomatic = 0, NSScrollElasticityNone = 1, NSScrollElasticityAllowed = 2 };
typedef NS_ENUM(NSUInteger, NSAlertStyle) { NSAlertStyleWarning = 0, NSAlertStyleInformational = 1, NSAlertStyleCritical = 2 };
enum { NSWarningAlertStyle = 0, NSInformationalAlertStyle = 1, NSCriticalAlertStyle = 2 };
enum { NSAlertFirstButtonReturn = 1000, NSAlertSecondButtonReturn = 1001, NSAlertThirdButtonReturn = 1002 };
enum { NSModalResponseOK = 1, NSModalResponseCancel = 0, NSModalResponseStop = -1000, NSModalResponseAbort = -1001, NSModalResponseContinue = -1002 };
enum { NSOKButton = 1, NSCancelButton = 0, NSFileHandlingPanelOKButton = 1, NSFileHandlingPanelCancelButton = 0 };
typedef NS_ENUM(NSUInteger, NSTableViewStyle) { NSTableViewStyleAutomatic = 0, NSTableViewStyleFullWidth = 1, NSTableViewStyleInset = 2, NSTableViewStyleSourceList = 3, NSTableViewStylePlain = 4 };
typedef NS_ENUM(NSUInteger, NSTableViewColumnAutoresizingStyle) { NSTableViewNoColumnAutoresizing = 0, NSTableViewUniformColumnAutoresizingStyle = 1, NSTableViewSequentialColumnAutoresizingStyle = 2,
	NSTableViewReverseSequentialColumnAutoresizingStyle = 3, NSTableViewLastColumnOnlyAutoresizingStyle = 4, NSTableViewFirstColumnOnlyAutoresizingStyle = 5 };
typedef NS_OPTIONS(NSUInteger, NSTableColumnResizingOptions) { NSTableColumnNoResizing = 0, NSTableColumnAutoresizingMask = 1, NSTableColumnUserResizingMask = 2 };
typedef NS_ENUM(NSInteger, NSTableViewRowSizeStyle) { NSTableViewRowSizeStyleDefault = -1, NSTableViewRowSizeStyleCustom = 0, NSTableViewRowSizeStyleSmall = 1, NSTableViewRowSizeStyleMedium = 2, NSTableViewRowSizeStyleLarge = 3 };
typedef NS_OPTIONS(NSUInteger, NSTableViewGridLineStyle) { NSTableViewGridNone = 0, NSTableViewSolidVerticalGridLineMask = 1 << 0, NSTableViewSolidHorizontalGridLineMask = 1 << 1, NSTableViewDashedHorizontalGridLineMask = 1 << 3 };
typedef NS_ENUM(NSInteger, NSTableViewSelectionHighlightStyle) { NSTableViewSelectionHighlightStyleNone = -1, NSTableViewSelectionHighlightStyleRegular = 0, NSTableViewSelectionHighlightStyleSourceList = 1 };
typedef NS_ENUM(NSInteger, NSTableViewDraggingDestinationFeedbackStyle) { NSTableViewDraggingDestinationFeedbackStyleNone = -1, NSTableViewDraggingDestinationFeedbackStyleRegular = 0, NSTableViewDraggingDestinationFeedbackStyleSourceList = 1, NSTableViewDraggingDestinationFeedbackStyleGap = 2 };
typedef NS_ENUM(NSInteger, NSTableViewDropOperation) { NSTableViewDropOn = 0, NSTableViewDropAbove = 1 };
typedef NS_ENUM(NSInteger, NSTableRowActionEdge) { NSTableRowActionEdgeLeading = 0, NSTableRowActionEdgeTrailing = 1 };
typedef NS_ENUM(NSInteger, NSSplitViewDividerStyle) { NSSplitViewDividerStyleThick = 1, NSSplitViewDividerStyleThin = 2, NSSplitViewDividerStylePaneSplitter = 3 };
typedef NS_ENUM(NSInteger, NSSplitViewItemBehavior) { NSSplitViewItemBehaviorDefault = 0, NSSplitViewItemBehaviorSidebar = 1, NSSplitViewItemBehaviorContentList = 2, NSSplitViewItemBehaviorInspector = 3 };
typedef NS_ENUM(NSInteger, NSToolbarDisplayMode) { NSToolbarDisplayModeDefault = 0, NSToolbarDisplayModeIconAndLabel = 1, NSToolbarDisplayModeIconOnly = 2, NSToolbarDisplayModeLabelOnly = 3 };
typedef NS_ENUM(NSInteger, NSToolbarSizeMode) { NSToolbarSizeModeDefault = 0, NSToolbarSizeModeRegular = 1, NSToolbarSizeModeSmall = 2 };
typedef NS_ENUM(NSInteger, NSToolbarItemGroupControlRepresentation) { NSToolbarItemGroupControlRepresentationAutomatic = 0, NSToolbarItemGroupControlRepresentationExpanded = 1, NSToolbarItemGroupControlRepresentationCollapsed = 2 };
typedef NS_ENUM(NSInteger, NSToolbarItemGroupSelectionMode) { NSToolbarItemGroupSelectionModeSelectOne = 0, NSToolbarItemGroupSelectionModeSelectAny = 1, NSToolbarItemGroupSelectionModeMomentary = 2 };
enum { NSToolbarItemVisibilityPriorityStandard = 0, NSToolbarItemVisibilityPriorityLow = -1000, NSToolbarItemVisibilityPriorityHigh = 1000, NSToolbarItemVisibilityPriorityUser = 2000 };
typedef NSInteger NSToolbarItemVisibilityPriority;
extern NSToolbarItemIdentifier const NSToolbarSpaceItemIdentifier, NSToolbarFlexibleSpaceItemIdentifier, NSToolbarShowColorsItemIdentifier, NSToolbarShowFontsItemIdentifier, NSToolbarPrintItemIdentifier,
	NSToolbarToggleSidebarItemIdentifier, NSToolbarToggleInspectorItemIdentifier, NSToolbarSidebarTrackingSeparatorItemIdentifier, NSToolbarCloudSharingItemIdentifier;
typedef NS_ENUM(NSInteger, NSLayoutAttribute) { NSLayoutAttributeNotAnAttribute = 0, NSLayoutAttributeLeft = 1, NSLayoutAttributeRight = 2, NSLayoutAttributeTop = 3, NSLayoutAttributeBottom = 4, NSLayoutAttributeLeading = 5,
	NSLayoutAttributeTrailing = 6, NSLayoutAttributeWidth = 7, NSLayoutAttributeHeight = 8, NSLayoutAttributeCenterX = 9, NSLayoutAttributeCenterY = 10, NSLayoutAttributeLastBaseline = 11, NSLayoutAttributeBaseline = 11, NSLayoutAttributeFirstBaseline = 12 };
typedef NS_ENUM(NSInteger, NSLayoutRelation) { NSLayoutRelationLessThanOrEqual = -1, NSLayoutRelationEqual = 0, NSLayoutRelationGreaterThanOrEqual = 1 };
typedef NS_ENUM(NSInteger, NSUserInterfaceLayoutOrientation) { NSUserInterfaceLayoutOrientationHorizontal = 0, NSUserInterfaceLayoutOrientationVertical = 1 };
typedef NS_ENUM(NSInteger, NSStackViewDistribution) { NSStackViewDistributionGravityAreas = -1, NSStackViewDistributionFill = 0, NSStackViewDistributionFillEqually = 1, NSStackViewDistributionFillProportionally = 2,
	NSStackViewDistributionEqualSpacing = 3, NSStackViewDistributionEqualCentering = 4 };
typedef NS_ENUM(NSInteger, NSStackViewGravity) { NSStackViewGravityTop = 1, NSStackViewGravityLeading = 1, NSStackViewGravityCenter = 2, NSStackViewGravityBottom = 3, NSStackViewGravityTrailing = 3 };
typedef NS_ENUM(NSInteger, NSGridCellPlacement) { NSGridCellPlacementInherited = 0, NSGridCellPlacementNone = 1, NSGridCellPlacementLeading = 2, NSGridCellPlacementTop = 2, NSGridCellPlacementTrailing = 3,
	NSGridCellPlacementBottom = 3, NSGridCellPlacementCenter = 4, NSGridCellPlacementFill = 5 };
typedef NS_ENUM(NSInteger, NSVisualEffectMaterial) { NSVisualEffectMaterialTitlebar = 3, NSVisualEffectMaterialSelection = 4, NSVisualEffectMaterialMenu = 5, NSVisualEffectMaterialPopover = 6,
	NSVisualEffectMaterialSidebar = 7, NSVisualEffectMaterialHeaderView = 10, NSVisualEffectMaterialSheet = 11, NSVisualEffectMaterialWindowBackground = 12, NSVisualEffectMaterialHUDWindow = 13,
	NSVisualEffectMaterialFullScreenUI = 15, NSVisualEffectMaterialToolTip = 17, NSVisualEffectMaterialContentBackground = 18, NSVisualEffectMaterialUnderWindowBackground = 21, NSVisualEffectMaterialUnderPageBackground = 22 };
typedef NS_ENUM(NSInteger, NSVisualEffectBlendingMode) { NSVisualEffectBlendingModeBehindWindow = 0, NSVisualEffectBlendingModeWithinWindow = 1 };
typedef NS_ENUM(NSInteger, NSVisualEffectState) { NSVisualEffectStateFollowsWindowActiveState = 0, NSVisualEffectStateActive = 1, NSVisualEffectStateInactive = 2 };
typedef NS_OPTIONS(NSUInteger, NSAutoresizingMaskOptions) { NSViewNotSizable = 0, NSViewMinXMargin = 1, NSViewWidthSizable = 2, NSViewMaxXMargin = 4, NSViewMinYMargin = 8, NSViewHeightSizable = 16, NSViewMaxYMargin = 32 };
typedef NS_ENUM(NSUInteger, NSViewLayerContentsRedrawPolicy) { NSViewLayerContentsRedrawNever = 0, NSViewLayerContentsRedrawOnSetNeedsDisplay = 1, NSViewLayerContentsRedrawDuringViewResize = 2, NSViewLayerContentsRedrawBeforeViewResize = 3, NSViewLayerContentsRedrawCrossfade = 4 };
typedef NS_OPTIONS(NSUInteger, NSTrackingAreaOptions) { NSTrackingMouseEnteredAndExited = 0x01, NSTrackingMouseMoved = 0x02, NSTrackingCursorUpdate = 0x04, NSTrackingActiveWhenFirstResponder = 0x10,
	NSTrackingActiveInKeyWindow = 0x20, NSTrackingActiveInActiveApp = 0x40, NSTrackingActiveAlways = 0x80, NSTrackingAssumeInside = 0x100, NSTrackingInVisibleRect = 0x200, NSTrackingEnabledDuringMouseDrag = 0x400 };
typedef NS_OPTIONS(NSUInteger, NSDragOperation) { NSDragOperationNone = 0, NSDragOperationCopy = 1, NSDragOperationLink = 2, NSDragOperationGeneric = 4, NSDragOperationPrivate = 8, NSDragOperationMove = 16,
	NSDragOperationDelete = 32, NSDragOperationEvery = NSUIntegerMax };

/* ---- text, fonts, drawing ---- */
typedef NS_ENUM(NSInteger, NSTextAlignment) { NSTextAlignmentLeft = 0, NSTextAlignmentRight = 1, NSTextAlignmentCenter = 2, NSTextAlignmentJustified = 3, NSTextAlignmentNatural = 4 };
typedef NS_ENUM(NSUInteger, NSLineBreakMode) { NSLineBreakByWordWrapping = 0, NSLineBreakByCharWrapping = 1, NSLineBreakByClipping = 2, NSLineBreakByTruncatingHead = 3, NSLineBreakByTruncatingTail = 4, NSLineBreakByTruncatingMiddle = 5 };
typedef NS_OPTIONS(NSUInteger, NSStringDrawingOptions) { NSStringDrawingUsesLineFragmentOrigin = 1 << 0, NSStringDrawingUsesFontLeading = 1 << 1, NSStringDrawingUsesDeviceMetrics = 1 << 3, NSStringDrawingTruncatesLastVisibleLine = 1 << 5, NSStringDrawingDisableScreenFontSubstitution = 1 << 2, NSStringDrawingOneShot = 1 << 4 };
typedef NS_OPTIONS(NSUInteger, NSFontTraitMask) { NSItalicFontMask = 0x00000001, NSBoldFontMask = 0x00000002, NSUnboldFontMask = 0x00000004, NSNonStandardCharacterSetFontMask = 0x00000008, NSNarrowFontMask = 0x00000010,
	NSExpandedFontMask = 0x00000020, NSCondensedFontMask = 0x00000040, NSSmallCapsFontMask = 0x00000080, NSPosterFontMask = 0x00000100, NSCompressedFontMask = 0x00000200, NSFixedPitchFontMask = 0x00000400, NSUnitalicFontMask = 0x01000000 };
typedef NS_ENUM(NSInteger, NSCompositingOperation) { NSCompositingOperationClear = 0, NSCompositingOperationCopy = 1, NSCompositingOperationSourceOver = 2, NSCompositingOperationSourceIn = 3, NSCompositingOperationSourceOut = 4,
	NSCompositingOperationSourceAtop = 5, NSCompositingOperationDestinationOver = 6, NSCompositingOperationDestinationIn = 7, NSCompositingOperationDestinationOut = 8, NSCompositingOperationDestinationAtop = 9,
	NSCompositingOperationXOR = 10, NSCompositingOperationPlusDarker = 11, NSCompositingOperationHighlight = 12, NSCompositingOperationPlusLighter = 13, NSCompositingOperationMultiply = 25, NSCompositingOperationScreen = 26,
	NSCompositingOperationOverlay = 27, NSCompositingOperationDarken = 28, NSCompositingOperationLighten = 29, NSCompositingOperationColorDodge = 30, NSCompositingOperationColorBurn = 31, NSCompositingOperationSoftLight = 32,
	NSCompositingOperationHardLight = 33, NSCompositingOperationDifference = 34, NSCompositingOperationExclusion = 35 };
enum { NSCompositeClear = 0, NSCompositeCopy = 1, NSCompositeSourceOver = 2, NSCompositeSourceIn = 3, NSCompositeSourceOut = 4, NSCompositeSourceAtop = 5, NSCompositeXOR = 10, NSCompositePlusLighter = 13 };
typedef NS_ENUM(NSUInteger, NSLineCapStyle) { NSLineCapStyleButt = 0, NSLineCapStyleRound = 1, NSLineCapStyleSquare = 2 };
typedef NS_ENUM(NSUInteger, NSLineJoinStyle) { NSLineJoinStyleMiter = 0, NSLineJoinStyleRound = 1, NSLineJoinStyleBevel = 2 };
typedef NS_ENUM(NSUInteger, NSWindingRule) { NSWindingRuleNonZero = 0, NSWindingRuleEvenOdd = 1 };
typedef NS_ENUM(NSInteger, NSBitmapImageFileType) { NSBitmapImageFileTypeTIFF = 0, NSBitmapImageFileTypeBMP = 1, NSBitmapImageFileTypeGIF = 2, NSBitmapImageFileTypeJPEG = 3, NSBitmapImageFileTypePNG = 4, NSBitmapImageFileTypeJPEG2000 = 5 };
typedef NS_ENUM(NSInteger, NSImageSymbolScale) { NSImageSymbolScaleSmall = 1, NSImageSymbolScaleMedium = 2, NSImageSymbolScaleLarge = 3 };
extern NSString *const NSFontAttributeName, *const NSParagraphStyleAttributeName, *const NSForegroundColorAttributeName, *const NSBackgroundColorAttributeName, *const NSUnderlineStyleAttributeName,
	*const NSStrikethroughStyleAttributeName, *const NSShadowAttributeName, *const NSLinkAttributeName, *const NSKernAttributeName, *const NSBaselineOffsetAttributeName, *const NSAttachmentAttributeName,
	*const NSStrokeColorAttributeName, *const NSStrokeWidthAttributeName, *const NSUnderlineColorAttributeName, *const NSCursorAttributeName, *const NSToolTipAttributeName, *const NSLigatureAttributeName;
extern NSString *const NSPlainTextDocumentType, *const NSRTFTextDocumentType, *const NSRTFDTextDocumentType, *const NSHTMLTextDocumentType, *const NSDocumentTypeDocumentAttribute, *const NSCharacterEncodingDocumentAttribute;
extern const NSFontWeight NSFontWeightUltraLight, NSFontWeightThin, NSFontWeightLight, NSFontWeightRegular, NSFontWeightMedium, NSFontWeightSemibold, NSFontWeightBold, NSFontWeightHeavy, NSFontWeightBlack;
extern NSString *const NSCalibratedRGBColorSpace, *const NSDeviceRGBColorSpace, *const NSCalibratedWhiteColorSpace, *const NSDeviceWhiteColorSpace;
extern NSAppearanceName const NSAppearanceNameAqua, NSAppearanceNameDarkAqua, NSAppearanceNameVibrantLight, NSAppearanceNameVibrantDark, NSAppearanceNameAccessibilityHighContrastAqua, NSAppearanceNameAccessibilityHighContrastDarkAqua;
extern NSPasteboardType const NSPasteboardTypeString, NSPasteboardTypePNG, NSPasteboardTypeTIFF, NSPasteboardTypeRTF, NSPasteboardTypeRTFD, NSPasteboardTypeURL, NSPasteboardTypeFileURL, NSPasteboardTypeHTML, NSPasteboardTypePDF, NSPasteboardTypeTabularText;
extern NSString *const NSFilenamesPboardType, *const NSStringPboardType, *const NSURLPboardType;
extern NSPasteboardName const NSPasteboardNameGeneral, NSPasteboardNameFind, NSPasteboardNameDrag;
extern NSString *const NSWorkspaceDidLaunchApplicationNotification, *const NSWorkspaceDidTerminateApplicationNotification, *const NSWorkspaceDidActivateApplicationNotification,
	*const NSWorkspaceDidWakeNotification, *const NSWorkspaceWillSleepNotification, *const NSWorkspaceDidMountNotification, *const NSWorkspaceDidUnmountNotification, *const NSWorkspaceActiveSpaceDidChangeNotification,
	*const NSWorkspaceApplicationKey, *const NSWorkspaceScreensDidWakeNotification, *const NSWorkspaceSessionDidBecomeActiveNotification, *const NSWorkspaceSessionDidResignActiveNotification;
extern NSString *const NSControlTextDidChangeNotification, *const NSControlTextDidEndEditingNotification, *const NSControlTextDidBeginEditingNotification, *const NSTextDidChangeNotification,
	*const NSTextDidEndEditingNotification, *const NSTextViewDidChangeSelectionNotification, *const NSTableViewSelectionDidChangeNotification, *const NSOutlineViewSelectionDidChangeNotification,
	*const NSSplitViewDidResizeSubviewsNotification, *const NSViewFrameDidChangeNotification, *const NSViewBoundsDidChangeNotification, *const NSPopoverDidCloseNotification, *const NSMenuDidEndTrackingNotification,
	*const NSMenuDidBeginTrackingNotification, *const NSTableViewColumnDidResizeNotification, *const NSOutlineViewItemDidExpandNotification, *const NSOutlineViewItemDidCollapseNotification, *const NSColorPanelColorDidChangeNotification;
extern NSString *const NSImageNameApplicationIcon, *const NSImageNameFolder, *const NSImageNameComputer, *const NSImageNameNetwork, *const NSImageNameCaution, *const NSImageNameInfo, *const NSImageNameUser,
	*const NSImageNameAddTemplate, *const NSImageNameRemoveTemplate, *const NSImageNameActionTemplate, *const NSImageNameShareTemplate, *const NSImageNameRefreshTemplate, *const NSImageNameStopProgressTemplate,
	*const NSImageNameGoLeftTemplate, *const NSImageNameGoRightTemplate, *const NSImageNameLeftFacingTriangleTemplate, *const NSImageNameRightFacingTriangleTemplate, *const NSImageNameMultipleDocuments, *const NSImageNameBonjour;
extern NSString *const NSDragPboard, *const NSGeneralPboard, *const NSPasteboardTypeMultipleTextSelection;
extern NSString *const NSNibTopLevelObjects;

/* ---- the free functions of AppKit ---- */
void NSBeep(void);
void NSRectFill(NSRect rect);
void NSRectFillUsingOperation(NSRect rect, NSCompositingOperation op);
void NSFrameRect(NSRect rect);
void NSFrameRectWithWidth(NSRect rect, CGFloat width);
NSRect NSIntegralRect(NSRect rect);
void NSDrawWindowBackground(NSRect rect);
NSString *NSStringFromSelector(SEL selector);
void NSShowAnimationEffect(NSInteger effect, NSPoint centerLocation, NSSize size, id animationDelegate, SEL didEndSelector, void *contextInfo);
NSInteger NSRunAlertPanel(NSString *title, NSString *msgFormat, NSString *defaultButton, NSString *alternateButton, NSString *otherButton, ...);
int NSApplicationMain(int argc, const char *argv[]);

enum { NSLeftTextAlignment = 0, NSRightTextAlignment = 1, NSCenterTextAlignment = 2, NSJustifiedTextAlignment = 3, NSNaturalTextAlignment = 4 };
