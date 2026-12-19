/* AppKit declarations (see AppKitBase.h): text, rulers, collection views, matrices, documents, nibs, sharing, accessibility, animation. */
#import <AppKit/AppKitTables.h>

@protocol NSTextDelegate <NSObject>
@optional
- (BOOL)textShouldBeginEditing:(NSText *)textObject;
- (BOOL)textShouldEndEditing:(NSText *)textObject;
- (void)textDidBeginEditing:(NSNotification *)notification;
- (void)textDidEndEditing:(NSNotification *)notification;
- (void)textDidChange:(NSNotification *)notification;
@end

@protocol NSChangeSpelling <NSObject>
@end
@protocol NSIgnoreMisspelledWords <NSObject>
@end

@interface NSText : NSView <NSChangeSpelling, NSIgnoreMisspelledWords>
@property (copy) NSString *string;
@property (assign) id<NSTextDelegate> delegate;
@property (getter=isEditable) BOOL editable;
@property (getter=isSelectable) BOOL selectable;
@property (getter=isRichText) BOOL richText;
@property BOOL importsGraphics;
@property (getter=isFieldEditor) BOOL fieldEditor;
@property BOOL usesFontPanel;
@property (getter=isRulerVisible, readonly) BOOL rulerVisible;
@property NSRange selectedRange;
@property (strong) NSFont *font;
@property (copy) NSColor *textColor;
@property NSTextAlignment alignment;
@property NSSize maxSize;
@property NSSize minSize;
@property (getter=isVerticallyResizable) BOOL verticallyResizable;
@property (getter=isHorizontallyResizable) BOOL horizontallyResizable;
- (void)replaceCharactersInRange:(NSRange)range withString:(NSString *)string;
- (void)scrollRangeToVisible:(NSRange)range;
- (void)selectAll:(id)sender;
- (void)copy:(id)sender;
- (void)cut:(id)sender;
- (void)paste:(id)sender;
- (void)delete:(id)sender;
- (void)sizeToFit;
@end

@interface NSTextContainer : NSObject <NSSecureCoding>
- (instancetype)initWithSize:(NSSize)size;
@property NSSize size;
@property CGFloat lineFragmentPadding;
@property BOOL widthTracksTextView;
@property BOOL heightTracksTextView;
@property (assign) NSLayoutManager *layoutManager;
@property (assign) NSTextView *textView;
@end

@interface NSTextStorage : NSMutableAttributedString
@property (readonly, copy) NSArray<NSLayoutManager *> *layoutManagers;
- (void)addLayoutManager:(NSLayoutManager *)aLayoutManager;
- (void)removeLayoutManager:(NSLayoutManager *)aLayoutManager;
- (void)beginEditing;
- (void)endEditing;
@end

@interface NSLayoutManager : NSObject <NSSecureCoding>
@property (assign) NSTextStorage *textStorage;
@property (readonly, copy) NSArray<NSTextContainer *> *textContainers;
@property (readonly) NSUInteger numberOfGlyphs;
@property BOOL allowsNonContiguousLayout;
@property BOOL usesFontLeading;
- (void)addTextContainer:(NSTextContainer *)container;
- (void)removeTextContainerAtIndex:(NSUInteger)index;
- (NSRange)glyphRangeForTextContainer:(NSTextContainer *)container;
- (NSRange)glyphRangeForCharacterRange:(NSRange)charRange actualCharacterRange:(NSRange *)actualCharRange;
- (NSRange)characterRangeForGlyphRange:(NSRange)glyphRange actualGlyphRange:(NSRange *)actualGlyphRange;
- (NSRect)usedRectForTextContainer:(NSTextContainer *)container;
- (NSRect)boundingRectForGlyphRange:(NSRange)glyphRange inTextContainer:(NSTextContainer *)container;
- (void)ensureLayoutForTextContainer:(NSTextContainer *)container;
- (void)ensureLayoutForCharacterRange:(NSRange)charRange;
- (NSUInteger)glyphIndexForPoint:(NSPoint)point inTextContainer:(NSTextContainer *)container;
- (NSUInteger)characterIndexForPoint:(NSPoint)point inTextContainer:(NSTextContainer *)container fractionOfDistanceBetweenInsertionPoints:(CGFloat *)partialFraction;
- (NSRect)lineFragmentRectForGlyphAtIndex:(NSUInteger)glyphIndex effectiveRange:(NSRangePointer)effectiveGlyphRange;
- (NSRect)lineFragmentUsedRectForGlyphAtIndex:(NSUInteger)glyphIndex effectiveRange:(NSRangePointer)effectiveGlyphRange;
- (void)invalidateDisplayForCharacterRange:(NSRange)charRange;
- (void)invalidateLayoutForCharacterRange:(NSRange)charRange actualCharacterRange:(NSRange *)actualCharRange;
- (void)drawBackgroundForGlyphRange:(NSRange)glyphsToShow atPoint:(NSPoint)origin;
- (void)drawGlyphsForGlyphRange:(NSRange)glyphsToShow atPoint:(NSPoint)origin;
@end

