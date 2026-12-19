/* AppKit declarations (see AppKitBase.h): table, outline, split, tab, stack and grid views, and the toolbar. */
#import <AppKit/AppKitControls.h>

@interface NSTableColumn : NSObject <NSCoding, NSUserInterfaceItemIdentification>
- (instancetype)initWithIdentifier:(NSUserInterfaceItemIdentifier)identifier;
@property (copy) NSUserInterfaceItemIdentifier identifier;
@property (assign) NSTableView *tableView;
@property CGFloat width;
@property CGFloat minWidth;
@property CGFloat maxWidth;
@property (copy) NSString *title;
@property (strong) NSCell *headerCell;
@property (strong) NSCell *dataCell;
@property NSTableColumnResizingOptions resizingMask;
@property (getter=isHidden) BOOL hidden;
@property (getter=isEditable) BOOL editable;
@property (copy) NSSortDescriptor *sortDescriptorPrototype;
@property (copy) NSString *headerToolTip;
- (void)sizeToFit;
- (id)dataCellForRow:(NSInteger)row;
@end

@interface NSTableHeaderView : NSView
@property (assign) NSTableView *tableView;
@property (readonly) NSInteger draggedColumn;
@property (readonly) NSInteger resizedColumn;
- (NSInteger)columnAtPoint:(NSPoint)point;
- (NSRect)headerRectOfColumn:(NSInteger)column;
@end

@interface NSTableRowView : NSView
@property NSTableViewSelectionHighlightStyle selectionHighlightStyle;
@property (getter=isEmphasized) BOOL emphasized;
@property (getter=isGroupRowStyle) BOOL groupRowStyle;
@property (getter=isSelected) BOOL selected;
@property (getter=isNextRowSelected) BOOL nextRowSelected;
@property (getter=isPreviousRowSelected) BOOL previousRowSelected;
@property (getter=isFloating) BOOL floating;
@property (getter=isTargetForDropOperation) BOOL targetForDropOperation;
@property NSTableViewDraggingDestinationFeedbackStyle draggingDestinationFeedbackStyle;
@property NSInteger indentationForDropOperation;
@property (copy) NSColor *backgroundColor;
@property (readonly) NSBackgroundStyle interiorBackgroundStyle;
@property (readonly) NSInteger numberOfColumns;
- (id)viewAtColumn:(NSInteger)column;
- (void)drawBackgroundInRect:(NSRect)dirtyRect;
- (void)drawSelectionInRect:(NSRect)dirtyRect;
- (void)drawSeparatorInRect:(NSRect)dirtyRect;
- (void)drawDraggingDestinationFeedbackInRect:(NSRect)dirtyRect;
@end

@interface NSTableCellView : NSView
@property (strong) id objectValue;
@property (assign) NSImageView *imageView;
@property (assign) NSTextField *textField;
@property NSBackgroundStyle backgroundStyle;
@property NSTableViewRowSizeStyle rowSizeStyle;
@end

@protocol NSTableViewDataSource <NSObject>
@optional
- (NSInteger)numberOfRowsInTableView:(NSTableView *)tableView;
- (id)tableView:(NSTableView *)tableView objectValueForTableColumn:(NSTableColumn *)tableColumn row:(NSInteger)row;
- (void)tableView:(NSTableView *)tableView setObjectValue:(id)object forTableColumn:(NSTableColumn *)tableColumn row:(NSInteger)row;
- (void)tableView:(NSTableView *)tableView sortDescriptorsDidChange:(NSArray<NSSortDescriptor *> *)oldDescriptors;
- (id<NSPasteboardWriting>)tableView:(NSTableView *)tableView pasteboardWriterForRow:(NSInteger)row;
- (BOOL)tableView:(NSTableView *)tableView writeRowsWithIndexes:(NSIndexSet *)rowIndexes toPasteboard:(NSPasteboard *)pboard;
- (NSDragOperation)tableView:(NSTableView *)tableView validateDrop:(id<NSDraggingInfo>)info proposedRow:(NSInteger)row proposedDropOperation:(NSTableViewDropOperation)dropOperation;
- (BOOL)tableView:(NSTableView *)tableView acceptDrop:(id<NSDraggingInfo>)info row:(NSInteger)row dropOperation:(NSTableViewDropOperation)dropOperation;
@end

