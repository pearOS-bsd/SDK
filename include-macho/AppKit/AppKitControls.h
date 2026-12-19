/* AppKit declarations (see AppKitBase.h): cells, controls, scroll views, boxes, images in views, segmented controls, popup buttons, sliders, progress indicators. */
#import <AppKit/AppKitWindows.h>

@interface NSCell : NSObject <NSCopying, NSSecureCoding, NSUserInterfaceItemIdentification, NSAccessibility>
- (instancetype)initTextCell:(NSString *)string;
- (instancetype)initImageCell:(NSImage *)image;
@property (copy) NSString *title;
@property (copy) NSAttributedString *attributedStringValue;
@property (copy) NSString *stringValue;
@property (strong) id objectValue;
@property (strong) NSImage *image;
@property (strong) NSFont *font;
@property NSTextAlignment alignment;
@property NSLineBreakMode lineBreakMode;
@property (getter=isEnabled) BOOL enabled;
@property (getter=isEditable) BOOL editable;
@property (getter=isSelectable) BOOL selectable;
@property (getter=isBezeled) BOOL bezeled;
@property (getter=isBordered) BOOL bordered;
@property (getter=isHighlighted) BOOL highlighted;
@property NSControlStateValue state;
@property NSControlSize controlSize;
@property NSInteger tag;
@property (assign) id target;
@property SEL action;
@property BOOL wraps;
@property BOOL scrollable;
@property BOOL allowsMixedState;
@property (strong) id representedObject;
@property NSFocusRingType focusRingType;
@property (strong) NSFormatter *formatter;
@property (readonly) NSSize cellSize;
@property int intValue;
@property double doubleValue;
@property float floatValue;
@property NSInteger integerValue;
@property (getter=isOpaque, readonly) BOOL opaque;
@property (readonly, strong) NSView *controlView;
@property NSBackgroundStyle backgroundStyle;
@property (readonly) NSBackgroundStyle interiorBackgroundStyle;
@property NSCellImagePosition imagePosition;
@property NSImageScaling imageScaling;
- (void)drawWithFrame:(NSRect)cellFrame inView:(NSView *)controlView;
- (void)drawInteriorWithFrame:(NSRect)cellFrame inView:(NSView *)controlView;
- (void)highlight:(BOOL)flag withFrame:(NSRect)cellFrame inView:(NSView *)controlView;
- (NSRect)titleRectForBounds:(NSRect)rect;
- (NSRect)imageRectForBounds:(NSRect)rect;
- (NSRect)drawingRectForBounds:(NSRect)rect;
- (NSSize)cellSizeForBounds:(NSRect)rect;
- (void)setCellAttribute:(NSInteger)parameter to:(NSInteger)value;
@end

@interface NSActionCell : NSCell
@end

@interface NSControl : NSView
- (instancetype)initWithFrame:(NSRect)frameRect;
@property (assign) id target;
@property SEL action;
@property NSInteger tag;
@property (getter=isEnabled) BOOL enabled;
@property (strong) NSCell *cell;
@property (class) Class cellClass;
@property NSTextAlignment alignment;
@property (strong) NSFont *font;
@property NSLineBreakMode lineBreakMode;
@property BOOL usesSingleLineMode;
@property NSControlSize controlSize;
@property (copy) NSString *stringValue;
@property (copy) NSAttributedString *attributedStringValue;
@property (strong) id objectValue;
@property int intValue;
@property NSInteger integerValue;
@property float floatValue;
@property double doubleValue;
@property (strong) NSFormatter *formatter;
@property (getter=isContinuous) BOOL continuous;
@property BOOL ignoresMultiClick;
- (void)sizeToFit;
- (NSSize)sizeThatFits:(NSSize)size;
- (BOOL)sendAction:(SEL)action to:(id)target;
- (NSInteger)sendActionOn:(NSEventMask)mask;
- (void)performClick:(id)sender;
- (void)takeIntValueFrom:(id)sender;
- (void)takeStringValueFrom:(id)sender;
- (void)takeDoubleValueFrom:(id)sender;
- (void)takeObjectValueFrom:(id)sender;
- (void)validateEditing;
- (void)abortEditing;
- (NSText *)currentEditor;
- (void)mouseDown:(NSEvent *)event;
- (BOOL)isHighlighted;
@property (getter=isHighlighted) BOOL highlighted;
@property (readonly) NSSize intrinsicContentSize;
@end

