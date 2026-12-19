/* AppKit declarations (see AppKitBase.h): view controllers, windows, the application, workspace, alerts and panels. */
#import <AppKit/AppKitViews.h>

@interface NSViewController : NSResponder <NSCoding, NSUserInterfaceItemIdentification>
- (instancetype)initWithNibName:(NSString *)nibNameOrNil bundle:(NSBundle *)nibBundleOrNil;
@property (copy) NSString *title;
@property (strong) NSView *view;
@property (readonly) BOOL isViewLoaded;
@property (readonly, copy) NSString *nibName;
@property (readonly, strong) NSBundle *nibBundle;
@property (strong) id representedObject;
@property (readonly, assign) NSViewController *parentViewController;
@property (copy) NSArray<__kindof NSViewController *> *childViewControllers;
@property (readonly, assign) NSViewController *presentingViewController;
@property (readonly, copy) NSArray<NSViewController *> *presentedViewControllers;
@property NSSize preferredContentSize;
@property (readonly, strong) NSStoryboard *storyboard;
- (void)loadView;
- (void)viewDidLoad;
- (void)viewWillAppear;
- (void)viewDidAppear;
- (void)viewWillDisappear;
- (void)viewDidDisappear;
- (void)viewWillLayout;
- (void)viewDidLayout;
- (void)addChildViewController:(NSViewController *)childViewController;
- (void)insertChildViewController:(NSViewController *)childViewController atIndex:(NSInteger)index;
- (void)removeChildViewControllerAtIndex:(NSInteger)index;
- (void)removeFromParentViewController;
- (void)presentViewControllerAsSheet:(NSViewController *)viewController;
- (void)presentViewControllerAsModalWindow:(NSViewController *)viewController;
- (void)presentViewController:(NSViewController *)viewController asPopoverRelativeToRect:(NSRect)positioningRect ofView:(NSView *)positioningView preferredEdge:(NSRectEdge)preferredEdge behavior:(NSPopoverBehavior)behavior;
- (void)dismissViewController:(NSViewController *)viewController;
- (void)dismissController:(id)sender;
- (void)transitionFromViewController:(NSViewController *)fromViewController toViewController:(NSViewController *)toViewController options:(NSUInteger)options completionHandler:(void (^)(void))completion;
- (void)updateViewConstraints;
@end

@interface NSWindowController : NSResponder <NSSeguePerforming>
- (instancetype)initWithWindow:(NSWindow *)window;
- (instancetype)initWithWindowNibName:(NSString *)windowNibName;
@property (strong) NSWindow *window;
@property (strong) NSViewController *contentViewController;
@property (strong) NSDocument *document;
@property (readonly, getter=isWindowLoaded) BOOL windowLoaded;
@property (readonly, copy) NSString *windowNibName;
@property (copy) NSString *windowFrameAutosaveName;
- (void)showWindow:(id)sender;
- (void)close;
- (void)windowDidLoad;
- (void)windowWillLoad;
- (void)loadWindow;
@end