@protocol NSTableViewDelegate <NSControlTextEditingDelegate>
@optional
- (NSView *)tableView:(NSTableView *)tableView viewForTableColumn:(NSTableColumn *)tableColumn row:(NSInteger)row;
- (NSTableRowView *)tableView:(NSTableView *)tableView rowViewForRow:(NSInteger)row;
- (void)tableView:(NSTableView *)tableView didAddRowView:(NSTableRowView *)rowView forRow:(NSInteger)row;
- (void)tableView:(NSTableView *)tableView didRemoveRowView:(NSTableRowView *)rowView forRow:(NSInteger)row;
- (CGFloat)tableView:(NSTableView *)tableView heightOfRow:(NSInteger)row;
- (BOOL)tableView:(NSTableView *)tableView isGroupRow:(NSInteger)row;
- (BOOL)tableView:(NSTableView *)tableView shouldSelectRow:(NSInteger)row;
- (NSIndexSet *)tableView:(NSTableView *)tableView selectionIndexesForProposedSelection:(NSIndexSet *)proposedSelectionIndexes;
- (BOOL)tableView:(NSTableView *)tableView shouldEditTableColumn:(NSTableColumn *)tableColumn row:(NSInteger)row;
- (BOOL)tableView:(NSTableView *)tableView shouldSelectTableColumn:(NSTableColumn *)tableColumn;
- (void)tableView:(NSTableView *)tableView willDisplayCell:(id)cell forTableColumn:(NSTableColumn *)tableColumn row:(NSInteger)row;
- (NSCell *)tableView:(NSTableView *)tableView dataCellForTableColumn:(NSTableColumn *)tableColumn row:(NSInteger)row;
- (void)tableView:(NSTableView *)tableView mouseDownInHeaderOfTableColumn:(NSTableColumn *)tableColumn;
- (void)tableView:(NSTableView *)tableView didClickTableColumn:(NSTableColumn *)tableColumn;
- (NSString *)tableView:(NSTableView *)tableView toolTipForCell:(NSCell *)cell rect:(NSRectPointer)rect tableColumn:(NSTableColumn *)tableColumn row:(NSInteger)row mouseLocation:(NSPoint)mouseLocation;
- (NSString *)tableView:(NSTableView *)tableView typeSelectStringForTableColumn:(NSTableColumn *)tableColumn row:(NSInteger)row;
- (NSArray<NSTableViewRowAction *> *)tableView:(NSTableView *)tableView rowActionsForRow:(NSInteger)row edge:(NSTableRowActionEdge)edge;
- (void)tableViewSelectionDidChange:(NSNotification *)notification;
- (void)tableViewSelectionIsChanging:(NSNotification *)notification;
- (void)tableViewColumnDidMove:(NSNotification *)notification;
- (void)tableViewColumnDidResize:(NSNotification *)notification;
@end

@interface NSTableViewRowAction : NSObject <NSCopying>
@end