@interface NSButtonCell : NSActionCell
@property NSBezelStyle bezelStyle;
@property (copy) NSString *alternateTitle;
@property (strong) NSImage *alternateImage;
@property (copy) NSString *keyEquivalent;
@property NSEventModifierFlags keyEquivalentModifierMask;
@property (getter=isTransparent) BOOL transparent;
@property BOOL showsBorderOnlyWhileMouseInside;
@property (copy) NSColor *backgroundColor;
@property BOOL imageDimsWhenDisabled;
- (void)setButtonType:(NSButtonType)type;
@end

@interface NSButton : NSControl
+ (instancetype)buttonWithTitle:(NSString *)title target:(id)target action:(SEL)action;
+ (instancetype)buttonWithImage:(NSImage *)image target:(id)target action:(SEL)action;
+ (instancetype)buttonWithTitle:(NSString *)title image:(NSImage *)image target:(id)target action:(SEL)action;
+ (instancetype)checkboxWithTitle:(NSString *)title target:(id)target action:(SEL)action;
+ (instancetype)radioButtonWithTitle:(NSString *)title target:(id)target action:(SEL)action;
@property (copy) NSString *title;
@property (copy) NSString *alternateTitle;
@property (copy) NSAttributedString *attributedTitle;
@property (copy) NSAttributedString *attributedAlternateTitle;
@property (strong) NSImage *image;
@property (strong) NSImage *alternateImage;
@property NSCellImagePosition imagePosition;
@property NSImageScaling imageScaling;
@property (copy) NSColor *contentTintColor;
@property (strong) NSImageSymbolConfiguration *symbolConfiguration;
@property BOOL hasDestructiveAction;
@property NSBezelStyle bezelStyle;
@property (getter=isBordered) BOOL bordered;
@property (getter=isTransparent) BOOL transparent;
@property BOOL showsBorderOnlyWhileMouseInside;
@property (copy) NSColor *bezelColor;
@property (getter=isSpringLoaded) BOOL springLoaded;
@property NSInteger maxAcceleratorLevel;
@property BOOL allowsMixedState;
@property NSControlStateValue state;
@property (copy) NSString *keyEquivalent;
@property NSEventModifierFlags keyEquivalentModifierMask;
@property BOOL imageHugsTitle;
@property (copy) NSSound *sound;
- (void)setButtonType:(NSButtonType)type;
- (void)setNextState;
- (void)highlight:(BOOL)flag;
- (void)setPeriodicDelay:(float)delay interval:(float)interval;
- (void)getPeriodicDelay:(float *)delay interval:(float *)interval;
@end

@interface NSTextFieldCell : NSActionCell
@property (copy) NSColor *backgroundColor;
@property BOOL drawsBackground;
@property (copy) NSColor *textColor;
@property (copy) NSString *placeholderString;
@property (copy) NSAttributedString *placeholderAttributedString;
@property NSTextFieldBezelStyle bezelStyle;
@end