@interface NSWindow : NSResponder <NSAnimatablePropertyContainer, NSUserInterfaceValidations, NSUserInterfaceItemIdentification, NSAppearanceCustomization, NSAccessibility>
+ (NSRect)frameRectForContentRect:(NSRect)cRect styleMask:(NSWindowStyleMask)style;
+ (NSRect)contentRectForFrameRect:(NSRect)fRect styleMask:(NSWindowStyleMask)style;
+ (CGFloat)minFrameWidthWithTitle:(NSString *)title styleMask:(NSWindowStyleMask)style;
+ (NSWindow *)windowWithContentViewController:(NSViewController *)contentViewController;
+ (NSButton *)standardWindowButton:(NSWindowButton)b forStyleMask:(NSWindowStyleMask)styleMask;
+ (BOOL)allowsAutomaticWindowTabbing;
+ (void)setAllowsAutomaticWindowTabbing:(BOOL)allowsAutomaticWindowTabbing;
+ (void)removeFrameUsingName:(NSWindowFrameAutosaveName)name;
- (instancetype)initWithContentRect:(NSRect)contentRect styleMask:(NSWindowStyleMask)style backing:(NSBackingStoreType)backingStoreType defer:(BOOL)flag;
- (instancetype)initWithContentRect:(NSRect)contentRect styleMask:(NSWindowStyleMask)style backing:(NSBackingStoreType)backingStoreType defer:(BOOL)flag screen:(NSScreen *)screen;
@property (copy) NSString *title;
@property (copy) NSString *subtitle;
@property NSWindowTitleVisibility titleVisibility;
@property BOOL titlebarAppearsTransparent;
@property NSTitlebarSeparatorStyle titlebarSeparatorStyle;
@property (strong) NSToolbar *toolbar;
@property NSWindowToolbarStyle toolbarStyle;
@property (readonly) NSRect contentLayoutRect;
@property (readonly, strong) id contentLayoutGuide;
@property (strong) __kindof NSView *contentView;
@property (strong) NSViewController *contentViewController;
@property (assign) id<NSWindowDelegate> delegate;
@property (strong) NSWindowController *windowController;
@property NSWindowStyleMask styleMask;
@property (readonly) NSRect frame;
@property NSSize contentMinSize, contentMaxSize, minSize, maxSize, resizeIncrements, contentResizeIncrements, aspectRatio, contentAspectRatio;
@property NSWindowLevel level;
@property NSWindowCollectionBehavior collectionBehavior;
@property (copy) NSColor *backgroundColor;
@property (getter=isOpaque) BOOL opaque;
@property BOOL hasShadow;
@property CGFloat alphaValue;
@property BOOL ignoresMouseEvents;
@property (getter=isMovableByWindowBackground) BOOL movableByWindowBackground;
@property (getter=isMovable) BOOL movable;
@property (getter=isReleasedWhenClosed) BOOL releasedWhenClosed;
@property (readonly, getter=isVisible) BOOL visible;
@property (readonly, getter=isKeyWindow) BOOL keyWindow;
@property (readonly, getter=isMainWindow) BOOL mainWindow;
@property (readonly, getter=isMiniaturized) BOOL miniaturized;
@property (readonly, getter=isZoomed) BOOL zoomed;
@property (readonly, getter=isSheet) BOOL sheet;
@property (readonly, getter=isOnActiveSpace) BOOL onActiveSpace;
@property (getter=isDocumentEdited) BOOL documentEdited;
@property (getter=isRestorable) BOOL restorable;
@property (getter=isExcludedFromWindowsMenu) BOOL excludedFromWindowsMenu;
@property BOOL hidesOnDeactivate;
@property BOOL canHide;
@property (readonly, strong) NSScreen *screen;
@property (readonly, strong) NSResponder *firstResponder;
@property (assign) NSView *initialFirstResponder;
@property (copy) NSURL *representedURL;
@property (copy) NSString *representedFilename;
@property (readonly) NSInteger windowNumber;
@property (readonly) CGFloat backingScaleFactor;
@property (readonly) NSWindowOcclusionState occlusionState;
@property BOOL acceptsMouseMovedEvents;
@property BOOL preventsApplicationTerminationWhenModal;
@property BOOL allowsToolTipsWhenApplicationIsInactive;
@property BOOL autorecalculatesKeyViewLoop;
@property (readonly) BOOL canBecomeKeyWindow;
@property (readonly) BOOL canBecomeMainWindow;
@property (strong) NSButtonCell *defaultButtonCell;
@property (strong) NSAppearance *appearance;
@property (readonly, strong) NSAppearance *effectiveAppearance;
@property NSWindowTabbingMode tabbingMode;
@property (copy) NSWindowTabbingIdentifier tabbingIdentifier;
@property (readonly, copy) NSArray<NSWindow *> *tabbedWindows;
@property (readonly, strong) NSWindowTabGroup *tabGroup;
@property (readonly, copy) NSArray<NSWindow *> *sheets;
@property (readonly, assign) NSWindow *sheetParent;
@property (readonly, strong) NSWindow *attachedSheet;
@property (readonly, assign) NSWindow *parentWindow;
@property (readonly, copy) NSArray<NSWindow *> *childWindows;
@property (readonly, copy) NSArray<NSTitlebarAccessoryViewController *> *titlebarAccessoryViewControllers;
@property (readonly, copy) NSWindowFrameAutosaveName frameAutosaveName;
@property NSInteger animationBehavior;
@property (readonly, copy) NSDictionary<NSString *, id> *deviceDescription;
@property (readonly) NSInteger gState;
- (void)setFrame:(NSRect)frameRect display:(BOOL)flag;
- (void)setFrame:(NSRect)frameRect display:(BOOL)displayFlag animate:(BOOL)animateFlag;
- (void)setFrameOrigin:(NSPoint)point;
- (void)setFrameTopLeftPoint:(NSPoint)point;
- (NSPoint)cascadeTopLeftFromPoint:(NSPoint)topLeftPoint;
- (void)setContentSize:(NSSize)size;
- (NSRect)frameRectForContentRect:(NSRect)contentRect;
- (NSRect)contentRectForFrameRect:(NSRect)frameRect;
- (void)center;
- (void)makeKeyAndOrderFront:(id)sender;
- (void)orderFront:(id)sender;
- (void)orderBack:(id)sender;
- (void)orderOut:(id)sender;
- (void)orderFrontRegardless;
- (void)orderWindow:(NSWindowOrderingMode)place relativeTo:(NSInteger)otherWin;
- (void)performWindowDragWithEvent:(NSEvent *)event;
- (BOOL)validateMenuItem:(NSMenuItem *)item;
- (void)makeKeyWindow;
- (void)makeMainWindow;
- (void)becomeKeyWindow;
- (void)resignKeyWindow;
- (void)close;
- (void)performClose:(id)sender;
- (void)miniaturize:(id)sender;
- (void)deminiaturize:(id)sender;
- (void)performMiniaturize:(id)sender;
- (void)zoom:(id)sender;
- (void)performZoom:(id)sender;
- (void)toggleFullScreen:(id)sender;
- (BOOL)makeFirstResponder:(NSResponder *)responder;
- (void)invalidateShadow;
- (void)display;
- (void)displayIfNeeded;
- (void)update;
- (void)disableScreenUpdatesUntilFlush;
- (void)flushWindow;
- (void)disableFlushWindow;
- (void)enableFlushWindow;
- (NSButton *)standardWindowButton:(NSWindowButton)b;
- (void)addTitlebarAccessoryViewController:(NSTitlebarAccessoryViewController *)childViewController;
- (void)removeTitlebarAccessoryViewControllerAtIndex:(NSInteger)index;
- (void)beginSheet:(NSWindow *)sheetWindow completionHandler:(void (^)(NSModalResponse returnCode))handler;
- (void)endSheet:(NSWindow *)sheetWindow;
- (void)endSheet:(NSWindow *)sheetWindow returnCode:(NSModalResponse)returnCode;
- (BOOL)setFrameUsingName:(NSWindowFrameAutosaveName)name;
- (BOOL)setFrameAutosaveName:(NSWindowFrameAutosaveName)name;
- (void)saveFrameUsingName:(NSWindowFrameAutosaveName)name;
- (NSString *)stringWithSavedFrame;
- (void)setFrameFromString:(NSString *)string;
- (NSPoint)mouseLocationOutsideOfEventStream;
- (NSPoint)convertPointToScreen:(NSPoint)point;
- (NSPoint)convertPointFromScreen:(NSPoint)point;
- (NSRect)convertRectToScreen:(NSRect)rect;
- (NSRect)convertRectFromScreen:(NSRect)rect;
- (NSRect)convertRectToBacking:(NSRect)rect;
- (NSRect)convertRectFromBacking:(NSRect)rect;
- (NSEvent *)nextEventMatchingMask:(NSEventMask)mask;
- (NSEvent *)nextEventMatchingMask:(NSEventMask)mask untilDate:(NSDate *)expiration inMode:(NSRunLoopMode)mode dequeue:(BOOL)deqFlag;
- (void)sendEvent:(NSEvent *)event;
- (void)postEvent:(NSEvent *)event atStart:(BOOL)flag;
- (BOOL)performKeyEquivalent:(NSEvent *)event;
- (void)selectNextKeyView:(id)sender;
- (void)selectPreviousKeyView:(id)sender;
- (void)recalculateKeyViewLoop;
- (void)setIsVisible:(BOOL)flag;
- (void)addChildWindow:(NSWindow *)childWin ordered:(NSWindowOrderingMode)place;
- (void)removeChildWindow:(NSWindow *)childWin;
- (void)addTabbedWindow:(NSWindow *)window ordered:(NSWindowOrderingMode)ordered;
- (void)selectNextTab:(id)sender;
- (void)selectPreviousTab:(id)sender;
- (void)toggleTabBar:(id)sender;
- (void)toggleTabOverview:(id)sender;
- (void)mergeAllWindows:(id)sender;
- (void)moveTabToNewWindow:(id)sender;
- (void)registerForDraggedTypes:(NSArray<NSPasteboardType> *)newTypes;
- (void)unregisterDraggedTypes;
- (void)useOptimizedDrawing:(BOOL)flag;
- (void)cacheImageInRect:(NSRect)rect;
- (void)restoreCachedImage;
- (void)print:(id)sender;
- (void)runToolbarCustomizationPalette:(id)sender;
- (void)toggleToolbarShown:(id)sender;
- (void)layoutIfNeeded;
@end

