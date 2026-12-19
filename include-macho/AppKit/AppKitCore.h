/* AppKit declarations (see AppKitBase.h): responders, views, windows, the application, events, screens, menus, colours, fonts, images. */
#import <AppKit/AppKitBase.h>

@class NSColorSpace, NSPasteboardItem, NSAffineTransform;
@protocol NSPasteboardWriting <NSObject>
- (NSArray<NSPasteboardType> *)writableTypesForPasteboard:(NSPasteboard *)pasteboard;
- (id)pasteboardPropertyListForType:(NSPasteboardType)type;
@end
@protocol NSPasteboardReading <NSObject>
+ (NSArray<NSPasteboardType> *)readableTypesForPasteboard:(NSPasteboard *)pasteboard;
@end
@protocol NSAccessibility <NSObject>
@property (copy) NSString *accessibilityLabel;
@property (strong) id accessibilityValue;
@property (copy) NSString *accessibilityTitle;
@property (copy) NSString *accessibilityHelp;
@property (copy) NSString *accessibilityIdentifier;
@property (copy) NSAccessibilityRole accessibilityRole;
@property (copy) NSAccessibilitySubrole accessibilitySubrole;
@property (copy) NSString *accessibilityRoleDescription;
@property (copy) NSArray *accessibilityChildren;
@property (getter=isAccessibilityElement) BOOL accessibilityElement;
@property (getter=isAccessibilityEnabled) BOOL accessibilityEnabled;
@property (getter=isAccessibilitySelected) BOOL accessibilitySelected;
@property (getter=isAccessibilityFocused) BOOL accessibilityFocused;
@property (strong) id accessibilityParent;
@property NSRect accessibilityFrame;
@end
@protocol NSValidatedUserInterfaceItem <NSObject>
@property (readonly) SEL action;
@property (readonly) NSInteger tag;
@end
@protocol NSUserInterfaceValidations <NSObject>
- (BOOL)validateUserInterfaceItem:(id<NSValidatedUserInterfaceItem>)item;
@end
@protocol NSMenuItemValidation <NSObject>
- (BOOL)validateMenuItem:(NSMenuItem *)menuItem;
@end
@protocol NSMenuDelegate <NSObject>
@optional
- (void)menuNeedsUpdate:(NSMenu *)menu;
- (void)menuWillOpen:(NSMenu *)menu;
- (void)menuDidClose:(NSMenu *)menu;
- (NSInteger)numberOfItemsInMenu:(NSMenu *)menu;
- (BOOL)menu:(NSMenu *)menu updateItem:(NSMenuItem *)item atIndex:(NSInteger)index shouldCancel:(BOOL)shouldCancel;
- (void)menu:(NSMenu *)menu willHighlightItem:(NSMenuItem *)item;
@end
@protocol NSDraggingInfo <NSObject>
@property (readonly) NSPoint draggingLocation;
@property (readonly) NSDragOperation draggingSourceOperationMask;
@property (readonly) NSPasteboard *draggingPasteboard;
@end
@protocol NSDraggingDestination <NSObject>
@optional
- (NSDragOperation)draggingEntered:(id<NSDraggingInfo>)sender;
- (NSDragOperation)draggingUpdated:(id<NSDraggingInfo>)sender;
- (void)draggingExited:(id<NSDraggingInfo>)sender;
- (BOOL)prepareForDragOperation:(id<NSDraggingInfo>)sender;
- (BOOL)performDragOperation:(id<NSDraggingInfo>)sender;
- (void)concludeDragOperation:(id<NSDraggingInfo>)sender;
@end

@protocol NSApplicationDelegate <NSObject>
@optional
- (NSApplicationTerminateReply)applicationShouldTerminate:(NSApplication *)sender;
- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender;
- (void)applicationWillFinishLaunching:(NSNotification *)notification;
- (void)applicationDidFinishLaunching:(NSNotification *)notification;
- (void)applicationWillTerminate:(NSNotification *)notification;
- (void)applicationDidBecomeActive:(NSNotification *)notification;
- (void)applicationDidResignActive:(NSNotification *)notification;
- (void)applicationWillBecomeActive:(NSNotification *)notification;
- (void)applicationDidChangeScreenParameters:(NSNotification *)notification;
- (BOOL)applicationShouldHandleReopen:(NSApplication *)sender hasVisibleWindows:(BOOL)flag;
- (BOOL)applicationOpenUntitledFile:(NSApplication *)sender;
- (BOOL)applicationShouldOpenUntitledFile:(NSApplication *)sender;
- (BOOL)application:(NSApplication *)sender openFile:(NSString *)filename;
- (void)application:(NSApplication *)sender openFiles:(NSArray<NSString *> *)filenames;
- (void)application:(NSApplication *)application openURLs:(NSArray<NSURL *> *)urls;
- (BOOL)application:(NSApplication *)sender openFileWithoutUI:(id)filename;
- (BOOL)application:(NSApplication *)sender printFile:(NSString *)filename;
- (NSMenu *)applicationDockMenu:(NSApplication *)sender;
- (BOOL)applicationSupportsSecureRestorableState:(NSApplication *)app;
- (void)applicationDidUpdate:(NSNotification *)notification;
- (BOOL)application:(NSApplication *)application willContinueUserActivityWithType:(NSString *)userActivityType;
@end

