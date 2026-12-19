/* AppKit declarations (see AppKitBase.h): views, view controllers, windows, the application, workspace. */
#import <AppKit/AppKitCore.h>

@interface NSLayoutAnchor<AnchorType> : NSObject
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutAnchor<AnchorType> *)anchor;
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutAnchor<AnchorType> *)anchor constant:(CGFloat)c;
- (NSLayoutConstraint *)constraintGreaterThanOrEqualToAnchor:(NSLayoutAnchor<AnchorType> *)anchor;
- (NSLayoutConstraint *)constraintGreaterThanOrEqualToAnchor:(NSLayoutAnchor<AnchorType> *)anchor constant:(CGFloat)c;
- (NSLayoutConstraint *)constraintLessThanOrEqualToAnchor:(NSLayoutAnchor<AnchorType> *)anchor;
- (NSLayoutConstraint *)constraintLessThanOrEqualToAnchor:(NSLayoutAnchor<AnchorType> *)anchor constant:(CGFloat)c;
@end
@interface NSLayoutDimension : NSLayoutAnchor
- (NSLayoutConstraint *)constraintEqualToConstant:(CGFloat)c;
- (NSLayoutConstraint *)constraintGreaterThanOrEqualToConstant:(CGFloat)c;
- (NSLayoutConstraint *)constraintLessThanOrEqualToConstant:(CGFloat)c;
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutDimension *)anchor multiplier:(CGFloat)m;
- (NSLayoutConstraint *)constraintEqualToAnchor:(NSLayoutDimension *)anchor multiplier:(CGFloat)m constant:(CGFloat)c;
@end
@interface NSLayoutXAxisAnchor : NSLayoutAnchor
@end
@interface NSLayoutYAxisAnchor : NSLayoutAnchor
@end

@interface NSLayoutConstraint : NSObject
+ (NSLayoutConstraint *)constraintWithItem:(id)view1 attribute:(NSLayoutAttribute)attr1 relatedBy:(NSLayoutRelation)relation toItem:(id)view2 attribute:(NSLayoutAttribute)attr2 multiplier:(CGFloat)multiplier constant:(CGFloat)c;
+ (NSArray<NSLayoutConstraint *> *)constraintsWithVisualFormat:(NSString *)format options:(NSUInteger)opts metrics:(NSDictionary<NSString *, id> *)metrics views:(NSDictionary<NSString *, id> *)views;
+ (void)activateConstraints:(NSArray<NSLayoutConstraint *> *)constraints;
+ (void)deactivateConstraints:(NSArray<NSLayoutConstraint *> *)constraints;
@property NSLayoutPriority priority;
@property (getter=isActive) BOOL active;
@property CGFloat constant;
@property (readonly, assign) id firstItem;
@property (readonly, assign) id secondItem;
@property (readonly) NSLayoutAttribute firstAttribute, secondAttribute;
@property (readonly) NSLayoutRelation relation;
@property (readonly) CGFloat multiplier;
@end