@interface NSPanel : NSWindow
@property (getter=isFloatingPanel) BOOL floatingPanel;
@property BOOL becomesKeyOnlyIfNeeded;
@property BOOL worksWhenModal;
@end

@interface NSDockTile : NSObject
@property (readonly) NSSize size;
@property (strong) NSView *contentView;
@property BOOL showsApplicationBadge;
@property (copy) NSString *badgeLabel;
@property (readonly, assign) id owner;
- (void)display;
@end

@interface NSApplication : NSResponder <NSUserInterfaceValidations>
@property (class, readonly, strong) NSApplication *sharedApplication;
@property (assign) id<NSApplicationDelegate> delegate;
@property (strong) NSMenu *mainMenu;
@property (strong) NSMenu *windowsMenu;
@property (strong) NSMenu *servicesMenu;
@property (strong) NSMenu *helpMenu;
@property (readonly, copy) NSArray<NSWindow *> *windows;
@property (readonly, copy) NSArray<NSWindow *> *orderedWindows;
@property (readonly, strong) NSWindow *keyWindow;
@property (readonly, strong) NSWindow *mainWindow;
@property (readonly, getter=isActive) BOOL active;
@property (readonly, getter=isHidden) BOOL hidden;
@property (readonly, getter=isRunning) BOOL running;
@property (readonly, strong) NSEvent *currentEvent;
@property (readonly, strong) NSDockTile *dockTile;
@property (strong) NSImage *applicationIconImage;
@property NSApplicationPresentationOptions presentationOptions;
@property (readonly) NSApplicationPresentationOptions currentSystemPresentationOptions;
@property (assign) id servicesProvider;
@property (strong) NSAppearance *appearance;
@property (readonly, strong) NSAppearance *effectiveAppearance;
@property (readonly) BOOL isFullKeyboardAccessEnabled;
@property (readonly, strong) NSWindow *modalWindow;
- (BOOL)setActivationPolicy:(NSApplicationActivationPolicy)activationPolicy;
- (NSApplicationActivationPolicy)activationPolicy;
- (void)finishLaunching;
- (void)run;
- (void)stop:(id)sender;
- (void)terminate:(id)sender;
- (void)activateIgnoringOtherApps:(BOOL)flag;
- (void)activate;
- (void)deactivate;
- (void)hide:(id)sender;
- (void)unhide:(id)sender;
- (void)unhideWithoutActivation;
- (void)hideOtherApplications:(id)sender;
- (void)unhideAllApplications:(id)sender;
- (BOOL)sendAction:(SEL)action to:(id)target from:(id)sender;
- (id)targetForAction:(SEL)action;
- (id)targetForAction:(SEL)action to:(id)target from:(id)sender;
- (BOOL)tryToPerform:(SEL)action with:(id)object;
- (void)updateWindows;
- (void)setWindowsNeedUpdate:(BOOL)needUpdate;
- (void)makeWindowsPerform:(SEL)selector inOrder:(BOOL)flag;
- (NSWindow *)windowWithWindowNumber:(NSInteger)windowNum;
- (NSEvent *)nextEventMatchingMask:(NSEventMask)mask untilDate:(NSDate *)expiration inMode:(NSRunLoopMode)mode dequeue:(BOOL)deqFlag;
- (void)discardEventsMatchingMask:(NSEventMask)mask beforeEvent:(NSEvent *)lastEvent;
- (void)postEvent:(NSEvent *)event atStart:(BOOL)flag;
- (void)sendEvent:(NSEvent *)event;
- (NSInteger)runModalForWindow:(NSWindow *)window;
- (void)stopModal;
- (void)stopModalWithCode:(NSInteger)returnCode;
- (void)abortModal;
- (NSModalSession)beginModalSessionForWindow:(NSWindow *)window;
- (NSInteger)runModalSession:(NSModalSession)session;
- (void)endModalSession:(NSModalSession)session;
- (void)orderFrontStandardAboutPanel:(id)sender;
- (void)orderFrontStandardAboutPanelWithOptions:(NSDictionary<NSString *, id> *)optionsDictionary;
- (void)orderFrontCharacterPalette:(id)sender;
- (NSInteger)requestUserAttention:(NSRequestUserAttentionType)requestType;
- (void)cancelUserAttentionRequest:(NSInteger)request;
- (void)registerServicesMenuSendTypes:(NSArray<NSPasteboardType> *)sendTypes returnTypes:(NSArray<NSPasteboardType> *)returnTypes;
- (void)replyToApplicationShouldTerminate:(BOOL)shouldTerminate;
- (void)replyToOpenOrPrint:(NSApplicationDelegateReply)reply;
- (void)reportException:(NSException *)exception;
- (void)arrangeInFront:(id)sender;
- (void)showHelp:(id)sender;
- (void)miniaturizeAll:(id)sender;
- (void)addWindowsItem:(NSWindow *)win title:(NSString *)string filename:(BOOL)isFilename;
- (void)changeWindowsItem:(NSWindow *)win title:(NSString *)string filename:(BOOL)isFilename;
- (void)removeWindowsItem:(NSWindow *)win;
- (void)updateWindowsItem:(NSWindow *)win;
- (void)registerUserInterfaceItemSearchHandler:(id)handler;
- (void)toggleTouchBarCustomizationPalette:(id)sender;
- (void)activateContextHelpMode:(id)sender;
- (NSArray *)orderedDocuments;
- (void)beginSheet:(NSWindow *)sheet modalForWindow:(NSWindow *)docWindow modalDelegate:(id)modalDelegate didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (void)endSheet:(NSWindow *)sheet;
- (void)endSheet:(NSWindow *)sheet returnCode:(NSInteger)returnCode;
- (void)yieldActivationToApplication:(NSRunningApplication *)application;
- (void)yieldActivationToApplicationWithBundleIdentifier:(NSString *)bundleIdentifier;
@end