@protocol NSWindowDelegate <NSObject>
@optional
- (BOOL)windowShouldClose:(NSWindow *)sender;
- (void)windowWillClose:(NSNotification *)notification;
- (void)windowDidResize:(NSNotification *)notification;
- (void)windowDidMove:(NSNotification *)notification;
- (void)windowDidBecomeKey:(NSNotification *)notification;
- (void)windowDidResignKey:(NSNotification *)notification;
- (void)windowDidBecomeMain:(NSNotification *)notification;
- (void)windowDidResignMain:(NSNotification *)notification;
- (void)windowDidMiniaturize:(NSNotification *)notification;
- (void)windowDidDeminiaturize:(NSNotification *)notification;
- (void)windowDidEnterFullScreen:(NSNotification *)notification;
- (void)windowDidExitFullScreen:(NSNotification *)notification;
- (void)windowWillEnterFullScreen:(NSNotification *)notification;
- (void)windowWillExitFullScreen:(NSNotification *)notification;
- (NSSize)windowWillResize:(NSWindow *)sender toSize:(NSSize)frameSize;
- (NSRect)windowWillUseStandardFrame:(NSWindow *)window defaultFrame:(NSRect)newFrame;
- (BOOL)windowShouldZoom:(NSWindow *)window toFrame:(NSRect)newFrame;
- (NSApplicationPresentationOptions)window:(NSWindow *)window willUseFullScreenPresentationOptions:(NSApplicationPresentationOptions)proposedOptions;
- (NSArray<NSWindow *> *)customWindowsToEnterFullScreenForWindow:(NSWindow *)window;
- (void)window:(NSWindow *)window startCustomAnimationToEnterFullScreenWithDuration:(NSTimeInterval)duration;
- (NSRect)window:(NSWindow *)window willPositionSheet:(NSWindow *)sheet usingRect:(NSRect)rect;
- (void)windowDidChangeScreen:(NSNotification *)notification;
- (void)windowDidChangeOcclusionState:(NSNotification *)notification;
- (id)windowWillReturnFieldEditor:(NSWindow *)sender toObject:(id)client;
- (NSSize)window:(NSWindow *)window willUseFullScreenContentSize:(NSSize)proposedSize;
- (void)windowWillBeginSheet:(NSNotification *)notification;
- (void)windowDidEndSheet:(NSNotification *)notification;
- (void)windowDidUpdate:(NSNotification *)notification;
- (void)windowDidExpose:(NSNotification *)notification;
@end

@interface NSResponder : NSObject <NSCoding>
@property (assign) NSResponder *nextResponder;
@property (readonly) BOOL acceptsFirstResponder;
@property (readonly) NSMenu *menu;
- (BOOL)becomeFirstResponder;
- (BOOL)resignFirstResponder;
- (BOOL)tryToPerform:(SEL)action with:(id)object;
- (BOOL)performKeyEquivalent:(NSEvent *)event;
- (id)validRequestorForSendType:(NSPasteboardType)sendType returnType:(NSPasteboardType)returnType;
- (void)mouseDown:(NSEvent *)event;
- (void)mouseDragged:(NSEvent *)event;
- (void)mouseUp:(NSEvent *)event;
- (void)mouseMoved:(NSEvent *)event;
- (void)mouseEntered:(NSEvent *)event;
- (void)mouseExited:(NSEvent *)event;
- (void)rightMouseDown:(NSEvent *)event;
- (void)rightMouseDragged:(NSEvent *)event;
- (void)rightMouseUp:(NSEvent *)event;
- (void)otherMouseDown:(NSEvent *)event;
- (void)otherMouseDragged:(NSEvent *)event;
- (void)otherMouseUp:(NSEvent *)event;
- (void)scrollWheel:(NSEvent *)event;
- (void)keyDown:(NSEvent *)event;
- (void)keyUp:(NSEvent *)event;
- (void)flagsChanged:(NSEvent *)event;
- (void)cursorUpdate:(NSEvent *)event;
- (void)magnifyWithEvent:(NSEvent *)event;
- (void)swipeWithEvent:(NSEvent *)event;
- (void)interpretKeyEvents:(NSArray<NSEvent *> *)eventArray;
- (void)noResponderFor:(SEL)eventSelector;
- (void)insertText:(id)insertString;
- (void)doCommandBySelector:(SEL)selector;
- (void)cancelOperation:(id)sender;
- (void)moveUp:(id)sender;
- (void)moveDown:(id)sender;
- (void)moveLeft:(id)sender;
- (void)moveRight:(id)sender;
- (void)insertNewline:(id)sender;
- (void)insertTab:(id)sender;
- (void)insertBacktab:(id)sender;
- (void)deleteBackward:(id)sender;
- (void)deleteForward:(id)sender;
- (void)selectAll:(id)sender;
- (void)showContextMenu:(id)sender;
- (void)presentError:(NSError *)error modalForWindow:(NSWindow *)window delegate:(id)delegate didPresentSelector:(SEL)didPresentSelector contextInfo:(void *)contextInfo;
- (BOOL)presentError:(NSError *)error;
- (NSError *)willPresentError:(NSError *)error;
@end

@interface NSScreen : NSObject
+ (NSScreen *)mainScreen;
+ (NSScreen *)deepestScreen;
@property (class, readonly) NSArray<NSScreen *> *screens;
@property (readonly) NSRect frame;
@property (readonly) NSRect visibleFrame;
@property (readonly) CGFloat backingScaleFactor;
@property (readonly) NSDictionary<NSString *, id> *deviceDescription;
@property (readonly) NSString *localizedName;
@property (readonly) NSEdgeInsets safeAreaInsets;
@property (readonly) NSInteger maximumFramesPerSecond;
@property (readonly) CGFloat maximumExtendedDynamicRangeColorComponentValue;
- (NSRect)convertRectToBacking:(NSRect)rect;
- (NSRect)convertRectFromBacking:(NSRect)rect;
@end

@interface NSTrackingArea : NSObject
- (instancetype)initWithRect:(NSRect)rect options:(NSTrackingAreaOptions)options owner:(id)owner userInfo:(NSDictionary *)userInfo;
@property (readonly) NSRect rect;
@property (readonly) NSTrackingAreaOptions options;
@property (readonly, assign) id owner;
@property (readonly) NSDictionary *userInfo;
@end