@protocol NSTextViewDelegate <NSTextDelegate>
@optional
- (BOOL)textView:(NSTextView *)textView clickedOnLink:(id)link atIndex:(NSUInteger)charIndex;
- (BOOL)textView:(NSTextView *)textView doCommandBySelector:(SEL)commandSelector;
- (BOOL)textView:(NSTextView *)textView shouldChangeTextInRange:(NSRange)affectedCharRange replacementString:(NSString *)replacementString;
- (void)textViewDidChangeSelection:(NSNotification *)notification;
- (NSArray<NSString *> *)textView:(NSTextView *)textView completions:(NSArray<NSString *> *)words forPartialWordRange:(NSRange)charRange indexOfSelectedItem:(NSInteger *)index;
- (NSMenu *)textView:(NSTextView *)view menu:(NSMenu *)menu forEvent:(NSEvent *)event atIndex:(NSUInteger)charIndex;
- (NSUndoManager *)undoManagerForTextView:(NSTextView *)view;
@end

@interface NSTextView : NSText <NSUserInterfaceValidations>
- (instancetype)initWithFrame:(NSRect)frameRect textContainer:(NSTextContainer *)container;
- (instancetype)initWithFrame:(NSRect)frameRect;
+ (NSScrollView *)scrollableTextView;
+ (NSScrollView *)scrollableDocumentContentTextView;
@property (assign) id<NSTextViewDelegate> delegate;
@property (assign) NSTextContainer *textContainer;
@property NSSize textContainerInset;
@property (readonly) NSPoint textContainerOrigin;
@property (readonly, assign) NSLayoutManager *layoutManager;
@property (readonly, assign) NSTextStorage *textStorage;
@property (copy) NSColor *backgroundColor;
@property BOOL drawsBackground;
@property (copy) NSDictionary<NSAttributedStringKey, id> *typingAttributes;
@property (copy) NSDictionary<NSAttributedStringKey, id> *linkTextAttributes;
@property (copy) NSDictionary<NSAttributedStringKey, id> *selectedTextAttributes;
@property (copy) NSDictionary<NSAttributedStringKey, id> *markedTextAttributes;
@property (copy) NSArray<NSValue *> *selectedRanges;
@property (copy) NSColor *insertionPointColor;
@property BOOL allowsUndo;
@property BOOL allowsImageEditing;
@property BOOL allowsDocumentBackgroundColorChange;
@property BOOL displaysLinkToolTips;
@property (getter=isAutomaticLinkDetectionEnabled) BOOL automaticLinkDetectionEnabled;
@property (getter=isAutomaticQuoteSubstitutionEnabled) BOOL automaticQuoteSubstitutionEnabled;
@property (getter=isAutomaticDashSubstitutionEnabled) BOOL automaticDashSubstitutionEnabled;
@property (getter=isAutomaticSpellingCorrectionEnabled) BOOL automaticSpellingCorrectionEnabled;
@property (getter=isAutomaticTextReplacementEnabled) BOOL automaticTextReplacementEnabled;
@property (getter=isAutomaticDataDetectionEnabled) BOOL automaticDataDetectionEnabled;
@property (getter=isContinuousSpellCheckingEnabled) BOOL continuousSpellCheckingEnabled;
@property (getter=isGrammarCheckingEnabled) BOOL grammarCheckingEnabled;
@property BOOL usesFindBar;
@property (getter=isIncrementalSearchingEnabled) BOOL incrementalSearchingEnabled;
@property BOOL usesRuler;
@property BOOL usesInspectorBar;
@property BOOL smartInsertDeleteEnabled;
@property (getter=isEditable) BOOL editable;
@property (getter=isSelectable) BOOL selectable;
@property (getter=isRichText) BOOL richText;
@property BOOL importsGraphics;
- (void)setString:(NSString *)string;
- (void)setTextColor:(NSColor *)color range:(NSRange)range;
- (void)setFont:(NSFont *)font range:(NSRange)range;
@property NSTextCheckingTypes enabledTextCheckingTypes;
@property (copy) NSArray<NSString *> *allowedInputSourceLocales;
- (void)insertText:(id)string replacementRange:(NSRange)replacementRange;
- (void)setSelectedRange:(NSRange)charRange;
- (void)setSelectedRange:(NSRange)charRange affinity:(NSInteger)affinity stillSelecting:(BOOL)stillSelectingFlag;
- (BOOL)shouldChangeTextInRange:(NSRange)affectedCharRange replacementString:(NSString *)replacementString;
- (void)didChangeText;
- (void)scrollToEndOfDocument:(id)sender;
- (void)scrollToBeginningOfDocument:(id)sender;
- (void)checkTextInDocument:(id)sender;
- (void)checkTextInSelection:(id)sender;
- (void)performFindPanelAction:(id)sender;
- (void)showFindIndicatorForRange:(NSRange)charRange;
- (void)toggleRuler:(id)sender;
- (void)changeFont:(id)sender;
- (void)changeColor:(id)sender;
- (void)underline:(id)sender;
- (void)alignLeft:(id)sender;
- (void)alignCenter:(id)sender;
- (void)alignRight:(id)sender;
- (void)alignJustified:(id)sender;
- (void)orderFrontLinkPanel:(id)sender;
- (void)pasteAsPlainText:(id)sender;
- (void)pasteAsRichText:(id)sender;
- (void)breakUndoCoalescing;
- (NSRect)firstRectForCharacterRange:(NSRange)range actualRange:(NSRangePointer)actualRange;
- (void)setTextContainer:(NSTextContainer *)container;
- (NSUInteger)characterIndexForPoint:(NSPoint)point;
- (void)setNeedsDisplayInRect:(NSRect)rect avoidAdditionalLayout:(BOOL)flag;
@end