@interface NSView : NSResponder <NSAppearanceCustomization, NSDraggingDestination, NSUserInterfaceItemIdentification, NSAccessibility>
- (instancetype)initWithFrame:(NSRect)frameRect;
@property (readonly, assign) NSWindow *window;
@property (readonly, assign) NSView *superview;
@property (copy) NSArray<NSView *> *subviews;
@property (readonly, assign) NSView *opaqueAncestor;
@property (getter=isHidden) BOOL hidden;
@property (readonly, getter=isHiddenOrHasHiddenAncestor) BOOL hiddenOrHasHiddenAncestor;
@property NSRect frame;
@property NSRect bounds;
@property CGFloat frameRotation;
@property CGFloat boundsRotation;
@property NSPoint frameOrigin;
@property NSSize frameSize;
@property NSPoint boundsOrigin;
@property NSSize boundsSize;
@property (getter=isFlipped, readonly) BOOL flipped;
@property (getter=isOpaque, readonly) BOOL opaque;
@property BOOL translatesAutoresizingMaskIntoConstraints;
@property NSAutoresizingMaskOptions autoresizingMask;
@property BOOL autoresizesSubviews;
@property BOOL needsDisplay;
@property BOOL needsLayout;
@property (readonly) BOOL canDrawConcurrently;
@property BOOL wantsLayer;
@property (strong) CALayer *layer;
@property NSViewLayerContentsRedrawPolicy layerContentsRedrawPolicy;
@property CGFloat alphaValue;
@property BOOL clipsToBounds;
@property (readonly, copy) NSArray<NSTrackingArea *> *trackingAreas;
@property (readonly) NSRect visibleRect;
@property (readonly) NSRect safeAreaRect;
@property (readonly) NSEdgeInsets safeAreaInsets;
@property (copy) NSString *toolTip;
@property (readonly) NSSize fittingSize;
@property (readonly) NSSize intrinsicContentSize;
@property (readonly) NSLayoutXAxisAnchor *leadingAnchor, *trailingAnchor, *leftAnchor, *rightAnchor, *centerXAnchor;
@property (readonly) NSLayoutYAxisAnchor *topAnchor, *bottomAnchor, *centerYAnchor, *firstBaselineAnchor, *lastBaselineAnchor;
@property (readonly) NSLayoutDimension *widthAnchor, *heightAnchor;
@property (readonly, copy) NSArray<NSLayoutConstraint *> *constraints;
@property (strong) NSAppearance *appearance;
@property (readonly, strong) NSAppearance *effectiveAppearance;
@property (copy) NSString *identifier;
@property NSFocusRingType focusRingType;
@property BOOL postsFrameChangedNotifications;
@property BOOL postsBoundsChangedNotifications;
@property (readonly, strong) NSScrollView *enclosingScrollView;
@property (readonly) BOOL inLiveResize;
@property (readonly) BOOL allowsVibrancy;
@property (strong) NSShadow *shadow;
@property (copy) NSArray<CIFilter *> *contentFilters;
@property (copy) NSArray<CIFilter *> *backgroundFilters;
@property (strong) CIFilter *compositingFilter;
@property (readonly) NSInteger tag;
@property (readonly, copy) NSArray<NSPasteboardType> *registeredDraggedTypes;
@property (readonly) BOOL wantsUpdateLayer;
@property (readonly) BOOL preservesContentDuringLiveResize;
@property (strong) NSMenu *menu;
- (void)addSubview:(NSView *)view;
- (void)addSubview:(NSView *)view positioned:(NSWindowOrderingMode)place relativeTo:(NSView *)otherView;
- (void)removeFromSuperview;
- (void)removeFromSuperviewWithoutNeedingDisplay;
- (void)replaceSubview:(NSView *)oldView with:(NSView *)newView;
- (BOOL)isDescendantOf:(NSView *)view;
- (NSView *)ancestorSharedWithView:(NSView *)view;
- (NSView *)viewWithTag:(NSInteger)tag;
- (NSView *)hitTest:(NSPoint)point;
- (BOOL)mouse:(NSPoint)point inRect:(NSRect)rect;
- (NSPoint)convertPoint:(NSPoint)point fromView:(NSView *)view;
- (NSPoint)convertPoint:(NSPoint)point toView:(NSView *)view;
- (NSSize)convertSize:(NSSize)size fromView:(NSView *)view;
- (NSSize)convertSize:(NSSize)size toView:(NSView *)view;
- (NSRect)convertRect:(NSRect)rect fromView:(NSView *)view;
- (NSRect)convertRect:(NSRect)rect toView:(NSView *)view;
- (NSRect)convertRectToBacking:(NSRect)rect;
- (NSRect)convertRectFromBacking:(NSRect)rect;
- (NSPoint)convertPointToBacking:(NSPoint)point;
- (NSPoint)convertPointFromBacking:(NSPoint)point;
- (NSRect)backingAlignedRect:(NSRect)rect options:(NSAlignmentOptions)options;
- (void)setNeedsDisplayInRect:(NSRect)invalidRect;
- (void)display;
- (void)displayIfNeeded;
- (void)displayRect:(NSRect)rect;
- (void)drawRect:(NSRect)dirtyRect;
- (void)updateLayer;
- (void)layout;
- (void)layoutSubtreeIfNeeded;
- (void)updateConstraints;
- (void)updateConstraintsForSubtreeIfNeeded;
- (void)resizeSubviewsWithOldSize:(NSSize)oldSize;
- (void)resizeWithOldSuperviewSize:(NSSize)oldSize;
- (void)setFrameSize:(NSSize)newSize;
- (void)setFrameOrigin:(NSPoint)newOrigin;
- (void)scrollPoint:(NSPoint)point;
- (BOOL)scrollRectToVisible:(NSRect)rect;
- (void)scrollRect:(NSRect)rect by:(NSSize)delta;
- (void)translateOriginToPoint:(NSPoint)translation;
- (void)addConstraint:(NSLayoutConstraint *)constraint;
- (void)addConstraints:(NSArray<NSLayoutConstraint *> *)constraints;
- (void)removeConstraint:(NSLayoutConstraint *)constraint;
- (void)removeConstraints:(NSArray<NSLayoutConstraint *> *)constraints;
- (void)setContentHuggingPriority:(NSLayoutPriority)priority forOrientation:(NSLayoutConstraintOrientation)orientation;
- (void)setContentCompressionResistancePriority:(NSLayoutPriority)priority forOrientation:(NSLayoutConstraintOrientation)orientation;
- (NSLayoutPriority)contentHuggingPriorityForOrientation:(NSLayoutConstraintOrientation)orientation;
- (NSLayoutPriority)contentCompressionResistancePriorityForOrientation:(NSLayoutConstraintOrientation)orientation;
- (void)invalidateIntrinsicContentSize;
- (void)addTrackingArea:(NSTrackingArea *)trackingArea;
- (void)removeTrackingArea:(NSTrackingArea *)trackingArea;
- (void)updateTrackingAreas;
- (void)addCursorRect:(NSRect)rect cursor:(NSCursor *)object;
- (void)removeCursorRect:(NSRect)rect cursor:(NSCursor *)object;
- (void)discardCursorRects;
- (void)resetCursorRects;
- (void)registerForDraggedTypes:(NSArray<NSPasteboardType> *)newTypes;
- (void)unregisterDraggedTypes;
- (NSDraggingSession *)beginDraggingSessionWithItems:(NSArray<NSDraggingItem *> *)items event:(NSEvent *)event source:(id<NSDraggingSource>)source;
- (NSBitmapImageRep *)bitmapImageRepForCachingDisplayInRect:(NSRect)rect;
- (void)cacheDisplayInRect:(NSRect)rect toBitmapImageRep:(NSBitmapImageRep *)bitmapImageRep;
- (NSData *)dataWithPDFInsideRect:(NSRect)rect;
- (void)lockFocus;
- (void)unlockFocus;
- (BOOL)lockFocusIfCanDraw;
- (void)viewWillMoveToSuperview:(NSView *)newSuperview;
- (void)viewDidMoveToSuperview;
- (void)viewWillMoveToWindow:(NSWindow *)newWindow;
- (void)viewDidMoveToWindow;
- (void)viewDidChangeEffectiveAppearance;
- (void)viewDidChangeBackingProperties;
- (void)viewWillStartLiveResize;
- (void)viewDidEndLiveResize;
- (void)didAddSubview:(NSView *)subview;
- (void)willRemoveSubview:(NSView *)subview;
- (void)setKeyboardFocusRingNeedsDisplayInRect:(NSRect)rect;
- (void)sortSubviewsUsingFunction:(NSComparisonResult (*)(__kindof NSView *, __kindof NSView *, void *))compare context:(void *)context;
- (BOOL)needsPanelToBecomeKey;
- (BOOL)acceptsFirstMouse:(NSEvent *)event;
- (BOOL)shouldDelayWindowOrderingForEvent:(NSEvent *)event;
- (NSMenu *)menuForEvent:(NSEvent *)event;
- (void)setAccessibilityElement:(BOOL)isElement;
- (void)rotateByAngle:(CGFloat)angle;
- (void)exitFullScreenModeWithOptions:(NSDictionary *)options;
- (BOOL)enterFullScreenMode:(NSScreen *)screen withOptions:(NSDictionary *)options;
- (void)prepareForReuse;
- (void)print:(id)sender;
- (NSRect)adjustScroll:(NSRect)newVisible;
- (void)reflectScrolledClipView:(NSClipView *)clipView;
@end
static const NSLayoutPriority NSLayoutPriorityRequired = 1000, NSLayoutPriorityDefaultHigh = 750, NSLayoutPriorityDragThatCanResizeWindow = 510, NSLayoutPriorityWindowSizeStayPut = 500,
	NSLayoutPriorityDragThatCannotResizeWindow = 490, NSLayoutPriorityDefaultLow = 250, NSLayoutPriorityFittingSizeCompression = 50;