@interface NSEvent : NSObject <NSCopying>
@property (readonly) NSEventType type;
@property (readonly) NSEventModifierFlags modifierFlags;
@property (readonly) NSTimeInterval timestamp;
@property (readonly, assign) NSWindow *window;
@property (readonly) NSInteger windowNumber;
@property (readonly) NSInteger clickCount;
@property (readonly) NSInteger buttonNumber;
@property (readonly) NSInteger eventNumber;
@property (readonly) NSPoint locationInWindow;
@property (readonly, copy) NSString *characters;
@property (readonly, copy) NSString *charactersIgnoringModifiers;
@property (readonly, getter=isARepeat) BOOL ARepeat;
@property (readonly) unsigned short keyCode;
@property (readonly) CGFloat deltaX;
@property (readonly) CGFloat deltaY;
@property (readonly) CGFloat deltaZ;
@property (readonly) CGFloat scrollingDeltaX;
@property (readonly) CGFloat scrollingDeltaY;
@property (readonly) BOOL hasPreciseScrollingDeltas;
@property (readonly) CGFloat magnification;
@property (readonly) float pressure;
@property (readonly) short subtype;
@property (readonly) NSInteger data1;
@property (readonly) NSInteger data2;
@property (readonly) NSInteger trackingNumber;
@property (readonly) void *userData;
@property (readonly) CGEventRef CGEvent;
@property (readonly, getter=isDirectionInvertedFromDevice) BOOL directionInvertedFromDevice;
+ (NSPoint)mouseLocation;
+ (NSEventModifierFlags)modifierFlags;
+ (NSUInteger)pressedMouseButtons;
+ (NSTimeInterval)doubleClickInterval;
+ (id)addLocalMonitorForEventsMatchingMask:(NSEventMask)mask handler:(NSEvent *(^)(NSEvent *event))block;
+ (id)addGlobalMonitorForEventsMatchingMask:(NSEventMask)mask handler:(void (^)(NSEvent *event))block;
+ (void)removeMonitor:(id)eventMonitor;
+ (NSEvent *)keyEventWithType:(NSEventType)type location:(NSPoint)location modifierFlags:(NSEventModifierFlags)flags timestamp:(NSTimeInterval)time windowNumber:(NSInteger)wNum context:(id)unusedPassNil characters:(NSString *)keys charactersIgnoringModifiers:(NSString *)ukeys isARepeat:(BOOL)flag keyCode:(unsigned short)code;
+ (NSEvent *)mouseEventWithType:(NSEventType)type location:(NSPoint)location modifierFlags:(NSEventModifierFlags)flags timestamp:(NSTimeInterval)time windowNumber:(NSInteger)wNum context:(id)unusedPassNil eventNumber:(NSInteger)eNum clickCount:(NSInteger)cNum pressure:(float)pressure;
+ (NSEvent *)otherEventWithType:(NSEventType)type location:(NSPoint)location modifierFlags:(NSEventModifierFlags)flags timestamp:(NSTimeInterval)time windowNumber:(NSInteger)wNum context:(id)unusedPassNil subtype:(short)subtype data1:(NSInteger)d1 data2:(NSInteger)d2;
+ (NSEvent *)eventWithCGEvent:(CGEventRef)cgEvent;
@end

@interface NSCursor : NSObject
@property (class, readonly, strong) NSCursor *currentCursor, *arrowCursor, *IBeamCursor, *crosshairCursor, *closedHandCursor, *openHandCursor, *pointingHandCursor, *resizeLeftRightCursor, *resizeUpDownCursor, *operationNotAllowedCursor, *contextualMenuCursor, *dragCopyCursor, *dragLinkCursor;
- (instancetype)initWithImage:(NSImage *)newImage hotSpot:(NSPoint)point;
- (void)set;
- (void)push;
- (void)pop;
+ (void)pop;
+ (void)hide;
+ (void)unhide;
+ (void)setHiddenUntilMouseMoves:(BOOL)flag;
@property (readonly, copy) NSImage *image;
@property (readonly) NSPoint hotSpot;
@end

@interface NSAppearance : NSObject <NSSecureCoding>
+ (NSAppearance *)appearanceNamed:(NSAppearanceName)name;
@property (class, strong) NSAppearance *currentAppearance;
@property (class, readonly, strong) NSAppearance *currentDrawingAppearance;
@property (readonly, copy) NSAppearanceName name;
- (NSAppearanceName)bestMatchFromAppearancesWithNames:(NSArray<NSAppearanceName> *)appearances;
- (void)performAsCurrentDrawingAppearance:(void (NS_NOESCAPE ^)(void))block;
@property (readonly) BOOL allowsVibrancy;
@end
@protocol NSAppearanceCustomization <NSObject>
@property (strong) NSAppearance *appearance;
@property (readonly, strong) NSAppearance *effectiveAppearance;
@end

@interface NSShadow : NSObject <NSCopying, NSSecureCoding>
@property NSSize shadowOffset;
@property CGFloat shadowBlurRadius;
@property (copy) NSColor *shadowColor;
- (void)set;
@end