@interface NSTextField : NSControl <NSUserInterfaceValidations>
+ (instancetype)labelWithString:(NSString *)stringValue;
+ (instancetype)wrappingLabelWithString:(NSString *)stringValue;
+ (instancetype)labelWithAttributedString:(NSAttributedString *)attributedStringValue;
+ (instancetype)textFieldWithString:(NSString *)stringValue;
@property (assign) id<NSTextFieldDelegate> delegate;
@property (copy) NSString *placeholderString;
@property (copy) NSAttributedString *placeholderAttributedString;
@property (copy) NSColor *backgroundColor;
@property BOOL drawsBackground;
@property (copy) NSColor *textColor;
@property (getter=isBordered) BOOL bordered;
@property (getter=isBezeled) BOOL bezeled;
@property NSTextFieldBezelStyle bezelStyle;
@property (getter=isEditable) BOOL editable;
@property (getter=isSelectable) BOOL selectable;
@property BOOL allowsEditingTextAttributes;
@property BOOL importsGraphics;
@property NSInteger maximumNumberOfLines;
@property CGFloat preferredMaxLayoutWidth;
@property BOOL allowsDefaultTighteningForTruncation;
@property (getter=isAutomaticTextCompletionEnabled) BOOL automaticTextCompletionEnabled;
@property NSInteger lineBreakStrategy;
@property (copy) NSString *stringValue;
- (BOOL)textShouldBeginEditing:(NSText *)textObject;
- (BOOL)textShouldEndEditing:(NSText *)textObject;
- (void)textDidBeginEditing:(NSNotification *)notification;
- (void)textDidEndEditing:(NSNotification *)notification;
- (void)textDidChange:(NSNotification *)notification;
- (void)selectText:(id)sender;
@end
@protocol NSControlTextEditingDelegate <NSObject>
@optional
- (void)controlTextDidBeginEditing:(NSNotification *)obj;
- (void)controlTextDidEndEditing:(NSNotification *)obj;
- (void)controlTextDidChange:(NSNotification *)obj;
- (BOOL)control:(NSControl *)control textShouldBeginEditing:(NSText *)fieldEditor;
- (BOOL)control:(NSControl *)control textShouldEndEditing:(NSText *)fieldEditor;
- (BOOL)control:(NSControl *)control textView:(NSTextView *)textView doCommandBySelector:(SEL)commandSelector;
- (NSArray<NSString *> *)control:(NSControl *)control textView:(NSTextView *)textView completions:(NSArray<NSString *> *)words forPartialWordRange:(NSRange)charRange indexOfSelectedItem:(NSInteger *)index;
@end
@protocol NSTextFieldDelegate <NSControlTextEditingDelegate>
@end
@protocol NSSearchFieldDelegate <NSTextFieldDelegate>
@optional
- (void)searchFieldDidStartSearching:(NSSearchField *)sender;
- (void)searchFieldDidEndSearching:(NSSearchField *)sender;
@end

@interface NSSecureTextField : NSTextField
@end
@interface NSSearchFieldCell : NSTextFieldCell
@property (strong) NSButtonCell *searchButtonCell, *cancelButtonCell;
@property BOOL sendsWholeSearchString;
@property BOOL sendsSearchStringImmediately;
@end
@interface NSSearchField : NSTextField
@property (assign) id<NSSearchFieldDelegate> delegate;
@property (copy) NSArray<NSString *> *recentSearches;
@property (copy) NSString *recentsAutosaveName;
@property (strong) NSMenu *searchMenuTemplate;
@property BOOL sendsWholeSearchString;
@property BOOL sendsSearchStringImmediately;
@property NSInteger maximumRecents;
@property (readonly) NSRect searchButtonBounds;
@property (readonly) NSRect cancelButtonBounds;
@property (readonly) NSRect searchTextBounds;
@end

@interface NSImageCell : NSCell
@property NSImageAlignment imageAlignment;
@property NSImageScaling imageScaling;
@property NSImageFrameStyle imageFrameStyle;
@end
@interface NSImageView : NSControl
+ (instancetype)imageViewWithImage:(NSImage *)image;
@property (strong) NSImage *image;
@property NSImageAlignment imageAlignment;
@property NSImageScaling imageScaling;
@property NSImageFrameStyle imageFrameStyle;
@property (getter=isEditable) BOOL editable;
@property BOOL animates;
@property BOOL allowsCutCopyPaste;
@property (strong) NSImageSymbolConfiguration *symbolConfiguration;
@property (copy) NSColor *contentTintColor;
@end