@interface NSRunningApplication : NSObject
+ (NSArray<NSRunningApplication *> *)runningApplicationsWithBundleIdentifier:(NSString *)bundleIdentifier;
+ (NSRunningApplication *)runningApplicationWithProcessIdentifier:(pid_t)pid;
@property (class, readonly, strong) NSRunningApplication *currentApplication;
@property (readonly, getter=isTerminated) BOOL terminated;
@property (readonly, getter=isFinishedLaunching) BOOL finishedLaunching;
@property (readonly, getter=isHidden) BOOL hidden;
@property (readonly, getter=isActive) BOOL active;
@property (readonly) NSApplicationActivationPolicy activationPolicy;
@property (readonly, copy) NSString *localizedName;
@property (readonly, copy) NSString *bundleIdentifier;
@property (readonly, copy) NSURL *bundleURL;
@property (readonly, copy) NSURL *executableURL;
@property (readonly) pid_t processIdentifier;
@property (readonly, copy) NSDate *launchDate;
@property (readonly, strong) NSImage *icon;
- (BOOL)hide;
- (BOOL)unhide;
- (BOOL)activateWithOptions:(NSApplicationActivationOptions)options;
- (BOOL)terminate;
- (BOOL)forceTerminate;
@end

@interface NSWorkspaceOpenConfiguration : NSObject <NSCopying>
+ (instancetype)configuration;
@property BOOL activates;
@property BOOL addsToRecentItems;
@property BOOL allowsRunningApplicationSubstitution;
@property BOOL createsNewApplicationInstance;
@property BOOL hides;
@property BOOL hidesOthers;
@property BOOL promptsUserIfNeeded;
@property BOOL requiresUniversalLinks;
@property (copy) NSArray<NSString *> *arguments;
@property (copy) NSDictionary<NSString *, NSString *> *environment;
@property (copy) NSAppleEventDescriptor *appleEvent;
@end