@interface NSTableView : NSControl <NSUserInterfaceValidations>
@property (assign) id<NSTableViewDataSource> dataSource;
@property (assign) id<NSTableViewDelegate> delegate;
@property (strong) NSTableHeaderView *headerView;
@property (strong) NSView *cornerView;
@property BOOL allowsColumnReordering;
@property BOOL allowsColumnResizing;
@property BOOL allowsMultipleSelection;
@property BOOL allowsEmptySelection;
@property BOOL allowsColumnSelection;
@property BOOL allowsTypeSelect;
@property BOOL usesAlternatingRowBackgroundColors;
@property NSTableViewColumnAutoresizingStyle columnAutoresizingStyle;
@property NSTableViewGridLineStyle gridStyleMask;
@property NSSize intercellSpacing;
@property (copy) NSColor *backgroundColor;
@property (copy) NSColor *gridColor;
@property CGFloat rowHeight;
@property NSTableViewRowSizeStyle rowSizeStyle;
@property (readonly) NSTableViewRowSizeStyle effectiveRowSizeStyle;
@property NSTableViewStyle style;
@property (readonly) NSTableViewStyle effectiveStyle;
@property NSTableViewSelectionHighlightStyle selectionHighlightStyle;
@property NSTableViewDraggingDestinationFeedbackStyle draggingDestinationFeedbackStyle;
@property BOOL floatsGroupRows;
@property BOOL autosaveTableColumns;
@property (copy) NSString *autosaveName;
@property (readonly) NSInteger numberOfColumns;
@property (readonly) NSInteger numberOfRows;
@property (readonly) NSInteger selectedRow;
@property (readonly) NSInteger selectedColumn;
@property (readonly) NSInteger clickedRow;
@property (readonly) NSInteger clickedColumn;
@property (readonly) NSInteger numberOfSelectedRows;
@property (readonly) NSInteger numberOfSelectedColumns;
@property (readonly) NSInteger editedRow;
@property (readonly) NSInteger editedColumn;
@property (readonly, copy) NSArray<NSTableColumn *> *tableColumns;
@property (readonly, copy) NSIndexSet *selectedRowIndexes;
@property (readonly, copy) NSIndexSet *selectedColumnIndexes;
@property BOOL usesAutomaticRowHeights;
@property SEL doubleAction;
@property (copy) NSArray<NSSortDescriptor *> *sortDescriptors;
@property (strong) NSTableColumn *highlightedTableColumn;
@property BOOL verticalMotionCanBeginDrag;
- (void)addTableColumn:(NSTableColumn *)tableColumn;
- (void)removeTableColumn:(NSTableColumn *)tableColumn;
- (void)moveColumn:(NSInteger)oldIndex toColumn:(NSInteger)newIndex;
- (NSInteger)columnWithIdentifier:(NSUserInterfaceItemIdentifier)identifier;
- (NSTableColumn *)tableColumnWithIdentifier:(NSUserInterfaceItemIdentifier)identifier;
- (void)reloadData;
- (void)reloadDataForRowIndexes:(NSIndexSet *)rowIndexes columnIndexes:(NSIndexSet *)columnIndexes;
- (void)noteNumberOfRowsChanged;
- (void)selectRowIndexes:(NSIndexSet *)indexes byExtendingSelection:(BOOL)extend;
- (void)selectColumnIndexes:(NSIndexSet *)indexes byExtendingSelection:(BOOL)extend;
- (void)deselectRow:(NSInteger)row;
- (void)deselectColumn:(NSInteger)column;
- (void)deselectAll:(id)sender;
- (BOOL)isRowSelected:(NSInteger)row;
- (BOOL)isColumnSelected:(NSInteger)column;
- (NSRect)rectOfRow:(NSInteger)row;
- (NSRect)rectOfColumn:(NSInteger)column;
- (NSRange)rowsInRect:(NSRect)rect;
- (NSIndexSet *)columnIndexesInRect:(NSRect)rect;
- (NSInteger)rowAtPoint:(NSPoint)point;
- (NSInteger)columnAtPoint:(NSPoint)point;
- (NSRect)frameOfCellAtColumn:(NSInteger)column row:(NSInteger)row;
- (void)scrollRowToVisible:(NSInteger)row;
- (void)scrollColumnToVisible:(NSInteger)column;
- (void)editColumn:(NSInteger)column row:(NSInteger)row withEvent:(NSEvent *)event select:(BOOL)select;
- (id)viewAtColumn:(NSInteger)column row:(NSInteger)row makeIfNecessary:(BOOL)makeIfNecessary;
- (NSTableRowView *)rowViewAtRow:(NSInteger)row makeIfNecessary:(BOOL)makeIfNecessary;
- (id)makeViewWithIdentifier:(NSUserInterfaceItemIdentifier)identifier owner:(id)owner;
- (void)registerNib:(NSNib *)nib forIdentifier:(NSUserInterfaceItemIdentifier)identifier;
- (void)beginUpdates;
- (void)endUpdates;
- (void)insertRowsAtIndexes:(NSIndexSet *)indexes withAnimation:(NSUInteger)animationOptions;
- (void)removeRowsAtIndexes:(NSIndexSet *)indexes withAnimation:(NSUInteger)animationOptions;
- (void)moveRowAtIndex:(NSInteger)oldIndex toIndex:(NSInteger)newIndex;
- (void)noteHeightOfRowsWithIndexesChanged:(NSIndexSet *)indexSet;
- (void)sizeToFit;
- (void)sizeLastColumnToFit;
- (void)tile;
- (void)setDraggingSourceOperationMask:(NSDragOperation)mask forLocal:(BOOL)isLocal;
- (void)setDropRow:(NSInteger)row dropOperation:(NSTableViewDropOperation)dropOperation;
- (void)enumerateAvailableRowViewsUsingBlock:(void (^)(NSTableRowView *rowView, NSInteger row))handler;
- (void)setIndicatorImage:(NSImage *)anImage inTableColumn:(NSTableColumn *)tableColumn;
- (void)highlightSelectionInClipRect:(NSRect)clipRect;
- (void)drawGridInClipRect:(NSRect)clipRect;
@end
enum { NSTableViewAnimationEffectNone = 0, NSTableViewAnimationEffectFade = 1, NSTableViewAnimationEffectGap = 2, NSTableViewAnimationSlideUp = 0x10, NSTableViewAnimationSlideDown = 0x20, NSTableViewAnimationSlideLeft = 0x30, NSTableViewAnimationSlideRight = 0x40 };