@interface NSRulerView : NSView
@property (strong) NSView *accessoryView;
@property CGFloat reservedThicknessForAccessoryView;
@property CGFloat ruleThickness;
@property (assign) NSScrollView *scrollView;
@end

@interface NSMatrix : NSControl
- (instancetype)initWithFrame:(NSRect)frameRect;
@property NSSize cellSize;
@property NSSize intercellSpacing;
@property (readonly) NSInteger numberOfRows;
@property (readonly) NSInteger numberOfColumns;
@property (readonly) NSInteger selectedRow;
@property (readonly) NSInteger selectedColumn;
@property (readonly, strong) NSCell *selectedCell;
@property (readonly, copy) NSArray<NSCell *> *cells;
@property BOOL allowsEmptySelection;
@property (strong) NSCell *prototype;
- (NSCell *)cellAtRow:(NSInteger)row column:(NSInteger)col;
- (void)selectCellAtRow:(NSInteger)row column:(NSInteger)col;
- (void)deselectAllCells;
- (void)sizeToCells;
@end

@protocol NSCollectionViewDataSource <NSObject>
@required
- (NSInteger)collectionView:(NSCollectionView *)collectionView numberOfItemsInSection:(NSInteger)section;
- (NSCollectionViewItem *)collectionView:(NSCollectionView *)collectionView itemForRepresentedObjectAtIndexPath:(NSIndexPath *)indexPath;
@optional
- (NSInteger)numberOfSectionsInCollectionView:(NSCollectionView *)collectionView;
@end
@protocol NSCollectionViewDelegate <NSObject>
@optional
- (void)collectionView:(NSCollectionView *)collectionView didSelectItemsAtIndexPaths:(NSSet<NSIndexPath *> *)indexPaths;
- (void)collectionView:(NSCollectionView *)collectionView didDeselectItemsAtIndexPaths:(NSSet<NSIndexPath *> *)indexPaths;
@end
@interface NSCollectionViewLayout : NSObject <NSCoding>
@end
@interface NSCollectionViewFlowLayout : NSCollectionViewLayout
@property CGFloat minimumLineSpacing;
@property CGFloat minimumInteritemSpacing;
@property NSSize itemSize;
@property NSSize estimatedItemSize;
@property NSEdgeInsets sectionInset;
@property NSInteger scrollDirection;
@end
@interface NSCollectionViewItem : NSViewController <NSCopying>
@property (assign) NSCollectionView *collectionView;
@property (getter=isSelected) BOOL selected;
@property (strong) NSImageView *imageView;
@property (strong) NSTextField *textField;
@end
@interface NSCollectionView : NSView
@property (assign) id<NSCollectionViewDataSource> dataSource;
@property (assign) id<NSCollectionViewDelegate> delegate;
@property (strong) NSCollectionViewLayout *collectionViewLayout;
@property (getter=isSelectable) BOOL selectable;
@property BOOL allowsMultipleSelection;
@property BOOL allowsEmptySelection;
@property (copy) NSArray<NSColor *> *backgroundColors;
@property (copy) NSSet<NSIndexPath *> *selectionIndexPaths;
- (void)registerClass:(Class)itemClass forItemWithIdentifier:(NSUserInterfaceItemIdentifier)identifier;
- (NSCollectionViewItem *)makeItemWithIdentifier:(NSUserInterfaceItemIdentifier)identifier forIndexPath:(NSIndexPath *)indexPath;
- (void)reloadData;
- (NSCollectionViewItem *)itemAtIndexPath:(NSIndexPath *)indexPath;
@end