@interface NSWorkspace : NSObject
@property (class, readonly, strong) NSWorkspace *sharedWorkspace;
@property (readonly, strong) NSNotificationCenter *notificationCenter;
@property (readonly, copy) NSArray<NSRunningApplication *> *runningApplications;
@property (readonly, strong) NSRunningApplication *frontmostApplication;
@property (readonly, strong) NSRunningApplication *menuBarOwningApplication;
@property (readonly) BOOL accessibilityDisplayShouldReduceMotion;
@property (readonly) BOOL accessibilityDisplayShouldIncreaseContrast;
@property (readonly) BOOL accessibilityDisplayShouldReduceTransparency;
@property (readonly) BOOL accessibilityDisplayShouldInvertColors;
@property (readonly) BOOL accessibilityDisplayShouldDifferentiateWithoutColor;
- (BOOL)openURL:(NSURL *)url;
- (void)openURL:(NSURL *)url configuration:(NSWorkspaceOpenConfiguration *)configuration completionHandler:(void (^)(NSRunningApplication *app, NSError *error))completionHandler;
- (void)openApplicationAtURL:(NSURL *)applicationURL configuration:(NSWorkspaceOpenConfiguration *)configuration completionHandler:(void (^)(NSRunningApplication *app, NSError *error))completionHandler;
- (void)openURLs:(NSArray<NSURL *> *)urls withApplicationAtURL:(NSURL *)applicationURL configuration:(NSWorkspaceOpenConfiguration *)configuration completionHandler:(void (^)(NSRunningApplication *app, NSError *error))completionHandler;
- (BOOL)openFile:(NSString *)fullPath;
- (BOOL)openFile:(NSString *)fullPath withApplication:(NSString *)appName;
- (BOOL)openFile:(NSString *)fullPath fromImage:(NSImage *)image at:(NSPoint)point inView:(NSView *)view;
- (BOOL)launchApplication:(NSString *)appName;
- (BOOL)openURLs:(NSArray<NSURL *> *)urls withAppBundleIdentifier:(NSString *)bundleIdentifier options:(NSUInteger)options additionalEventParamDescriptor:(NSAppleEventDescriptor *)descriptor launchIdentifiers:(NSArray<NSNumber *> **)identifiers;
- (BOOL)selectFile:(NSString *)fullPath inFileViewerRootedAtPath:(NSString *)rootFullPath;
- (void)activateFileViewerSelectingURLs:(NSArray<NSURL *> *)fileURLs;
- (NSURL *)URLForApplicationWithBundleIdentifier:(NSString *)bundleIdentifier;
- (NSURL *)URLForApplicationToOpenURL:(NSURL *)url;
- (NSURL *)URLForApplicationToOpenContentType:(UTType *)contentType;
- (void)setDefaultApplicationAtURL:(NSURL *)applicationURL toOpenContentType:(UTType *)contentType completionHandler:(void (^)(NSError *error))completionHandler;
- (NSArray<NSURL *> *)URLsForApplicationsToOpenContentType:(UTType *)contentType;
- (NSArray<NSURL *> *)URLsForApplicationsToOpenURL:(NSURL *)url;
- (NSString *)fullPathForApplication:(NSString *)appName;
- (NSString *)absolutePathForAppBundleWithIdentifier:(NSString *)bundleIdentifier;
- (NSImage *)iconForFile:(NSString *)fullPath;
- (NSImage *)iconForFiles:(NSArray<NSString *> *)fullPaths;
- (NSImage *)iconForFileType:(NSString *)fileType;
- (BOOL)setIcon:(NSImage *)image forFile:(NSString *)fullPath options:(NSUInteger)options;
- (BOOL)isFilePackageAtPath:(NSString *)fullPath;
- (BOOL)getInfoForFile:(NSString *)fullPath application:(NSString **)appName type:(NSString **)type;
- (NSString *)localizedDescriptionForType:(NSString *)typeName;
- (NSString *)preferredFilenameExtensionForType:(NSString *)typeName;
- (NSString *)typeOfFile:(NSString *)absoluteFilePath error:(NSError **)outError;
- (NSArray<NSString *> *)mountedLocalVolumePaths;
- (BOOL)unmountAndEjectDeviceAtPath:(NSString *)path;
- (BOOL)unmountAndEjectDeviceAtURL:(NSURL *)url error:(NSError **)error;
- (void)recycleURLs:(NSArray<NSURL *> *)URLs completionHandler:(void (^)(NSDictionary<NSURL *, NSURL *> *newURLs, NSError *error))handler;
- (void)noteFileSystemChanged:(NSString *)path;
- (BOOL)setDesktopImageURL:(NSURL *)url forScreen:(NSScreen *)screen options:(NSDictionary<NSString *, id> *)options error:(NSError **)error;
- (NSURL *)desktopImageURLForScreen:(NSScreen *)screen;
- (BOOL)showSearchResultsForQueryString:(NSString *)queryString;
- (BOOL)performFileOperation:(NSString *)operation source:(NSString *)source destination:(NSString *)destination files:(NSArray<NSString *> *)files tag:(NSInteger *)tag;
@end