@protocol NSOutlineViewDataSource <NSObject>
@optional
- (NSInteger)outlineView:(NSOutlineView *)outlineView numberOfChildrenOfItem:(id)item;
- (id)outlineView:(NSOutlineView *)outlineView child:(NSInteger)index ofItem:(id)item;
- (BOOL)outlineView:(NSOutlineView *)outlineView isItemExpandable:(id)item;
- (id)outlineView:(NSOutlineView *)outlineView objectValueForTableColumn:(NSTableColumn *)tableColumn byItem:(id)item;
- (void)outlineView:(NSOutlineView *)outlineView setObjectValue:(id)object forTableColumn:(NSTableColumn *)tableColumn byItem:(id)item;
- (id<NSPasteboardWriting>)outlineView:(NSOutlineView *)outlineView pasteboardWriterForItem:(id)item;
- (NSDragOperation)outlineView:(NSOutlineView *)outlineView validateDrop:(id<NSDraggingInfo>)info proposedItem:(id)item proposedChildIndex:(NSInteger)index;
- (BOOL)outlineView:(NSOutlineView *)outlineView acceptDrop:(id<NSDraggingInfo>)info item:(id)item childIndex:(NSInteger)index;
- (void)outlineView:(NSOutlineView *)outlineView sortDescriptorsDidChange:(NSArray<NSSortDescriptor *> *)oldDescriptors;
@end
@protocol NSOutlineViewDelegate <NSControlTextEditingDelegate>
@optional
- (NSView *)outlineView:(NSOutlineView *)outlineView viewForTableColumn:(NSTableColumn *)tableColumn item:(id)item;
- (NSTableRowView *)outlineView:(NSOutlineView *)outlineView rowViewForItem:(id)item;
- (BOOL)outlineView:(NSOutlineView *)outlineView isGroupItem:(id)item;
- (BOOL)outlineView:(NSOutlineView *)outlineView shouldSelectItem:(id)item;
- (BOOL)outlineView:(NSOutlineView *)outlineView shouldExpandItem:(id)item;
- (BOOL)outlineView:(NSOutlineView *)outlineView shouldCollapseItem:(id)item;
- (BOOL)outlineView:(NSOutlineView *)outlineView shouldEditTableColumn:(NSTableColumn *)tableColumn item:(id)item;
- (BOOL)outlineView:(NSOutlineView *)outlineView shouldShowOutlineCellForItem:(id)item;
- (CGFloat)outlineView:(NSOutlineView *)outlineView heightOfRowByItem:(id)item;
- (void)outlineView:(NSOutlineView *)outlineView willDisplayCell:(id)cell forTableColumn:(NSTableColumn *)tableColumn item:(id)item;
- (NSIndexSet *)outlineView:(NSOutlineView *)outlineView selectionIndexesForProposedSelection:(NSIndexSet *)proposedSelectionIndexes;
- (void)outlineViewSelectionDidChange:(NSNotification *)notification;
- (void)outlineViewItemWillExpand:(NSNotification *)notification;
- (void)outlineViewItemDidExpand:(NSNotification *)notification;
- (void)outlineViewItemWillCollapse:(NSNotification *)notification;
- (void)outlineViewItemDidCollapse:(NSNotification *)notification;
@end
@interface NSOutlineView : NSTableView
@property (assign) id<NSOutlineViewDataSource> dataSource;
@property (assign) id<NSOutlineViewDelegate> delegate;
@property (strong) NSTableColumn *outlineTableColumn;
@property CGFloat indentationPerLevel;
@property BOOL autoresizesOutlineColumn;
@property BOOL indentationMarkerFollowsCell;
@property BOOL autosaveExpandedItems;
@property BOOL stronglyReferencesItems;
- (void)reloadItem:(id)item;
- (void)reloadItem:(id)item reloadChildren:(BOOL)reloadChildren;
- (void)expandItem:(id)item;
- (void)expandItem:(id)item expandChildren:(BOOL)expandChildren;
- (void)collapseItem:(id)item;
- (void)collapseItem:(id)item collapseChildren:(BOOL)collapseChildren;
- (BOOL)isItemExpanded:(id)item;
- (BOOL)isExpandable:(id)item;
- (id)itemAtRow:(NSInteger)row;
- (NSInteger)rowForItem:(id)item;
- (NSInteger)levelForItem:(id)item;
- (NSInteger)levelForRow:(NSInteger)row;
- (id)parentForItem:(id)item;
- (NSInteger)childIndexForItem:(id)item;
- (NSRect)frameOfOutlineCellAtRow:(NSInteger)row;
- (void)insertItemsAtIndexes:(NSIndexSet *)indexes inParent:(id)parent withAnimation:(NSUInteger)animationOptions;
- (void)removeItemsAtIndexes:(NSIndexSet *)indexes inParent:(id)parent withAnimation:(NSUInteger)animationOptions;
- (void)moveItemAtIndex:(NSInteger)fromIndex inParent:(id)oldParent toIndex:(NSInteger)toIndex inParent:(id)newParent;
- (void)setDropItem:(id)item dropChildIndex:(NSInteger)index;
@end