@interface NSNib : NSObject <NSCoding>
- (instancetype)initWithNibNamed:(NSString *)nibName bundle:(NSBundle *)bundle;
- (instancetype)initWithNibData:(NSData *)nibData bundle:(NSBundle *)bundle;
- (BOOL)instantiateWithOwner:(id)owner topLevelObjects:(NSArray **)topLevelObjects;
@end
@interface NSStoryboard : NSObject
@end

@interface NSDocument : NSObject <NSUserInterfaceValidations>
- (instancetype)initWithType:(NSString *)typeName error:(NSError **)outError;
- (instancetype)initWithContentsOfURL:(NSURL *)url ofType:(NSString *)typeName error:(NSError **)outError;
@property (copy) NSURL *fileURL;
@property (copy) NSString *fileType;
@property (copy) NSDate *fileModificationDate;
@property (readonly, copy) NSString *displayName;
@property (readonly, getter=isDocumentEdited) BOOL documentEdited;
@property (readonly, copy) NSArray<NSWindowController *> *windowControllers;
@property (readonly, strong) NSWindow *windowForSheet;
@property (strong) NSUndoManager *undoManager;
@property BOOL hasUndoManager;
@property (class, readonly) BOOL autosavesInPlace;
+ (BOOL)canConcurrentlyReadDocumentsOfType:(NSString *)typeName;
+ (BOOL)isNativeType:(NSString *)type;
+ (NSArray<NSString *> *)readableTypes;
+ (NSArray<NSString *> *)writableTypes;
- (void)makeWindowControllers;
- (void)addWindowController:(NSWindowController *)windowController;
- (void)removeWindowController:(NSWindowController *)windowController;
- (void)showWindows;
- (void)updateChangeCount:(NSInteger)change;
- (BOOL)readFromData:(NSData *)data ofType:(NSString *)typeName error:(NSError **)outError;
- (NSData *)dataOfType:(NSString *)typeName error:(NSError **)outError;
- (BOOL)readFromURL:(NSURL *)url ofType:(NSString *)typeName error:(NSError **)outError;
- (BOOL)writeToURL:(NSURL *)url ofType:(NSString *)typeName error:(NSError **)outError;
- (BOOL)readFromFileWrapper:(NSFileWrapper *)fileWrapper ofType:(NSString *)typeName error:(NSError **)outError;
- (NSFileWrapper *)fileWrapperOfType:(NSString *)typeName error:(NSError **)outError;
- (void)saveDocument:(id)sender;
- (void)saveDocumentAs:(id)sender;
- (void)saveDocumentTo:(id)sender;
- (void)revertDocumentToSaved:(id)sender;
- (void)runPageLayout:(id)sender;
- (void)printDocument:(id)sender;
- (void)close;
- (void)canCloseDocumentWithDelegate:(id)delegate shouldCloseSelector:(SEL)shouldCloseSelector contextInfo:(void *)contextInfo;
- (NSString *)windowNibName;
- (NSPrintInfo *)printInfo;
- (BOOL)prepareSavePanel:(NSSavePanel *)savePanel;
@end
@interface NSDocumentController : NSObject <NSUserInterfaceValidations>
@property (class, readonly, strong) __kindof NSDocumentController *sharedDocumentController;
@property (readonly, copy) NSArray<__kindof NSDocument *> *documents;
@property (readonly, strong) __kindof NSDocument *currentDocument;
@property (readonly, copy) NSArray<NSURL *> *recentDocumentURLs;
@property (readonly, copy) NSString *defaultType;
- (__kindof NSDocument *)openUntitledDocumentAndDisplay:(BOOL)displayDocument error:(NSError **)outError;
- (void)openDocumentWithContentsOfURL:(NSURL *)url display:(BOOL)displayDocument completionHandler:(void (^)(NSDocument *document, BOOL documentWasAlreadyOpen, NSError *error))completionHandler;
- (__kindof NSDocument *)documentForURL:(NSURL *)url;
- (void)noteNewRecentDocumentURL:(NSURL *)url;
- (void)clearRecentDocuments:(id)sender;
- (void)openDocument:(id)sender;
- (void)newDocument:(id)sender;
- (void)addDocument:(NSDocument *)document;
- (void)removeDocument:(NSDocument *)document;
- (NSString *)typeForContentsOfURL:(NSURL *)url error:(NSError **)outError;
- (NSInteger)runModalOpenPanel:(NSOpenPanel *)openPanel forTypes:(NSArray<NSString *> *)types;
@end