@interface NSColor : NSObject <NSCopying, NSSecureCoding>
+ (NSColor *)colorWithCalibratedWhite:(CGFloat)white alpha:(CGFloat)alpha;
+ (NSColor *)colorWithCalibratedRed:(CGFloat)red green:(CGFloat)green blue:(CGFloat)blue alpha:(CGFloat)alpha;
+ (NSColor *)colorWithCalibratedHue:(CGFloat)hue saturation:(CGFloat)saturation brightness:(CGFloat)brightness alpha:(CGFloat)alpha;
+ (NSColor *)colorWithDeviceRed:(CGFloat)red green:(CGFloat)green blue:(CGFloat)blue alpha:(CGFloat)alpha;
+ (NSColor *)colorWithDeviceWhite:(CGFloat)white alpha:(CGFloat)alpha;
+ (NSColor *)colorWithSRGBRed:(CGFloat)red green:(CGFloat)green blue:(CGFloat)blue alpha:(CGFloat)alpha;
+ (NSColor *)colorWithWhite:(CGFloat)white alpha:(CGFloat)alpha;
+ (NSColor *)colorWithRed:(CGFloat)red green:(CGFloat)green blue:(CGFloat)blue alpha:(CGFloat)alpha;
+ (NSColor *)colorWithHue:(CGFloat)hue saturation:(CGFloat)saturation brightness:(CGFloat)brightness alpha:(CGFloat)alpha;
+ (NSColor *)colorWithDisplayP3Red:(CGFloat)red green:(CGFloat)green blue:(CGFloat)blue alpha:(CGFloat)alpha;
+ (NSColor *)colorWithCGColor:(CGColorRef)cgColor;
+ (NSColor *)colorWithPatternImage:(NSImage *)image;
+ (NSColor *)colorWithName:(NSString *)name dynamicProvider:(NSColor *(^)(NSAppearance *appearance))block;
+ (NSColor *)colorWithColorSpace:(NSColorSpace *)space components:(const CGFloat *)components count:(NSInteger)numberOfComponents;
@property (class, readonly, strong) NSColor *blackColor, *darkGrayColor, *lightGrayColor, *whiteColor, *grayColor, *redColor, *greenColor, *blueColor, *cyanColor, *yellowColor, *magentaColor, *orangeColor, *purpleColor, *brownColor, *clearColor;
@property (class, readonly, strong) NSColor *labelColor, *secondaryLabelColor, *tertiaryLabelColor, *quaternaryLabelColor, *linkColor, *placeholderTextColor, *windowFrameTextColor, *selectedMenuItemTextColor,
	*alternateSelectedControlTextColor, *separatorColor, *selectedTextBackgroundColor, *selectedTextColor, *selectedControlColor, *selectedControlTextColor, *disabledControlTextColor, *textColor, *textBackgroundColor,
	*controlColor, *controlBackgroundColor, *controlTextColor, *controlAccentColor, *windowBackgroundColor, *underPageBackgroundColor, *gridColor, *headerTextColor, *highlightColor, *shadowColor,
	*keyboardFocusIndicatorColor, *unemphasizedSelectedContentBackgroundColor, *selectedContentBackgroundColor, *unemphasizedSelectedTextBackgroundColor, *unemphasizedSelectedTextColor,
	*findHighlightColor, *scrubberTexturedBackgroundColor, *systemRedColor, *systemGreenColor, *systemBlueColor, *systemOrangeColor, *systemYellowColor, *systemBrownColor, *systemPinkColor,
	*systemPurpleColor, *systemGrayColor, *systemTealColor, *systemIndigoColor, *systemMintColor, *systemCyanColor, *scrollBarColor, *secondarySelectedControlColor, *selectedMenuItemColor, *alternatingContentBackgroundColors;
+ (NSArray<NSColor *> *)controlAlternatingRowBackgroundColors;
@property (readonly) CGFloat redComponent, greenComponent, blueComponent, alphaComponent, hueComponent, saturationComponent, brightnessComponent, whiteComponent;
@property (readonly) CGColorRef CGColor;
@property (readonly, copy) NSString *colorSpaceName;
@property (readonly, copy) NSString *localizedCatalogNameComponent, *localizedColorNameComponent;
- (NSColor *)colorUsingColorSpaceName:(NSString *)name;
- (NSColor *)colorUsingColorSpace:(NSColorSpace *)space;
- (NSColor *)colorUsingType:(NSInteger)type;
- (NSColor *)blendedColorWithFraction:(CGFloat)fraction ofColor:(NSColor *)color;
- (NSColor *)highlightWithLevel:(CGFloat)val;
- (NSColor *)shadowWithLevel:(CGFloat)val;
- (NSColor *)colorWithAlphaComponent:(CGFloat)alpha;
- (NSColor *)shadowWithLevel:(CGFloat)val;
- (void)getRed:(CGFloat *)red green:(CGFloat *)green blue:(CGFloat *)blue alpha:(CGFloat *)alpha;
- (void)getHue:(CGFloat *)hue saturation:(CGFloat *)saturation brightness:(CGFloat *)brightness alpha:(CGFloat *)alpha;
- (void)getWhite:(CGFloat *)white alpha:(CGFloat *)alpha;
- (void)getComponents:(CGFloat *)components;
@property (readonly) NSInteger numberOfComponents;
@property (readonly, strong) NSColorSpace *colorSpace;
- (void)set;
- (void)setFill;
- (void)setStroke;
- (NSColor *)colorWithSystemEffect:(NSInteger)systemEffect;
@end
enum { NSColorTypeComponentBased = 0, NSColorTypePattern = 1, NSColorTypeCatalog = 2 };

@interface NSFont : NSObject <NSCopying, NSSecureCoding>
+ (NSFont *)fontWithName:(NSString *)fontName size:(CGFloat)fontSize;
+ (NSFont *)fontWithDescriptor:(id)fontDescriptor size:(CGFloat)fontSize;
+ (NSFont *)systemFontOfSize:(CGFloat)fontSize;
+ (NSFont *)boldSystemFontOfSize:(CGFloat)fontSize;
+ (NSFont *)systemFontOfSize:(CGFloat)fontSize weight:(NSFontWeight)weight;
+ (NSFont *)monospacedSystemFontOfSize:(CGFloat)fontSize weight:(NSFontWeight)weight;
+ (NSFont *)monospacedDigitSystemFontOfSize:(CGFloat)fontSize weight:(NSFontWeight)weight;
+ (NSFont *)userFontOfSize:(CGFloat)fontSize;
+ (NSFont *)userFixedPitchFontOfSize:(CGFloat)fontSize;
+ (NSFont *)labelFontOfSize:(CGFloat)fontSize;
+ (NSFont *)menuFontOfSize:(CGFloat)fontSize;
+ (NSFont *)menuBarFontOfSize:(CGFloat)fontSize;
+ (NSFont *)messageFontOfSize:(CGFloat)fontSize;
+ (NSFont *)titleBarFontOfSize:(CGFloat)fontSize;
+ (NSFont *)toolTipsFontOfSize:(CGFloat)fontSize;
+ (NSFont *)paletteFontOfSize:(CGFloat)fontSize;
+ (NSFont *)controlContentFontOfSize:(CGFloat)fontSize;
+ (NSFont *)preferredFontForTextStyle:(NSString *)style options:(NSDictionary *)options;
+ (CGFloat)systemFontSize;
+ (CGFloat)smallSystemFontSize;
+ (CGFloat)labelFontSize;
+ (CGFloat)systemFontSizeForControlSize:(NSControlSize)controlSize;
@property (readonly, copy) NSString *fontName, *familyName, *displayName;
@property (readonly) CGFloat pointSize;
@property (readonly) CGFloat ascender, descender, leading, capHeight, xHeight, italicAngle, underlinePosition, underlineThickness;
@property (readonly) NSRect boundingRectForFont;
@property (readonly) BOOL isFixedPitch;
@property (readonly, strong) id fontDescriptor;
@property (readonly) NSUInteger numberOfGlyphs;
- (NSFont *)screenFont;
- (CGFloat)defaultLineHeightForFont;
- (NSSize)maximumAdvancement;
- (void)set;
@end