@protocol NSSplitViewDelegate <NSObject>
@optional
- (BOOL)splitView:(NSSplitView *)splitView canCollapseSubview:(NSView *)subview;
- (BOOL)splitView:(NSSplitView *)splitView shouldCollapseSubview:(NSView *)subview forDoubleClickOnDividerAtIndex:(NSInteger)dividerIndex;
- (CGFloat)splitView:(NSSplitView *)splitView constrainMinCoordinate:(CGFloat)proposedMinimumPosition ofSubviewAt:(NSInteger)dividerIndex;
- (CGFloat)splitView:(NSSplitView *)splitView constrainMaxCoordinate:(CGFloat)proposedMaximumPosition ofSubviewAt:(NSInteger)dividerIndex;
- (CGFloat)splitView:(NSSplitView *)splitView constrainSplitPosition:(CGFloat)proposedPosition ofSubviewAt:(NSInteger)dividerIndex;
- (void)splitView:(NSSplitView *)splitView resizeSubviewsWithOldSize:(NSSize)oldSize;
- (BOOL)splitView:(NSSplitView *)splitView shouldAdjustSizeOfSubview:(NSView *)view;
- (BOOL)splitView:(NSSplitView *)splitView shouldHideDividerAtIndex:(NSInteger)dividerIndex;
- (NSRect)splitView:(NSSplitView *)splitView effectiveRect:(NSRect)proposedEffectiveRect forDrawnRect:(NSRect)drawnRect ofDividerAtIndex:(NSInteger)dividerIndex;
- (NSRect)splitView:(NSSplitView *)splitView additionalEffectiveRectOfDividerAtIndex:(NSInteger)dividerIndex;
- (void)splitViewWillResizeSubviews:(NSNotification *)notification;
- (void)splitViewDidResizeSubviews:(NSNotification *)notification;
@end
@interface NSSplitView : NSView
@property (getter=isVertical) BOOL vertical;
@property NSSplitViewDividerStyle dividerStyle;
@property (readonly, copy) NSColor *dividerColor;
@property (readonly) CGFloat dividerThickness;
@property (assign) id<NSSplitViewDelegate> delegate;
@property (copy) NSString *autosaveName;
@property BOOL arrangesAllSubviews;
@property (readonly, copy) NSArray<__kindof NSView *> *arrangedSubviews;
- (void)addArrangedSubview:(NSView *)view;
- (void)insertArrangedSubview:(NSView *)view atIndex:(NSInteger)index;
- (void)removeArrangedSubview:(NSView *)view;
- (BOOL)isSubviewCollapsed:(NSView *)subview;
- (void)adjustSubviews;
- (void)setPosition:(CGFloat)position ofDividerAtIndex:(NSInteger)dividerIndex;
- (CGFloat)minPossiblePositionOfDividerAtIndex:(NSInteger)dividerIndex;
- (CGFloat)maxPossiblePositionOfDividerAtIndex:(NSInteger)dividerIndex;
- (void)setHoldingPriority:(NSLayoutPriority)priority forSubviewAtIndex:(NSInteger)subviewIndex;
- (NSLayoutPriority)holdingPriorityForSubviewAtIndex:(NSInteger)subviewIndex;
- (void)drawDividerInRect:(NSRect)rect;
@end
extern const CGFloat NSSplitViewControllerAutomaticDimension;
@interface NSSplitViewItem : NSObject <NSAnimatablePropertyContainer, NSUserInterfaceValidations>
+ (instancetype)splitViewItemWithViewController:(NSViewController *)viewController;
+ (instancetype)sidebarWithViewController:(NSViewController *)viewController;
+ (instancetype)contentListWithViewController:(NSViewController *)viewController;
+ (instancetype)inspectorWithViewController:(NSViewController *)viewController;
@property (readonly) NSSplitViewItemBehavior behavior;
@property (strong) NSViewController *viewController;
@property (getter=isCollapsed) BOOL collapsed;
@property BOOL canCollapse;
@property (getter=isSpringLoaded) BOOL springLoaded;
@property CGFloat minimumThickness;
@property CGFloat maximumThickness;
@property CGFloat preferredThicknessFraction;
@property NSLayoutPriority holdingPriority;
@property (readonly) CGFloat automaticMaximumThickness;
@property BOOL allowsFullHeightLayout;
@property NSTitlebarSeparatorStyle titlebarSeparatorStyle;
@end
@interface NSSplitViewController : NSViewController <NSSplitViewDelegate, NSUserInterfaceValidations>
@property (strong) NSSplitView *splitView;
@property (copy) NSArray<NSSplitViewItem *> *splitViewItems;
@property CGFloat minimumThicknessForInlineSidebars;
- (void)addSplitViewItem:(NSSplitViewItem *)splitViewItem;
- (void)insertSplitViewItem:(NSSplitViewItem *)splitViewItem atIndex:(NSInteger)index;
- (void)removeSplitViewItem:(NSSplitViewItem *)splitViewItem;
- (NSSplitViewItem *)splitViewItemForViewController:(NSViewController *)viewController;
- (void)toggleSidebar:(id)sender;
- (void)toggleInspector:(id)sender;
@end