@interface NSBox : NSView
@property NSBoxType boxType;
@property NSTitlePosition titlePosition;
@property (copy) NSString *title;
@property (strong) NSFont *titleFont;
@property (readonly) NSTextFieldCell *titleCell;
@property NSBorderType borderType;
@property CGFloat borderWidth;
@property CGFloat cornerRadius;
@property (copy) NSColor *borderColor;
@property (copy) NSColor *fillColor;
@property NSSize contentViewMargins;
@property (strong) __kindof NSView *contentView;
@property (getter=isTransparent) BOOL transparent;
- (void)setFrameFromContentFrame:(NSRect)contentFrame;
- (void)sizeToFit;
@end

@interface NSScroller : NSControl
@property CGFloat doubleValue;
@property CGFloat knobProportion;
@property (class, readonly) NSScrollerStyle preferredScrollerStyle;
@property NSScrollerStyle scrollerStyle;
@property NSControlSize controlSize;
@property (readonly) NSInteger hitPart;
@end
@interface NSClipView : NSView
@property (strong) NSView *documentView;
@property (copy) NSColor *backgroundColor;
@property BOOL drawsBackground;
@property (readonly) NSRect documentVisibleRect;
@property (readonly) NSRect documentRect;
@property BOOL copiesOnScroll;
- (void)scrollToPoint:(NSPoint)newOrigin;
- (NSRect)constrainBoundsRect:(NSRect)proposedBounds;
@end
@interface NSScrollView : NSView
+ (NSSize)frameSizeForContentSize:(NSSize)cSize horizontalScrollerClass:(Class)horizontalScrollerClass verticalScrollerClass:(Class)verticalScrollerClass borderType:(NSBorderType)type controlSize:(NSControlSize)controlSize scrollerStyle:(NSScrollerStyle)scrollerStyle;
+ (NSSize)contentSizeForFrameSize:(NSSize)fSize horizontalScrollerClass:(Class)horizontalScrollerClass verticalScrollerClass:(Class)verticalScrollerClass borderType:(NSBorderType)type controlSize:(NSControlSize)controlSize scrollerStyle:(NSScrollerStyle)scrollerStyle;
@property (strong) __kindof NSView *documentView;
@property (strong) NSClipView *contentView;
@property (readonly) NSSize contentSize;
@property (readonly) NSRect documentVisibleRect;
@property (copy) NSColor *backgroundColor;
@property BOOL drawsBackground;
@property NSBorderType borderType;
@property BOOL hasVerticalScroller;
@property BOOL hasHorizontalScroller;
@property (strong) NSScroller *verticalScroller;
@property (strong) NSScroller *horizontalScroller;
@property BOOL autohidesScrollers;
@property NSScrollerStyle scrollerStyle;
@property NSEdgeInsets scrollerInsets;
@property NSEdgeInsets contentInsets;
@property BOOL automaticallyAdjustsContentInsets;
@property NSScrollElasticity horizontalScrollElasticity;
@property NSScrollElasticity verticalScrollElasticity;
@property BOOL usesPredominantAxisScrolling;
@property BOOL hasVerticalRuler;
@property BOOL hasHorizontalRuler;
@property BOOL rulersVisible;
@property CGFloat lineScroll, pageScroll, horizontalLineScroll, horizontalPageScroll, verticalLineScroll, verticalPageScroll;
@property CGFloat magnification;
@property BOOL allowsMagnification;
@property CGFloat maxMagnification;
@property CGFloat minMagnification;
@property (readonly, getter=isFindBarVisible) BOOL findBarVisible;
@property (strong) NSRulerView *verticalRulerView;
@property (strong) NSRulerView *horizontalRulerView;
- (void)tile;
- (void)reflectScrolledClipView:(NSClipView *)cView;
- (void)scrollClipView:(NSClipView *)clipView toPoint:(NSPoint)point;
- (void)flashScrollers;
- (void)magnifyToFitRect:(NSRect)rect;
- (void)setMagnification:(CGFloat)magnification centeredAtPoint:(NSPoint)point;
@end