@interface NSSharingService : NSObject
@end
@interface NSAccessibilityElement : NSObject <NSAccessibility>
+ (instancetype)accessibilityElementWithRole:(NSAccessibilityRole)role frame:(NSRect)frame label:(NSString *)label parent:(id)parent;
@property (assign) id accessibilityParent;
@property NSRect accessibilityFrameInParentSpace;
@end
extern NSAccessibilityRole const NSAccessibilityImageRole, NSAccessibilityGroupRole, NSAccessibilityButtonRole, NSAccessibilityStaticTextRole, NSAccessibilityTextFieldRole, NSAccessibilityWindowRole,
	NSAccessibilityListRole, NSAccessibilityRowRole, NSAccessibilityCellRole, NSAccessibilityTableRole, NSAccessibilitySliderRole, NSAccessibilityProgressIndicatorRole, NSAccessibilityCheckBoxRole,
	NSAccessibilityRadioButtonRole, NSAccessibilityPopUpButtonRole, NSAccessibilityMenuItemRole, NSAccessibilityMenuRole, NSAccessibilityToolbarRole, NSAccessibilityTabGroupRole, NSAccessibilityScrollAreaRole;
extern NSAccessibilitySubrole const NSAccessibilitySystemDialogSubrole, NSAccessibilitySearchFieldSubrole, NSAccessibilityCloseButtonSubrole, NSAccessibilityStandardWindowSubrole;