@protocol NSTabViewDelegate <NSObject>
@optional
- (void)tabView:(NSTabView *)tabView didSelectTabViewItem:(NSTabViewItem *)tabViewItem;
- (BOOL)tabView:(NSTabView *)tabView shouldSelectTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)tabView:(NSTabView *)tabView willSelectTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)tabViewDidChangeNumberOfTabViewItems:(NSTabView *)tabView;
@end
@interface NSTabViewItem : NSObject <NSCoding>
+ (instancetype)tabViewItemWithViewController:(NSViewController *)viewController;
- (instancetype)initWithIdentifier:(id)identifier;
@property (strong) id identifier;
@property (copy) NSString *label;
@property (strong) NSImage *image;
@property (strong) NSView *view;
@property (strong) NSViewController *viewController;
@property (strong) NSView *initialFirstResponder;
@property (readonly, assign) NSTabView *tabView;
@property (copy) NSString *toolTip;
@end
@interface NSTabView : NSView
@property NSTabViewType tabViewType;
@property (readonly, copy) NSArray<NSTabViewItem *> *tabViewItems;
@property (readonly, strong) NSTabViewItem *selectedTabViewItem;
@property (strong) NSFont *font;
@property BOOL drawsBackground;
@property BOOL allowsTruncatedLabels;
@property (assign) id<NSTabViewDelegate> delegate;
@property (readonly) NSRect contentRect;
@property NSControlSize controlSize;
@property NSSize minimumSize;
- (void)addTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)insertTabViewItem:(NSTabViewItem *)tabViewItem atIndex:(NSInteger)index;
- (void)removeTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)selectTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)selectTabViewItemAtIndex:(NSInteger)index;
- (void)selectTabViewItemWithIdentifier:(id)identifier;
- (void)selectFirstTabViewItem:(id)sender;
- (void)selectLastTabViewItem:(id)sender;
- (void)selectNextTabViewItem:(id)sender;
- (void)selectPreviousTabViewItem:(id)sender;
- (NSInteger)indexOfTabViewItem:(NSTabViewItem *)tabViewItem;
- (NSTabViewItem *)tabViewItemAtIndex:(NSInteger)index;
- (NSInteger)numberOfTabViewItems;
- (NSTabViewItem *)tabViewItemAtPoint:(NSPoint)point;
@end
@interface NSTabViewController : NSViewController <NSTabViewDelegate>
@property NSTabViewControllerTabStyle tabStyle;
@property (strong) NSTabView *tabView;
@property NSInteger selectedTabViewItemIndex;
@property (copy) NSArray<NSTabViewItem *> *tabViewItems;
- (void)addTabViewItem:(NSTabViewItem *)tabViewItem;
- (void)insertTabViewItem:(NSTabViewItem *)tabViewItem atIndex:(NSInteger)index;
- (void)removeTabViewItem:(NSTabViewItem *)tabViewItem;
@end

