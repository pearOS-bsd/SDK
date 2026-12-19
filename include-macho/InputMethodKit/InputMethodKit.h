/* <InputMethodKit/InputMethodKit.h>: HAND-WRITTEN declarations of the public API of InputMethodKit that the input methods of the apps repository use (AinuIM), written from the documented API
 * (IMKServer, IMKInputController, the IMKTextInput client protocol).  The implementations are the Mac's framework, which dyld loads at run time; every signature here must be the documented one. */
#import <Cocoa/Cocoa.h>

@protocol IMKTextInput <NSObject>
- (void)insertText:(id)string replacementRange:(NSRange)replacementRange;
- (void)setMarkedText:(id)string selectionRange:(NSRange)selectionRange replacementRange:(NSRange)replacementRange;
- (NSRange)selectedRange;
- (NSRange)markedRange;
- (NSAttributedString *)attributedSubstringFromRange:(NSRange)range;
- (NSInteger)length;
- (NSString *)bundleIdentifier;
- (NSDictionary *)attributesForCharacterIndex:(NSInteger)index lineHeightRectangle:(NSRect *)lineRect;
- (void)overrideKeyboardWithKeyboardNamed:(NSString *)keyboardUniqueName;
- (void)selectMode:(NSString *)modeIdentifier;
- (BOOL)supportsUnicode;
- (BOOL)supportsProperty:(long)property;
@end

@protocol IMKStateSetting
- (void)activateServer:(id)sender;
- (void)deactivateServer:(id)sender;
- (id)valueForTag:(long)tag client:(id)sender;
- (void)setValue:(id)value forTag:(long)tag client:(id)sender;
- (NSDictionary *)modes:(id)sender;
- (NSUInteger)recognizedEvents:(id)sender;
- (void)showPreferences:(id)sender;
@end

@protocol IMKMouseHandling
- (BOOL)mouseDownOnCharacterIndex:(NSUInteger)index coordinate:(NSPoint)point withModifier:(NSUInteger)flags continueTracking:(BOOL *)keepTracking client:(id)sender;
- (BOOL)mouseUpOnCharacterIndex:(NSUInteger)index coordinate:(NSPoint)point withModifier:(NSUInteger)flags client:(id)sender;
- (BOOL)mouseMovedOnCharacterIndex:(NSUInteger)index coordinate:(NSPoint)point withModifier:(NSUInteger)flags client:(id)sender;
@end

@interface IMKInputController : NSObject <IMKStateSetting, IMKMouseHandling>
- (id)initWithServer:(id)server delegate:(id)delegate client:(id)inputClient;
- (void)updateComposition;
- (void)cancelComposition;
- (id)client;
- (id)server;
- (id)delegate;
- (void)setDelegate:(id)newDelegate;
- (NSMenu *)menu;
- (BOOL)inputText:(NSString *)string client:(id)sender;
- (BOOL)inputText:(NSString *)string key:(NSInteger)keyCode modifiers:(NSUInteger)flags client:(id)sender;
- (BOOL)handleEvent:(NSEvent *)event client:(id)sender;
- (BOOL)didCommandBySelector:(SEL)aSelector client:(id)sender;
- (id)composedString:(id)sender;
- (NSAttributedString *)originalString:(id)sender;
- (void)commitComposition:(id)sender;
- (NSArray *)candidates:(id)sender;
@end

@interface IMKServer : NSObject
- (id)initWithName:(NSString *)name bundleIdentifier:(NSString *)bundleIdentifier;
- (id)initWithName:(NSString *)name controllerClass:(Class)controllerClassID delegateClass:(Class)delegateClassID;
- (NSString *)bundle;
- (BOOL)paletteWillTerminate;
- (BOOL)lastKeyEventWasDeadKey;
@end