@interface NSStatusItem : NSObject
@property (readonly, strong) NSStatusBar *statusBar;
@property CGFloat length;
@property (strong) NSMenu *menu;
@property (readonly, strong) NSStatusBarButton *button;
@property (getter=isVisible) BOOL visible;
@property (copy) NSString *autosaveName;
@property NSInteger behavior;
@end
@interface NSStatusBar : NSObject
@property (class, readonly, strong) NSStatusBar *systemStatusBar;
@property (readonly) CGFloat thickness;
@property (readonly, getter=isVertical) BOOL vertical;
- (NSStatusItem *)statusItemWithLength:(CGFloat)length;
- (void)removeStatusItem:(NSStatusItem *)item;
@end
static const CGFloat NSVariableStatusItemLength = -1.0, NSSquareStatusItemLength = -2.0;

@interface NSAlert : NSObject
+ (NSAlert *)alertWithError:(NSError *)error;
@property (copy) NSString *messageText;
@property (copy) NSString *informativeText;
@property (strong) NSImage *icon;
@property (readonly, copy) NSArray<NSButton *> *buttons;
@property (strong) NSView *accessoryView;
@property BOOL showsHelp;
@property (copy) NSString *helpAnchor;
@property NSAlertStyle alertStyle;
@property (assign) id delegate;
@property BOOL showsSuppressionButton;
@property (readonly, strong) NSButton *suppressionButton;
@property (readonly, strong) NSWindow *window;
- (NSButton *)addButtonWithTitle:(NSString *)title;
- (NSModalResponse)runModal;
- (void)beginSheetModalForWindow:(NSWindow *)sheetWindow completionHandler:(void (^)(NSModalResponse returnCode))handler;
- (void)layout;
@end