@interface NSStackView : NSView
+ (instancetype)stackViewWithViews:(NSArray<NSView *> *)views;
- (instancetype)initWithFrame:(NSRect)frameRect;
@property NSUserInterfaceLayoutOrientation orientation;
@property NSLayoutAttribute alignment;
@property NSEdgeInsets edgeInsets;
@property CGFloat spacing;
@property NSStackViewDistribution distribution;
@property BOOL detachesHiddenViews;
@property (readonly, copy) NSArray<__kindof NSView *> *arrangedSubviews;
- (void)addArrangedSubview:(NSView *)view;
- (void)insertArrangedSubview:(NSView *)view atIndex:(NSInteger)index;
- (void)removeArrangedSubview:(NSView *)view;
- (void)setCustomSpacing:(CGFloat)spacing afterView:(NSView *)view;
- (CGFloat)customSpacingAfterView:(NSView *)view;
- (void)addView:(NSView *)view inGravity:(NSStackViewGravity)gravity;
- (void)setViews:(NSArray<NSView *> *)views inGravity:(NSStackViewGravity)gravity;
- (void)setClippingResistancePriority:(NSLayoutPriority)clippingResistancePriority forOrientation:(NSLayoutConstraintOrientation)orientation;
- (void)setHuggingPriority:(NSLayoutPriority)huggingPriority forOrientation:(NSLayoutConstraintOrientation)orientation;
@end

@interface NSGridCell : NSObject
@property (assign) NSView *contentView;
@property NSGridCellPlacement xPlacement;
@property NSGridCellPlacement yPlacement;
@end
@interface NSGridRow : NSObject
@property CGFloat height, topPadding, bottomPadding;
@property (getter=isHidden) BOOL hidden;
@property NSGridCellPlacement yPlacement;
@property (readonly) NSInteger numberOfCells;
- (NSGridCell *)cellAtIndex:(NSInteger)index;
- (void)mergeCellsInRange:(NSRange)range;
@end
@interface NSGridColumn : NSObject
@property CGFloat width, leadingPadding, trailingPadding;
@property (getter=isHidden) BOOL hidden;
@property NSGridCellPlacement xPlacement;
@property (readonly) NSInteger numberOfCells;
- (NSGridCell *)cellAtIndex:(NSInteger)index;
- (void)mergeCellsInRange:(NSRange)range;
@end
@interface NSGridView : NSView
+ (instancetype)gridViewWithNumberOfColumns:(NSInteger)columnCount rows:(NSInteger)rowCount;
+ (instancetype)gridViewWithViews:(NSArray<NSArray<NSView *> *> *)rows;
@property (readonly) NSInteger numberOfRows;
@property (readonly) NSInteger numberOfColumns;
@property CGFloat rowSpacing;
@property CGFloat columnSpacing;
@property NSGridCellPlacement xPlacement;
@property NSGridCellPlacement yPlacement;
@property NSInteger rowAlignment;
- (NSGridRow *)rowAtIndex:(NSInteger)index;
- (NSGridColumn *)columnAtIndex:(NSInteger)index;
- (NSGridCell *)cellAtColumnIndex:(NSInteger)columnIndex rowIndex:(NSInteger)rowIndex;
- (NSGridRow *)addRowWithViews:(NSArray<NSView *> *)views;
- (NSGridColumn *)addColumnWithViews:(NSArray<NSView *> *)views;
- (NSGridRow *)insertRowAtIndex:(NSInteger)index withViews:(NSArray<NSView *> *)views;
- (void)removeRowAtIndex:(NSInteger)index;
- (void)mergeCellsInHorizontalRange:(NSRange)hRange verticalRange:(NSRange)vRange;
@end
extern const CGFloat NSGridViewSizeForContent;