@interface NSAnimationContext : NSObject
@property (class, readonly, strong) NSAnimationContext *currentContext;
+ (void)runAnimationGroup:(void (NS_NOESCAPE ^)(NSAnimationContext *context))changes completionHandler:(void (^)(void))completionHandler;
+ (void)runAnimationGroup:(void (NS_NOESCAPE ^)(NSAnimationContext *context))changes;
+ (void)beginGrouping;
+ (void)endGrouping;
@property NSTimeInterval duration;
@property BOOL allowsImplicitAnimation;
@property (copy) void (^completionHandler)(void);
@property (strong) CAMediaTimingFunction *timingFunction;
@end

@interface NSStatusBarButton : NSButton
@property BOOL appearsDisabled;
@end
@interface NSColorSpace : NSObject <NSSecureCoding, NSCopying>
@property (class, readonly, strong) NSColorSpace *sRGBColorSpace, *genericRGBColorSpace, *deviceRGBColorSpace, *genericGrayColorSpace, *displayP3ColorSpace;
@property (readonly) CGColorSpaceRef CGColorSpace;
@property (class, readonly, strong) NSColorSpace *adobeRGB1998ColorSpace;
- (instancetype)initWithCGColorSpace:(CGColorSpaceRef)cgColorSpace;
@end
@interface NSPrintInfo : NSObject <NSCopying, NSSecureCoding>
@end

@interface NSSavePanel (PearAppKitTagAdds)
@property BOOL showsTagField;
@end
@interface NSSharingServicePicker : NSObject
- (instancetype)initWithItems:(NSArray *)items;
- (void)showRelativeToRect:(NSRect)rect ofView:(NSView *)view preferredEdge:(NSRectEdge)preferredEdge;
@end
@interface NSSharingService (PearAppKitAdds)
+ (NSSharingService *)sharingServiceNamed:(NSString *)serviceName;
- (void)performWithItems:(NSArray *)items;
@end
extern NSString *const NSSharingServiceNameComposeEmail, *const NSSharingServiceNameComposeMessage, *const NSSharingServiceNameAddToSafariReadingList, *const NSSharingServiceNamePostOnTwitter;
enum { NSRadioModeMatrix = 0, NSHighlightModeMatrix = 1, NSListModeMatrix = 2, NSTrackModeMatrix = 3 };
@interface NSMatrix (PearAppKitAdds)
- (instancetype)initWithFrame:(NSRect)frameRect mode:(NSInteger)aMode prototype:(NSCell *)aCell numberOfRows:(NSInteger)rowsHigh numberOfColumns:(NSInteger)colsWide;
@end

typedef NS_ENUM(NSUInteger, NSSaveOperationType) { NSSaveOperation = 0, NSSaveAsOperation = 1, NSSaveToOperation = 2, NSAutosaveElsewhereOperation = 3, NSAutosaveInPlaceOperation = 4 };

@protocol NSTextFinderClient <NSObject>
@end
@interface NSPrintOperation : NSObject
@end
@interface NSDocumentController (PearAppKitCountryAdds)
@end