@interface NSSavePanel : NSPanel
+ (NSSavePanel *)savePanel;
@property (copy) NSURL *directoryURL;
@property (copy) NSString *nameFieldStringValue;
@property (copy) NSString *prompt;
@property (copy) NSString *message;
@property (copy) NSArray<UTType *> *allowedContentTypes;
@property (copy) NSArray<NSString *> *allowedFileTypes;
@property BOOL allowsOtherFileTypes;
@property BOOL canCreateDirectories;
@property BOOL canSelectHiddenExtension;
@property (getter=isExtensionHidden) BOOL extensionHidden;
@property BOOL showsHiddenFiles;
@property BOOL treatsFilePackagesAsDirectories;
@property (strong) NSView *accessoryView;
@property (readonly, copy) NSURL *URL;
@property (copy) NSString *nameFieldLabel;
- (NSModalResponse)runModal;
- (void)beginWithCompletionHandler:(void (^)(NSModalResponse result))handler;
- (void)beginSheetModalForWindow:(NSWindow *)window completionHandler:(void (^)(NSModalResponse result))handler;
@end
@interface NSOpenPanel : NSSavePanel
+ (NSOpenPanel *)openPanel;
@property (readonly, copy) NSArray<NSURL *> *URLs;
@property BOOL resolvesAliases;
@property BOOL canChooseDirectories;
@property BOOL allowsMultipleSelection;
@property BOOL canChooseFiles;
@property BOOL canDownloadUbiquitousContents;
@property BOOL canResolveUbiquitousConflicts;
@end