@interface NSFontManager : NSObject
@property (class, readonly) NSFontManager *sharedFontManager;
- (NSFont *)convertFont:(NSFont *)fontObj;
- (void)addFontTrait:(id)sender;
- (void)removeFontTrait:(id)sender;
- (void)modifyFont:(id)sender;
- (void)modifyFontViaPanel:(id)sender;
- (NSFont *)convertFont:(NSFont *)fontObj toHaveTrait:(NSFontTraitMask)trait;
- (NSFont *)convertFont:(NSFont *)fontObj toNotHaveTrait:(NSFontTraitMask)trait;
- (NSFont *)convertFont:(NSFont *)fontObj toSize:(CGFloat)size;
- (NSFont *)convertFont:(NSFont *)fontObj toFamily:(NSString *)family;
- (NSFont *)convertWeight:(BOOL)increaseFlag ofFont:(NSFont *)fontObj;
- (NSFontTraitMask)traitsOfFont:(NSFont *)fontObj;
- (NSArray<NSString *> *)availableFontFamilies;
- (NSArray<NSString *> *)availableFonts;
- (NSArray *)availableMembersOfFontFamily:(NSString *)fam;
- (NSFont *)fontWithFamily:(NSString *)family traits:(NSFontTraitMask)traits weight:(NSInteger)weight size:(CGFloat)size;
- (BOOL)fontNamed:(NSString *)fName hasTraits:(NSFontTraitMask)someTraits;
- (void)setSelectedFont:(NSFont *)fontObj isMultiple:(BOOL)flag;
- (NSFont *)selectedFont;
- (void)orderFrontFontPanel:(id)sender;
@end

@interface NSImageRep : NSObject <NSCopying, NSSecureCoding>
@property (readonly) NSSize size;
@property (readonly) NSInteger pixelsWide, pixelsHigh;
@end
@interface NSBitmapImageRep : NSImageRep
@property (readonly, strong) NSColorSpace *colorSpace;
- (instancetype)initWithData:(NSData *)data;
- (instancetype)initWithCGImage:(CGImageRef)cgImage;
- (instancetype)initWithFocusedViewRect:(NSRect)rect;
- (instancetype)initWithBitmapDataPlanes:(unsigned char **)planes pixelsWide:(NSInteger)width pixelsHigh:(NSInteger)height bitsPerSample:(NSInteger)bps samplesPerPixel:(NSInteger)spp hasAlpha:(BOOL)alpha isPlanar:(BOOL)isPlanar colorSpaceName:(NSString *)colorSpaceName bytesPerRow:(NSInteger)rBytes bitsPerPixel:(NSInteger)pBits;
+ (instancetype)imageRepWithData:(NSData *)data;
+ (NSData *)representationOfImageRepsInArray:(NSArray *)imageReps usingType:(NSBitmapImageFileType)storageType properties:(NSDictionary *)properties;
@property (readonly) CGImageRef CGImage;
@property (readonly) unsigned char *bitmapData;
@property (readonly) NSInteger bytesPerRow, bitsPerPixel, samplesPerPixel, bitsPerSample;
- (NSData *)representationUsingType:(NSBitmapImageFileType)storageType properties:(NSDictionary *)properties;
- (NSColor *)colorAtX:(NSInteger)x y:(NSInteger)y;
- (void)setColor:(NSColor *)color atX:(NSInteger)x y:(NSInteger)y;
- (void)getPixel:(NSUInteger *)p atX:(NSInteger)x y:(NSInteger)y;
@end

@interface NSImageSymbolConfiguration : NSObject <NSCopying, NSSecureCoding>
+ (instancetype)configurationWithPointSize:(CGFloat)pointSize weight:(NSFontWeight)weight;
+ (instancetype)configurationWithPointSize:(CGFloat)pointSize weight:(NSFontWeight)weight scale:(NSImageSymbolScale)scale;
+ (instancetype)configurationWithScale:(NSImageSymbolScale)scale;
+ (instancetype)configurationWithTextStyle:(NSString *)style;
+ (instancetype)configurationWithPaletteColors:(NSArray<NSColor *> *)paletteColors;
+ (instancetype)configurationWithHierarchicalColor:(NSColor *)hierarchicalColor;
+ (instancetype)configurationPreferringMonochrome;
+ (instancetype)configurationPreferringHierarchical;
- (instancetype)configurationByApplyingConfiguration:(NSImageSymbolConfiguration *)configuration;
@end