@interface NSSlider : NSControl
+ (instancetype)sliderWithValue:(double)value minValue:(double)minValue maxValue:(double)maxValue target:(id)target action:(SEL)action;
@property double minValue, maxValue, doubleValue;
@property double altIncrementValue;
@property NSInteger numberOfTickMarks;
@property BOOL allowsTickMarkValuesOnly;
@property (getter=isVertical) BOOL vertical;
@property (copy) NSColor *trackFillColor;
@property NSInteger tickMarkPosition;
- (double)closestTickMarkValueToValue:(double)value;
@end
@interface NSStepper : NSControl
@property double minValue, maxValue, increment;
@property BOOL valueWraps;
@property BOOL autorepeat;
@end
@interface NSSwitch : NSControl
@property NSControlStateValue state;
@end

@interface NSProgressIndicator : NSView
@property double doubleValue;
@property double minValue, maxValue;
@property (getter=isIndeterminate) BOOL indeterminate;
@property (getter=isBezeled) BOOL bezeled;
@property NSProgressIndicatorStyle style;
@property NSControlSize controlSize;
@property BOOL usesThreadedAnimation;
@property (getter=isDisplayedWhenStopped) BOOL displayedWhenStopped;
- (void)startAnimation:(id)sender;
- (void)stopAnimation:(id)sender;
- (void)incrementBy:(double)delta;
- (void)sizeToFit;
@end

@interface NSPopUpButtonCell : NSButtonCell
@end
@interface NSPopUpButton : NSButton
- (instancetype)initWithFrame:(NSRect)buttonFrame pullsDown:(BOOL)flag;
+ (instancetype)popUpButtonWithMenu:(NSMenu *)menu target:(id)target action:(SEL)action;
@property (strong) NSMenu *menu;
@property BOOL pullsDown;
@property BOOL autoenablesItems;
@property NSRectEdge preferredEdge;
@property (readonly, copy) NSArray<NSMenuItem *> *itemArray;
@property (readonly) NSInteger numberOfItems;
@property (readonly, strong) NSMenuItem *lastItem;
@property (readonly, strong) NSMenuItem *selectedItem;
@property (readonly) NSInteger indexOfSelectedItem;
@property (readonly, copy) NSString *titleOfSelectedItem;
- (void)addItemWithTitle:(NSString *)title;
- (void)addItemsWithTitles:(NSArray<NSString *> *)itemTitles;
- (void)insertItemWithTitle:(NSString *)title atIndex:(NSInteger)index;
- (void)removeItemWithTitle:(NSString *)title;
- (void)removeItemAtIndex:(NSInteger)index;
- (void)removeAllItems;
- (NSMenuItem *)itemAtIndex:(NSInteger)index;
- (NSMenuItem *)itemWithTitle:(NSString *)title;
- (NSString *)itemTitleAtIndex:(NSInteger)index;
- (NSArray<NSString *> *)itemTitles;
- (NSInteger)indexOfItem:(NSMenuItem *)item;
- (NSInteger)indexOfItemWithTitle:(NSString *)title;
- (NSInteger)indexOfItemWithTag:(NSInteger)tag;
- (NSInteger)indexOfItemWithRepresentedObject:(id)obj;
- (void)selectItem:(NSMenuItem *)item;
- (void)selectItemAtIndex:(NSInteger)index;
- (void)selectItemWithTitle:(NSString *)title;
- (BOOL)selectItemWithTag:(NSInteger)tag;
- (void)setTitle:(NSString *)aString;
- (void)synchronizeTitleAndSelectedItem;
- (NSInteger)selectedTag;
@end

