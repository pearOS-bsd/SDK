/* <OSAKit/OSAKit.h>: HAND-WRITTEN declarations of the public API of OSAKit that the applications of the apps repository use, written from the documented API (Apple's header is not open).  The implementation
 * is the Mac's framework that dyld loads at run time; every signature here must be the documented one. */
#import <Cocoa/Cocoa.h>
extern NSString *const OSAScriptErrorMessageKey, *const OSAScriptErrorBriefMessageKey, *const OSAScriptErrorNumberKey, *const OSAScriptErrorRangeKey, *const OSAScriptErrorAppNameKey;
@class OSALanguage;
@interface OSALanguage : NSObject
+ (NSArray<NSString *> *)availableLanguages;
+ (OSALanguage *)languageForName:(NSString *)name;
+ (OSALanguage *)defaultLanguage;
@property (readonly, copy) NSString *name;
@end
@interface OSAScript : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithSource:(NSString *)source;
- (instancetype)initWithSource:(NSString *)source language:(OSALanguage *)language;
- (instancetype)initWithContentsOfURL:(NSURL *)url error:(NSDictionary<NSString *, id> **)errorInfo;
@property (readonly, copy) NSString *source;
@property (strong) OSALanguage *language;
@property (readonly, getter=isCompiled) BOOL compiled;
- (BOOL)compileAndReturnError:(NSDictionary<NSString *, id> **)errorInfo;
- (NSAppleEventDescriptor *)executeAndReturnError:(NSDictionary<NSString *, id> **)errorInfo;
- (NSAppleEventDescriptor *)executeAndReturnDisplayValue:(NSAttributedString **)displayValue error:(NSDictionary<NSString *, id> **)errorInfo;
- (BOOL)writeToURL:(NSURL *)url ofType:(NSString *)type error:(NSDictionary<NSString *, id> **)errorInfo;
@end