@interface NSImage : NSObject <NSCopying, NSSecureCoding, NSPasteboardWriting>
+ (NSImage *)imageNamed:(NSImageName)name;
+ (NSImage *)imageWithSystemSymbolName:(NSString *)symbolName accessibilityDescription:(NSString *)description;
+ (NSImage *)imageWithSystemSymbolName:(NSString *)symbolName variableValue:(double)value accessibilityDescription:(NSString *)description;
+ (NSImage *)imageWithSize:(NSSize)size flipped:(BOOL)drawingHandlerShouldBeCalledWithFlippedContext drawingHandler:(BOOL (^)(NSRect dstRect))drawingHandler;
+ (BOOL)canInitWithPasteboard:(NSPasteboard *)pasteboard;
+ (NSArray<NSString *> *)imageTypes;
+ (NSArray<NSString *> *)imageUnfilteredTypes;
- (instancetype)initWithSize:(NSSize)size;
- (instancetype)initWithData:(NSData *)data;
- (instancetype)initWithContentsOfFile:(NSString *)fileName;
- (instancetype)initWithContentsOfURL:(NSURL *)url;
- (instancetype)initByReferencingFile:(NSString *)fileName;
- (instancetype)initWithCGImage:(CGImageRef)cgImage size:(NSSize)size;
- (instancetype)initWithPasteboard:(NSPasteboard *)pasteboard;
- (instancetype)initWithDataIgnoringOrientation:(NSData *)data;
@property NSSize size;
@property (getter=isTemplate) BOOL template;
@property (readonly, copy) NSArray<NSImageRep *> *representations;
@property (getter=isFlipped) BOOL flipped;
@property (readonly) NSImageSymbolConfiguration *symbolConfiguration;
@property (copy) NSString *accessibilityDescription;
@property NSEdgeInsets capInsets;
@property (readonly) NSRect alignmentRect;
@property (readonly, strong) NSData *TIFFRepresentation;
- (NSData *)TIFFRepresentationUsingCompression:(NSUInteger)comp factor:(float)factor;
- (BOOL)setName:(NSImageName)string;
- (NSImageName)name;
- (void)drawInRect:(NSRect)rect;
- (void)drawAtPoint:(NSPoint)point fromRect:(NSRect)fromRect operation:(NSCompositingOperation)op fraction:(CGFloat)delta;
- (void)drawInRect:(NSRect)rect fromRect:(NSRect)fromRect operation:(NSCompositingOperation)op fraction:(CGFloat)delta;
- (void)drawInRect:(NSRect)dstSpacePortionRect fromRect:(NSRect)srcSpacePortionRect operation:(NSCompositingOperation)op fraction:(CGFloat)requestedAlpha respectFlipped:(BOOL)respectContextIsFlipped hints:(NSDictionary *)hints;
- (void)lockFocus;
- (void)lockFocusFlipped:(BOOL)flipped;
- (void)unlockFocus;
- (void)addRepresentation:(NSImageRep *)imageRep;
- (void)removeRepresentation:(NSImageRep *)imageRep;
- (CGImageRef)CGImageForProposedRect:(NSRect *)proposedDestRect context:(id)referenceContext hints:(NSDictionary *)hints;
- (NSImageRep *)bestRepresentationForRect:(NSRect)rect context:(id)referenceContext hints:(NSDictionary *)hints;
- (NSImage *)imageWithSymbolConfiguration:(NSImageSymbolConfiguration *)configuration;
- (void)recache;
@end

@interface NSMenuItem : NSObject <NSCopying, NSSecureCoding, NSValidatedUserInterfaceItem>
+ (NSMenuItem *)separatorItem;
+ (NSMenuItem *)sectionHeaderWithTitle:(NSString *)title;
- (instancetype)initWithTitle:(NSString *)string action:(SEL)selector keyEquivalent:(NSString *)charCode;
@property (assign) NSMenu *menu;
@property (readonly) BOOL hasSubmenu;
@property (strong) NSMenu *submenu;
@property (readonly) NSMenuItem *parentItem;
@property (copy) NSString *title;
@property (copy) NSAttributedString *attributedTitle;
@property (getter=isSeparatorItem, readonly) BOOL separatorItem;
@property (copy) NSString *keyEquivalent;
@property NSEventModifierFlags keyEquivalentModifierMask;
@property (copy) NSString *userKeyEquivalent;
@property NSInteger tag;
@property NSControlStateValue state;
@property (getter=isEnabled) BOOL enabled;
@property (getter=isHidden) BOOL hidden;
@property (readonly, getter=isHiddenOrHasHiddenAncestor) BOOL hiddenOrHasHiddenAncestor;
@property (assign) id target;
@property SEL action;
@property (strong) NSImage *image;
@property (strong) NSImage *onStateImage, *offStateImage, *mixedStateImage;
@property (strong) id representedObject;
@property (strong) NSView *view;
@property (getter=isHighlighted, readonly) BOOL highlighted;
@property NSInteger indentationLevel;
@property (copy) NSString *toolTip;
@property (getter=isAlternate) BOOL alternate;
@property (copy) NSString *subtitle;
@property (class, readonly) BOOL usesUserKeyEquivalents;
@end