/* ---- the toolbar ---- */
@protocol NSToolbarDelegate <NSObject>
@optional
- (NSToolbarItem *)toolbar:(NSToolbar *)toolbar itemForItemIdentifier:(NSToolbarItemIdentifier)itemIdentifier willBeInsertedIntoToolbar:(BOOL)flag;
- (NSArray<NSToolbarItemIdentifier> *)toolbarDefaultItemIdentifiers:(NSToolbar *)toolbar;
- (NSArray<NSToolbarItemIdentifier> *)toolbarAllowedItemIdentifiers:(NSToolbar *)toolbar;
- (NSArray<NSToolbarItemIdentifier> *)toolbarSelectableItemIdentifiers:(NSToolbar *)toolbar;
- (void)toolbarWillAddItem:(NSNotification *)notification;
- (void)toolbarDidRemoveItem:(NSNotification *)notification;
@end
@protocol NSToolbarItemValidation <NSObject>
- (BOOL)validateToolbarItem:(NSToolbarItem *)item;
@end
@interface NSToolbarItem : NSObject <NSCopying, NSValidatedUserInterfaceItem, NSMenuItemValidation>
- (instancetype)initWithItemIdentifier:(NSToolbarItemIdentifier)itemIdentifier;
@property (readonly, copy) NSToolbarItemIdentifier itemIdentifier;
@property (readonly, assign) NSToolbar *toolbar;
@property (copy) NSString *label;
@property (copy) NSString *paletteLabel;
@property (copy) NSString *title;
@property (copy) NSString *toolTip;
@property NSInteger tag;
@property (assign) id target;
@property SEL action;
@property (getter=isEnabled) BOOL enabled;
@property (strong) NSImage *image;
@property (strong) NSView *view;
@property (copy) NSMenuItem *menuFormRepresentation;
@property NSSize minSize;
@property NSSize maxSize;
@property NSToolbarItemVisibilityPriority visibilityPriority;
@property BOOL autovalidates;
@property (getter=isBordered) BOOL bordered;
@property (getter=isNavigational) BOOL navigational;
- (void)validate;
@end
@interface NSToolbarItemGroup : NSToolbarItem
+ (instancetype)groupWithItemIdentifier:(NSToolbarItemIdentifier)itemIdentifier titles:(NSArray<NSString *> *)titles selectionMode:(NSToolbarItemGroupSelectionMode)selectionMode labels:(NSArray<NSString *> *)labels target:(id)target action:(SEL)action;
+ (instancetype)groupWithItemIdentifier:(NSToolbarItemIdentifier)itemIdentifier images:(NSArray<NSImage *> *)images selectionMode:(NSToolbarItemGroupSelectionMode)selectionMode labels:(NSArray<NSString *> *)labels target:(id)target action:(SEL)action;
@property (copy) NSArray<__kindof NSToolbarItem *> *subitems;
@property NSToolbarItemGroupControlRepresentation controlRepresentation;
@property NSToolbarItemGroupSelectionMode selectionMode;
@property NSInteger selectedIndex;
- (void)setSelected:(BOOL)selected atIndex:(NSInteger)index;
- (BOOL)isSelectedAtIndex:(NSInteger)index;
@end
@interface NSMenuToolbarItem : NSToolbarItem
@property (strong) NSMenu *menu;
@property BOOL showsIndicator;
@end
@interface NSSearchToolbarItem : NSToolbarItem
@property (strong) NSSearchField *searchField;
@property BOOL resignsFirstResponderWithCancel;
@property CGFloat preferredWidthForSearchField;
@end
@protocol NSSharingServicePickerToolbarItemDelegate <NSObject>
@end
@interface NSSharingServicePickerToolbarItem : NSToolbarItem
@property (assign) id<NSSharingServicePickerToolbarItemDelegate> delegate;
@end
@interface NSToolbar : NSObject
- (instancetype)initWithIdentifier:(NSToolbarIdentifier)identifier;
@property (readonly, copy) NSToolbarIdentifier identifier;
@property (assign) id<NSToolbarDelegate> delegate;
@property NSToolbarDisplayMode displayMode;
@property NSToolbarSizeMode sizeMode;
@property (getter=isVisible) BOOL visible;
@property BOOL allowsUserCustomization;
@property BOOL autosavesConfiguration;
@property BOOL showsBaselineSeparator;
@property BOOL allowsExtensionItems;
@property (copy) NSToolbarItemIdentifier selectedItemIdentifier;
@property (copy) NSToolbarItemIdentifier centeredItemIdentifier;
@property (copy) NSSet<NSToolbarItemIdentifier> *centeredItemIdentifiers;
@property (readonly, copy) NSArray<NSToolbarItem *> *items;
@property (readonly, copy) NSArray<NSToolbarItem *> *visibleItems;
@property (readonly) BOOL customizationPaletteIsRunning;
- (void)insertItemWithItemIdentifier:(NSToolbarItemIdentifier)itemIdentifier atIndex:(NSInteger)index;
- (void)removeItemAtIndex:(NSInteger)index;
- (void)validateVisibleItems;
- (void)runCustomizationPalette:(id)sender;
@end