typedef NS_ENUM(NSUInteger, NSTextBlockValueType) { NSTextBlockAbsoluteValueType = 0, NSTextBlockPercentageValueType = 1 };
typedef NS_ENUM(NSUInteger, NSTextBlockDimension) { NSTextBlockWidth = 0, NSTextBlockMinimumWidth = 1, NSTextBlockMaximumWidth = 2, NSTextBlockHeight = 4, NSTextBlockMinimumHeight = 5, NSTextBlockMaximumHeight = 6 };
typedef NS_ENUM(NSInteger, NSTextBlockLayer) { NSTextBlockPadding = -1, NSTextBlockBorder = 0, NSTextBlockMargin = 1 };
@interface NSTextBlock : NSObject <NSCopying, NSSecureCoding>
- (void)setValue:(CGFloat)val type:(NSTextBlockValueType)type forDimension:(NSTextBlockDimension)dimension;
- (void)setWidth:(CGFloat)val type:(NSTextBlockValueType)type forLayer:(NSTextBlockLayer)layer;
@property (copy) NSColor *backgroundColor;
- (void)setBorderColor:(NSColor *)color;
@end
@interface NSTextTable : NSTextBlock
@property NSUInteger numberOfColumns;
@end
@interface NSTextTableBlock : NSTextBlock
- (instancetype)initWithTable:(NSTextTable *)table startingRow:(NSInteger)row rowSpan:(NSInteger)rowSpan startingColumn:(NSInteger)col columnSpan:(NSInteger)colSpan;
@end
@interface NSMutableParagraphStyle (PearAppKitBlocks)
@property (copy) NSArray<NSTextBlock *> *textBlocks;
@end
@interface NSTextAttachment : NSObject <NSSecureCoding>
- (instancetype)initWithFileWrapper:(NSFileWrapper *)fileWrapper;
@property (strong) NSFileWrapper *fileWrapper;
@property (strong) NSImage *image;
@property CGRect bounds;
@end
@interface NSAttributedString (PearAppKitAttachment)
+ (NSAttributedString *)attributedStringWithAttachment:(NSTextAttachment *)attachment;
@end
typedef NS_ENUM(NSInteger, NSTextFinderAction) { NSTextFinderActionShowFindInterface = 1, NSTextFinderActionNextMatch = 2, NSTextFinderActionPreviousMatch = 3, NSTextFinderActionReplaceAll = 4,
	NSTextFinderActionReplace = 5, NSTextFinderActionReplaceAndFind = 6, NSTextFinderActionSetSearchString = 7, NSTextFinderActionReplaceAllInSelection = 8, NSTextFinderActionSelectAll = 9,
	NSTextFinderActionSelectAllInSelection = 10, NSTextFinderActionHideFindInterface = 11, NSTextFinderActionShowReplaceInterface = 12, NSTextFinderActionHideReplaceInterface = 13 };
@interface NSText (PearAppKitRTF)
- (NSData *)RTFFromRange:(NSRange)range;
@end
@interface NSBrowser : NSControl
@property (assign) id delegate;
@property BOOL hasHorizontalScroller;
@end
typedef NS_ENUM(NSInteger, NSDocumentChangeType) { NSChangeDone = 0, NSChangeUndone = 1, NSChangeCleared = 2, NSChangeReadOtherContents = 3, NSChangeAutosaved = 4, NSChangeRedone = 5, NSChangeDiscardable = 256 };
typedef NS_ENUM(NSInteger, NSFontAction) { NSNoFontChangeAction = 0, NSViaPanelFontAction = 1, NSAddTraitFontAction = 2, NSSizeUpFontAction = 3, NSSizeDownFontAction = 4, NSHeavierFontAction = 5,
	NSLighterFontAction = 6, NSRemoveTraitFontAction = 7 };
extern NSString *const NSCollectionElementKindSectionHeader, *const NSCollectionElementKindSectionFooter;
extern NSString *const NSPasteboardURLReadingFileURLsOnlyKey, *const NSPasteboardURLReadingContentsConformToTypesKey;
@protocol NSCollectionViewElement <NSObject>
@end
@protocol NSCollectionViewDelegateFlowLayout <NSCollectionViewDelegate>
@optional
- (NSSize)collectionView:(NSCollectionView *)collectionView layout:(NSCollectionViewLayout *)collectionViewLayout sizeForItemAtIndexPath:(NSIndexPath *)indexPath;
- (NSSize)collectionView:(NSCollectionView *)collectionView layout:(NSCollectionViewLayout *)collectionViewLayout referenceSizeForHeaderInSection:(NSInteger)section;
@end
@interface NSCollectionViewLayout (PearAppKitLayout)
- (void)invalidateLayout;
@end
@interface NSCollectionViewFlowLayout (PearAppKitHeader)
@property NSSize headerReferenceSize;
@property NSSize footerReferenceSize;
@end
@interface NSCollectionView (PearAppKitSupplementary)
- (NSView<NSCollectionViewElement> *)makeSupplementaryViewOfKind:(NSString *)elementKind withIdentifier:(NSUserInterfaceItemIdentifier)identifier forIndexPath:(NSIndexPath *)indexPath;
- (NSIndexPath *)indexPathForItem:(NSCollectionViewItem *)item;
- (void)deselectAll:(id)sender;
- (void)registerClass:(Class)viewClass forSupplementaryViewOfKind:(NSString *)kind withIdentifier:(NSUserInterfaceItemIdentifier)identifier;
@end