@interface NSSegmentedCell : NSActionCell
@end
@interface NSSegmentedControl : NSControl
+ (instancetype)segmentedControlWithLabels:(NSArray<NSString *> *)labels trackingMode:(NSSegmentSwitchTracking)trackingMode target:(id)target action:(SEL)action;
+ (instancetype)segmentedControlWithImages:(NSArray<NSImage *> *)images trackingMode:(NSSegmentSwitchTracking)trackingMode target:(id)target action:(SEL)action;
@property NSInteger segmentCount;
@property NSInteger selectedSegment;
@property NSSegmentSwitchTracking trackingMode;
@property NSSegmentStyle segmentStyle;
@property (getter=isSpringLoaded) BOOL springLoaded;
@property (copy) NSColor *selectedSegmentBezelColor;
- (void)setWidth:(CGFloat)width forSegment:(NSInteger)segment;
- (CGFloat)widthForSegment:(NSInteger)segment;
- (void)setImage:(NSImage *)image forSegment:(NSInteger)segment;
- (NSImage *)imageForSegment:(NSInteger)segment;
- (void)setImageScaling:(NSImageScaling)scaling forSegment:(NSInteger)segment;
- (void)setLabel:(NSString *)label forSegment:(NSInteger)segment;
- (NSString *)labelForSegment:(NSInteger)segment;
- (void)setMenu:(NSMenu *)menu forSegment:(NSInteger)segment;
- (NSMenu *)menuForSegment:(NSInteger)segment;
- (void)setSelected:(BOOL)selected forSegment:(NSInteger)segment;
- (BOOL)isSelectedForSegment:(NSInteger)segment;
- (void)setEnabled:(BOOL)enabled forSegment:(NSInteger)segment;
- (BOOL)isEnabledForSegment:(NSInteger)segment;
- (void)setToolTip:(NSString *)toolTip forSegment:(NSInteger)segment;
- (NSString *)toolTipForSegment:(NSInteger)segment;
- (void)setTag:(NSInteger)tag forSegment:(NSInteger)segment;
- (NSInteger)tagForSegment:(NSInteger)segment;
- (BOOL)selectSegmentWithTag:(NSInteger)tag;
@end

@interface NSComboBox : NSTextField
@property BOOL hasVerticalScroller;
@property NSSize intercellSpacing;
@property CGFloat itemHeight;
@property NSInteger numberOfVisibleItems;
@property BOOL completes;
@property (readonly) NSInteger indexOfSelectedItem;
@property (readonly) NSInteger numberOfItems;
@property (strong, readonly) id objectValueOfSelectedItem;
- (void)addItemWithObjectValue:(id)object;
- (void)addItemsWithObjectValues:(NSArray *)objects;
- (void)removeAllItems;
- (void)selectItemAtIndex:(NSInteger)index;
- (void)deselectItemAtIndex:(NSInteger)index;
- (id)itemObjectValueAtIndex:(NSInteger)index;
@end

@interface NSColorWell : NSControl
@property (copy) NSColor *color;
@property (getter=isBordered) BOOL bordered;
@end

@interface NSDatePicker : NSControl
@property NSDatePickerStyle datePickerStyle;
@property NSDatePickerElementFlags datePickerElements;
@property (copy) NSDate *dateValue;
@property (copy) NSDate *minDate;
@property (copy) NSDate *maxDate;
@property NSTimeInterval timeInterval;
@property (copy) NSCalendar *calendar;
@property (copy) NSLocale *locale;
@property (copy) NSTimeZone *timeZone;
@property (getter=isBezeled) BOOL bezeled;
@property (getter=isBordered) BOOL bordered;
@property BOOL drawsBackground;
@property (copy) NSColor *backgroundColor;
@property (copy) NSColor *textColor;
@end