@interface NSMenu : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithTitle:(NSString *)title;
@property (copy) NSString *title;
@property (assign) NSMenu *supermenu;
@property (readonly, copy) NSArray<NSMenuItem *> *itemArray;
@property (readonly) NSInteger numberOfItems;
@property (assign) id<NSMenuDelegate> delegate;
@property BOOL autoenablesItems;
@property (readonly, strong) NSMenuItem *highlightedItem;
@property CGFloat minimumWidth;
@property (readonly) NSSize size;
@property BOOL showsStateColumn;
@property (class) BOOL menuBarVisible;
- (void)addItem:(NSMenuItem *)newItem;
- (NSMenuItem *)addItemWithTitle:(NSString *)string action:(SEL)selector keyEquivalent:(NSString *)charCode;
- (void)insertItem:(NSMenuItem *)newItem atIndex:(NSInteger)index;
- (NSMenuItem *)insertItemWithTitle:(NSString *)string action:(SEL)selector keyEquivalent:(NSString *)charCode atIndex:(NSInteger)index;
- (void)removeItem:(NSMenuItem *)item;
- (void)removeItemAtIndex:(NSInteger)index;
- (void)removeAllItems;
- (NSMenuItem *)itemAtIndex:(NSInteger)index;
- (NSMenuItem *)itemWithTitle:(NSString *)title;
- (NSMenuItem *)itemWithTag:(NSInteger)tag;
- (NSInteger)indexOfItem:(NSMenuItem *)item;
- (NSInteger)indexOfItemWithTitle:(NSString *)title;
- (NSInteger)indexOfItemWithTag:(NSInteger)tag;
- (NSInteger)indexOfItemWithTarget:(id)target andAction:(SEL)actionSelector;
- (NSInteger)indexOfItemWithRepresentedObject:(id)object;
- (NSInteger)indexOfItemWithSubmenu:(NSMenu *)submenu;
- (void)setSubmenu:(NSMenu *)menu forItem:(NSMenuItem *)item;
- (void)update;
- (BOOL)performKeyEquivalent:(NSEvent *)event;
- (void)popUpMenuPositioningItem:(NSMenuItem *)item atLocation:(NSPoint)location inView:(NSView *)view;
- (void)cancelTracking;
+ (void)popUpContextMenu:(NSMenu *)menu withEvent:(NSEvent *)event forView:(NSView *)view;
+ (void)popUpContextMenu:(NSMenu *)menu withEvent:(NSEvent *)event forView:(NSView *)view withFont:(NSFont *)font;
@end

@interface NSPasteboard : NSObject
@property (class, readonly, strong) NSPasteboard *generalPasteboard;
+ (NSPasteboard *)pasteboardWithName:(NSPasteboardName)name;
+ (NSPasteboard *)pasteboardWithUniqueName;
@property (readonly, copy) NSPasteboardName name;
@property (readonly) NSInteger changeCount;
@property (readonly, copy) NSArray<NSPasteboardType> *types;
- (NSInteger)clearContents;
- (BOOL)writeObjects:(NSArray<id<NSPasteboardWriting>> *)objects;
- (NSArray *)readObjectsForClasses:(NSArray<Class> *)classArray options:(NSDictionary<NSString *, id> *)options;
- (BOOL)canReadObjectForClasses:(NSArray<Class> *)classArray options:(NSDictionary<NSString *, id> *)options;
- (NSInteger)declareTypes:(NSArray<NSPasteboardType> *)newTypes owner:(id)newOwner;
- (BOOL)setData:(NSData *)data forType:(NSPasteboardType)dataType;
- (BOOL)setString:(NSString *)string forType:(NSPasteboardType)dataType;
- (BOOL)setPropertyList:(id)plist forType:(NSPasteboardType)dataType;
- (NSData *)dataForType:(NSPasteboardType)dataType;
- (NSString *)stringForType:(NSPasteboardType)dataType;
- (id)propertyListForType:(NSPasteboardType)dataType;
- (NSPasteboardType)availableTypeFromArray:(NSArray<NSPasteboardType> *)types;
@property (readonly, copy) NSArray<NSPasteboardItem *> *pasteboardItems;
@end

@interface NSSound : NSObject <NSCopying, NSSecureCoding>
+ (NSSound *)soundNamed:(NSString *)name;
- (instancetype)initWithContentsOfFile:(NSString *)path byReference:(BOOL)byRef;
- (instancetype)initWithContentsOfURL:(NSURL *)url byReference:(BOOL)byRef;
- (BOOL)play;
- (BOOL)pause;
- (BOOL)resume;
- (BOOL)stop;
@property (getter=isPlaying, readonly) BOOL playing;
@property (readonly) NSTimeInterval duration;
@property float volume;
@property BOOL loops;
@property NSTimeInterval currentTime;
@end

@interface NSGraphicsContext : NSObject
@property (class, strong) NSGraphicsContext *currentContext;
+ (NSGraphicsContext *)graphicsContextWithBitmapImageRep:(NSBitmapImageRep *)bitmapRep;
+ (NSGraphicsContext *)graphicsContextWithCGContext:(CGContextRef)graphicsPort flipped:(BOOL)initialFlippedState;
+ (void)saveGraphicsState;
+ (void)restoreGraphicsState;
@property (readonly) CGContextRef CGContext;
@property (readonly, strong) CIContext *CIContext;
@property (readonly, getter=isFlipped) BOOL flipped;
@property BOOL shouldAntialias;
@property NSInteger imageInterpolation;
@property NSCompositingOperation compositingOperation;
- (void)saveGraphicsState;
- (void)restoreGraphicsState;
- (void)flushGraphics;
@end