@interface NSColorPanel : NSPanel
@property (class, readonly, strong) NSColorPanel *sharedColorPanel;
@property (strong) NSColor *color;
@property BOOL showsAlpha;
- (void)setTarget:(id)target;
- (void)setAction:(SEL)action;
+ (BOOL)sharedColorPanelExists;
@end

@interface NSVisualEffectView : NSView
@property NSVisualEffectMaterial material;
@property NSVisualEffectBlendingMode blendingMode;
@property NSVisualEffectState state;
@property (strong) NSImage *maskImage;
@property (getter=isEmphasized) BOOL emphasized;
@end

@interface NSTitlebarAccessoryViewController : NSViewController
@property NSLayoutAttribute layoutAttribute;
@property CGFloat fullScreenMinHeight;
@property (getter=isHidden) BOOL hidden;
@property BOOL automaticallyAdjustsSize;
@end

@interface NSPopover : NSResponder <NSAppearanceCustomization>
@property (assign) id<NSPopoverDelegate> delegate;
@property (strong) NSViewController *contentViewController;
@property NSSize contentSize;
@property NSPopoverBehavior behavior;
@property BOOL animates;
@property (readonly, getter=isShown) BOOL shown;
@property (readonly) NSRect positioningRect;
- (void)showRelativeToRect:(NSRect)positioningRect ofView:(NSView *)positioningView preferredEdge:(NSRectEdge)preferredEdge;
- (void)performClose:(id)sender;
- (void)close;
@end
@protocol NSPopoverDelegate <NSObject>
@optional
- (void)popoverDidClose:(NSNotification *)notification;
- (void)popoverWillShow:(NSNotification *)notification;
- (void)popoverDidShow:(NSNotification *)notification;
- (BOOL)popoverShouldClose:(NSPopover *)popover;
@end