@interface NSBezierPath : NSObject <NSCopying, NSSecureCoding>
+ (NSBezierPath *)bezierPath;
+ (NSBezierPath *)bezierPathWithRect:(NSRect)rect;
+ (NSBezierPath *)bezierPathWithOvalInRect:(NSRect)rect;
+ (NSBezierPath *)bezierPathWithRoundedRect:(NSRect)rect xRadius:(CGFloat)xRadius yRadius:(CGFloat)yRadius;
+ (void)fillRect:(NSRect)rect;
+ (void)strokeRect:(NSRect)rect;
+ (void)strokeLineFromPoint:(NSPoint)point1 toPoint:(NSPoint)point2;
+ (void)clipRect:(NSRect)rect;
+ (CGFloat)defaultLineWidth;
+ (void)setDefaultLineWidth:(CGFloat)lineWidth;
@property CGFloat lineWidth;
@property NSLineCapStyle lineCapStyle;
@property NSLineJoinStyle lineJoinStyle;
@property NSWindingRule windingRule;
@property CGFloat flatness;
@property CGFloat miterLimit;
@property (readonly, getter=isEmpty) BOOL empty;
@property (readonly) NSRect bounds;
@property (readonly) NSRect controlPointBounds;
@property (readonly) NSPoint currentPoint;
@property (readonly) NSInteger elementCount;
@property (readonly) CGPathRef CGPath;
- (void)moveToPoint:(NSPoint)point;
- (void)lineToPoint:(NSPoint)point;
- (void)curveToPoint:(NSPoint)endPoint controlPoint1:(NSPoint)controlPoint1 controlPoint2:(NSPoint)controlPoint2;
- (void)closePath;
- (void)removeAllPoints;
- (void)relativeMoveToPoint:(NSPoint)point;
- (void)relativeLineToPoint:(NSPoint)point;
- (void)appendBezierPath:(NSBezierPath *)path;
- (void)appendBezierPathWithRect:(NSRect)rect;
- (void)appendBezierPathWithOvalInRect:(NSRect)rect;
- (void)appendBezierPathWithRoundedRect:(NSRect)rect xRadius:(CGFloat)xRadius yRadius:(CGFloat)yRadius;
- (void)appendBezierPathWithArcWithCenter:(NSPoint)center radius:(CGFloat)radius startAngle:(CGFloat)startAngle endAngle:(CGFloat)endAngle;
- (void)appendBezierPathWithArcWithCenter:(NSPoint)center radius:(CGFloat)radius startAngle:(CGFloat)startAngle endAngle:(CGFloat)endAngle clockwise:(BOOL)clockwise;
- (void)setLineDash:(const CGFloat *)pattern count:(NSInteger)count phase:(CGFloat)phase;
- (void)getLineDash:(CGFloat *)pattern count:(NSInteger *)count phase:(CGFloat *)phase;
- (void)stroke;
- (void)fill;
- (void)addClip;
- (void)setClip;
- (BOOL)containsPoint:(NSPoint)point;
- (void)transformUsingAffineTransform:(NSAffineTransform *)transform;
- (NSBezierPath *)bezierPathByFlatteningPath;
- (NSBezierPath *)bezierPathByReversingPath;
@end

@interface NSGradient : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithStartingColor:(NSColor *)startingColor endingColor:(NSColor *)endingColor;
- (instancetype)initWithColors:(NSArray<NSColor *> *)colorArray;
- (instancetype)initWithColorsAndLocations:(NSColor *)firstColor, ...;
- (instancetype)initWithColors:(NSArray<NSColor *> *)colorArray atLocations:(const CGFloat *)locations colorSpace:(id)colorSpace;
- (void)drawInRect:(NSRect)rect angle:(CGFloat)angle;
- (void)drawInBezierPath:(NSBezierPath *)path angle:(CGFloat)angle;
- (void)drawFromPoint:(NSPoint)startingPoint toPoint:(NSPoint)endingPoint options:(NSUInteger)options;
- (void)drawFromCenter:(NSPoint)startCenter radius:(CGFloat)startRadius toCenter:(NSPoint)endCenter radius:(CGFloat)endRadius options:(NSUInteger)options;
- (void)drawInRect:(NSRect)rect relativeCenterPosition:(NSPoint)relativeCenterPosition;
@property (readonly) NSInteger numberOfColorStops;
@end
enum { NSGradientDrawsBeforeStartingLocation = 1 << 0, NSGradientDrawsAfterEndingLocation = 1 << 1 };

@interface NSParagraphStyle : NSObject <NSCopying, NSMutableCopying, NSSecureCoding>
@property (class, readonly, copy) NSParagraphStyle *defaultParagraphStyle;
@property (readonly) CGFloat lineSpacing, paragraphSpacing, paragraphSpacingBefore, firstLineHeadIndent, headIndent, tailIndent, minimumLineHeight, maximumLineHeight, lineHeightMultiple;
@property (readonly) NSTextAlignment alignment;
@property (readonly) NSLineBreakMode lineBreakMode;
@property (readonly, copy) NSArray *tabStops;
@end
@interface NSMutableParagraphStyle : NSParagraphStyle
@property CGFloat lineSpacing, paragraphSpacing, paragraphSpacingBefore, firstLineHeadIndent, headIndent, tailIndent, minimumLineHeight, maximumLineHeight, lineHeightMultiple;
@property NSTextAlignment alignment;
@property NSLineBreakMode lineBreakMode;
@property (copy) NSArray *tabStops;
@property float hyphenationFactor;
@end

@interface NSString (NSStringDrawing)
- (NSSize)sizeWithAttributes:(NSDictionary<NSAttributedStringKey, id> *)attrs;
- (void)drawAtPoint:(NSPoint)point withAttributes:(NSDictionary<NSAttributedStringKey, id> *)attrs;
- (void)drawInRect:(NSRect)rect withAttributes:(NSDictionary<NSAttributedStringKey, id> *)attrs;
- (NSRect)boundingRectWithSize:(NSSize)size options:(NSStringDrawingOptions)options attributes:(NSDictionary<NSAttributedStringKey, id> *)attributes;
- (void)drawWithRect:(NSRect)rect options:(NSStringDrawingOptions)options attributes:(NSDictionary<NSAttributedStringKey, id> *)attributes;
@end
@interface NSAttributedString (NSStringDrawing)
- (NSSize)size;
- (void)drawAtPoint:(NSPoint)point;
- (void)drawInRect:(NSRect)rect;
- (NSRect)boundingRectWithSize:(NSSize)size options:(NSStringDrawingOptions)options;
- (void)drawWithRect:(NSRect)rect options:(NSStringDrawingOptions)options;
@end

@interface NSBundle (NSBundleImageExtension)
- (NSImage *)imageForResource:(NSImageName)name;
- (NSString *)pathForImageResource:(NSImageName)name;
- (NSURL *)URLForImageResource:(NSImageName)name;
@end
enum { NSRectEdgeMinX = 0, NSRectEdgeMinY = 1, NSRectEdgeMaxX = 2, NSRectEdgeMaxY = 3 };

@interface NSIndexPath (NSCollectionViewAdditions)
+ (NSIndexPath *)indexPathForItem:(NSInteger)item inSection:(NSInteger)section;
@property (readonly) NSInteger section;
@property (readonly) NSInteger item;
@end

void NSRectClip(NSRect rect);
void NSUpdateDynamicServices(void);
