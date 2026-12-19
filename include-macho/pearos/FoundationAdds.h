/* Public Foundation API that the open Foundation headers of the build (ravynOS', from dyld/tools/sdk) do not declare.  Declarations only, written from the public API documentation: the
 * implementations are the Mac's Foundation that dyld loads at run time.  Only what the applications of the apps repository use; a name that is missing is added here, not guessed. */
#import <Foundation/Foundation.h>
#import <Foundation/NSTextCheckingResult.h>
#import <Foundation/NSURLCredential.h>

typedef NSString *NSAttributedStringKey;
typedef NS_ENUM(NSUInteger, NSRoundingMode) { NSRoundPlain, NSRoundDown, NSRoundUp, NSRoundBankers };
@interface NSDecimalNumberHandler : NSObject <NSDecimalNumberBehaviors, NSSecureCoding>
+ (NSDecimalNumberHandler *)defaultDecimalNumberHandler;
+ (NSDecimalNumberHandler *)decimalNumberHandlerWithRoundingMode:(NSRoundingMode)roundingMode scale:(short)scale raiseOnExactness:(BOOL)exact raiseOnOverflow:(BOOL)overflow raiseOnUnderflow:(BOOL)underflow raiseOnDivideByZero:(BOOL)divideByZero;
- (instancetype)initWithRoundingMode:(NSRoundingMode)roundingMode scale:(short)scale raiseOnExactness:(BOOL)exact raiseOnOverflow:(BOOL)overflow raiseOnUnderflow:(BOOL)underflow raiseOnDivideByZero:(BOOL)divideByZero;
@end

/* ---- strings ---- */
enum { NSDiacriticInsensitiveSearch = 128, NSWidthInsensitiveSearch = 256, NSForcedOrderingSearch = 512, NSRegularExpressionSearch = 1024 };
typedef NS_OPTIONS(NSUInteger, NSStringEnumerationOptions) { NSStringEnumerationByLines = 0, NSStringEnumerationByParagraphs = 1, NSStringEnumerationByComposedCharacterSequences = 2,
	NSStringEnumerationByWords = 3, NSStringEnumerationBySentences = 4, NSStringEnumerationReverse = 1UL << 8, NSStringEnumerationSubstringNotRequired = 1UL << 9, NSStringEnumerationLocalized = 1UL << 10 };
@interface NSString (PearFoundationAdds)
- (BOOL)containsString:(NSString *)str;
- (BOOL)localizedCaseInsensitiveContainsString:(NSString *)str;
- (BOOL)localizedStandardContainsString:(NSString *)str;
- (void)enumerateSubstringsInRange:(NSRange)range options:(NSStringEnumerationOptions)opts usingBlock:(void (^)(NSString *substring, NSRange substringRange, NSRange enclosingRange, BOOL *stop))block;
@end
@interface NSCharacterSet (PearFoundationAdds)
@property (class, readonly, copy) NSCharacterSet *URLQueryAllowedCharacterSet;
@property (class, readonly, copy) NSCharacterSet *URLHostAllowedCharacterSet;
@property (class, readonly, copy) NSCharacterSet *URLPathAllowedCharacterSet;
@end

/* ---- locale, calendar, dates ---- */
@interface NSLocale (PearFoundationAdds)
+ (instancetype)localeWithLocaleIdentifier:(NSString *)ident;
@property (readonly, copy) NSString *decimalSeparator;
@property (readonly, copy) NSString *groupingSeparator;
@property (readonly, copy) NSString *currencySymbol;
@property (readonly, copy) NSString *currencyCode;
@property (readonly, copy) NSString *localeIdentifier;
@property (readonly) BOOL usesMetricSystem;
@property (readonly, copy) NSString *countryCode;
@property (readonly, copy) NSString *languageCode;
@end
@interface NSDateFormatter (PearFoundationAdds)
@property (copy) NSLocale *locale;
+ (NSString *)localizedStringFromDate:(NSDate *)date dateStyle:(NSDateFormatterStyle)dstyle timeStyle:(NSDateFormatterStyle)tstyle;
+ (NSString *)dateFormatFromTemplate:(NSString *)tmplate options:(NSUInteger)opts locale:(NSLocale *)locale;
@end
enum { NSCalendarUnitEra = 2, NSCalendarUnitYear = 4, NSCalendarUnitMonth = 8, NSCalendarUnitDay = 16, NSCalendarUnitHour = 32, NSCalendarUnitMinute = 64, NSCalendarUnitSecond = 128,
	NSCalendarUnitWeekday = 512, NSCalendarUnitWeekdayOrdinal = 1024, NSCalendarUnitQuarter = 2048, NSCalendarUnitWeekOfMonth = 4096, NSCalendarUnitWeekOfYear = 8192,
	NSCalendarUnitYearForWeekOfYear = 16384, NSCalendarUnitNanosecond = 32768, NSCalendarUnitCalendar = 1 << 20, NSCalendarUnitTimeZone = 1 << 21 };
typedef NSString *NSCalendarIdentifier;
extern NSCalendarIdentifier const NSCalendarIdentifierGregorian;
@interface NSCalendar (PearFoundationAdds)
+ (NSCalendar *)calendarWithIdentifier:(NSCalendarIdentifier)calendarIdentifierConstant;
- (NSInteger)component:(NSCalendarUnit)unit fromDate:(NSDate *)date;
- (BOOL)rangeOfUnit:(NSCalendarUnit)unit startDate:(NSDate **)datep interval:(NSTimeInterval *)tip forDate:(NSDate *)date;
- (NSDate *)startOfDayForDate:(NSDate *)date;
- (BOOL)isDate:(NSDate *)date1 inSameDayAsDate:(NSDate *)date2;
- (BOOL)isDateInToday:(NSDate *)date;
- (BOOL)isDateInYesterday:(NSDate *)date;
- (BOOL)isDateInTomorrow:(NSDate *)date;
- (BOOL)isDateInWeekend:(NSDate *)date;
- (NSDate *)dateBySettingHour:(NSInteger)h minute:(NSInteger)m second:(NSInteger)s ofDate:(NSDate *)date options:(NSUInteger)opts;
@end
@interface NSDateComponents (PearFoundationAdds)
- (void)setValue:(NSInteger)value forComponent:(NSCalendarUnit)unit;
- (NSInteger)valueForComponent:(NSCalendarUnit)unit;
@end

/* ---- data, errors, processes ---- */
typedef NS_OPTIONS(NSUInteger, NSDataBase64EncodingOptions) { NSDataBase64Encoding64CharacterLineLength = 1UL << 0, NSDataBase64Encoding76CharacterLineLength = 1UL << 1,
	NSDataBase64EncodingEndLineWithCarriageReturn = 1UL << 4, NSDataBase64EncodingEndLineWithLineFeed = 1UL << 5 };
typedef NS_OPTIONS(NSUInteger, NSDataBase64DecodingOptions) { NSDataBase64DecodingIgnoreUnknownCharacters = 1UL << 0 };
@interface NSData (PearFoundationAdds)
- (instancetype)initWithBase64EncodedString:(NSString *)base64String options:(NSDataBase64DecodingOptions)options;
- (NSString *)base64EncodedStringWithOptions:(NSDataBase64EncodingOptions)options;
@end
@interface NSException (PearFoundationAdds)
@property (readonly, copy) NSArray<NSString *> *callStackSymbols;
@property (readonly, copy) NSArray<NSNumber *> *callStackReturnAddresses;
@end
@interface NSTask (PearFoundationAdds)
@property (copy) NSURL *executableURL;
@property (copy) NSURL *currentDirectoryURL;
- (BOOL)launchAndReturnError:(NSError **)error;
@end
@interface NSUUID : NSObject <NSCopying, NSSecureCoding>
+ (instancetype)UUID;
- (instancetype)init;
- (instancetype)initWithUUIDString:(NSString *)string;
- (instancetype)initWithUUIDBytes:(const unsigned char[16])bytes;
- (void)getUUIDBytes:(unsigned char[16])uuid;
@property (readonly, copy) NSString *UUIDString;
@end
typedef struct { NSInteger majorVersion; NSInteger minorVersion; NSInteger patchVersion; } NSOperatingSystemVersion;
@interface NSProcessInfo (PearFoundationAdds)
@property (readonly) NSOperatingSystemVersion operatingSystemVersion;
- (BOOL)isOperatingSystemAtLeastVersion:(NSOperatingSystemVersion)version;
@end
@interface NSUserDefaults (PearFoundationAdds)
- (instancetype)initWithSuiteName:(NSString *)suitename;
@end
@interface NSPredicate (PearFoundationAdds)
+ (NSPredicate *)predicateWithBlock:(BOOL (^)(id evaluatedObject, NSDictionary<NSString *, id> *bindings))block;
@end

/* ---- files and URLs ---- */
enum { NSDesktopDirectory = 12 };
typedef NS_OPTIONS(NSUInteger, NSDirectoryEnumerationOptions) { NSDirectoryEnumerationSkipsSubdirectoryDescendants = 1UL << 0, NSDirectoryEnumerationSkipsPackageDescendants = 1UL << 1, NSDirectoryEnumerationSkipsHiddenFiles = 1UL << 2 };
typedef NSString *NSURLResourceKey;
extern NSURLResourceKey const NSURLContentTypeKey, NSURLIsDirectoryKey, NSURLNameKey, NSURLFileSizeKey, NSURLContentModificationDateKey, NSURLCreationDateKey, NSURLLocalizedNameKey, NSURLIsPackageKey, NSURLTypeIdentifierKey;
@interface NSFileManager (PearFoundationAdds)
- (BOOL)trashItemAtURL:(NSURL *)url resultingItemURL:(NSURL **)outResultingURL error:(NSError **)error;
@end
@interface NSBundle (PearFoundationAdds)
+ (instancetype)bundleWithURL:(NSURL *)url;
@end

/* ---- regular expressions ---- */
typedef NS_OPTIONS(NSUInteger, NSRegularExpressionOptions) { NSRegularExpressionCaseInsensitive = 1UL << 0, NSRegularExpressionAllowCommentsAndWhitespace = 1UL << 1, NSRegularExpressionIgnoreMetacharacters = 1UL << 2,
	NSRegularExpressionDotMatchesLineSeparators = 1UL << 3, NSRegularExpressionAnchorsMatchLines = 1UL << 4, NSRegularExpressionUseUnixLineSeparators = 1UL << 5, NSRegularExpressionUseUnicodeWordBoundaries = 1UL << 6 };
typedef NS_OPTIONS(NSUInteger, NSMatchingOptions) { NSMatchingReportProgress = 1UL << 0, NSMatchingReportCompletion = 1UL << 1, NSMatchingAnchored = 1UL << 2, NSMatchingWithTransparentBounds = 1UL << 3, NSMatchingWithoutAnchoringBounds = 1UL << 4 };
typedef NS_OPTIONS(NSUInteger, NSMatchingFlags) { NSMatchingProgress = 1UL << 0, NSMatchingCompleted = 1UL << 1, NSMatchingHitEnd = 1UL << 2, NSMatchingRequiredEnd = 1UL << 3, NSMatchingInternalError = 1UL << 4 };
@interface NSRegularExpression : NSObject <NSCopying, NSSecureCoding>
+ (NSRegularExpression *)regularExpressionWithPattern:(NSString *)pattern options:(NSRegularExpressionOptions)options error:(NSError **)error;
- (instancetype)initWithPattern:(NSString *)pattern options:(NSRegularExpressionOptions)options error:(NSError **)error;
@property (readonly, copy) NSString *pattern;
@property (readonly) NSRegularExpressionOptions options;
@property (readonly) NSUInteger numberOfCaptureGroups;
- (void)enumerateMatchesInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range usingBlock:(void (^)(NSTextCheckingResult *result, NSMatchingFlags flags, BOOL *stop))block;
- (NSArray<NSTextCheckingResult *> *)matchesInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range;
- (NSUInteger)numberOfMatchesInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range;
- (NSTextCheckingResult *)firstMatchInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range;
- (NSRange)rangeOfFirstMatchInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range;
- (NSString *)stringByReplacingMatchesInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range withTemplate:(NSString *)templ;
- (NSUInteger)replaceMatchesInString:(NSMutableString *)string options:(NSMatchingOptions)options range:(NSRange)range withTemplate:(NSString *)templ;
+ (NSString *)escapedPatternForString:(NSString *)string;
@end

/* ---- formatters ---- */
typedef NS_ENUM(NSInteger, NSByteCountFormatterCountStyle) { NSByteCountFormatterCountStyleFile = 0, NSByteCountFormatterCountStyleMemory = 1, NSByteCountFormatterCountStyleDecimal = 2, NSByteCountFormatterCountStyleBinary = 3 };
@interface NSByteCountFormatter : NSFormatter
+ (NSString *)stringFromByteCount:(long long)byteCount countStyle:(NSByteCountFormatterCountStyle)countStyle;
- (NSString *)stringFromByteCount:(long long)byteCount;
@property NSByteCountFormatterCountStyle countStyle;
@property BOOL allowsNonnumericFormatting;
@property BOOL includesUnit;
@property BOOL includesCount;
@property BOOL zeroPadsFractionDigits;
@end

/* ---- ordered sets ---- */
@interface NSOrderedSet<__covariant ObjectType> : NSObject <NSCopying, NSMutableCopying, NSSecureCoding, NSFastEnumeration>
+ (instancetype)orderedSetWithArray:(NSArray<ObjectType> *)array;
+ (instancetype)orderedSetWithObject:(ObjectType)object;
+ (instancetype)orderedSet;
- (instancetype)initWithArray:(NSArray<ObjectType> *)array;
@property (readonly) NSUInteger count;
@property (readonly, copy) NSArray<ObjectType> *array;
@property (readonly, copy) NSSet<ObjectType> *set;
@property (readonly) ObjectType firstObject;
@property (readonly) ObjectType lastObject;
- (ObjectType)objectAtIndex:(NSUInteger)idx;
- (ObjectType)objectAtIndexedSubscript:(NSUInteger)idx;
- (NSUInteger)indexOfObject:(ObjectType)object;
- (BOOL)containsObject:(ObjectType)object;
- (BOOL)isEqualToOrderedSet:(NSOrderedSet<ObjectType> *)other;
- (NSEnumerator<ObjectType> *)objectEnumerator;
@end
@interface NSMutableOrderedSet<ObjectType> : NSOrderedSet<ObjectType>
+ (instancetype)orderedSet;
+ (instancetype)orderedSetWithArray:(NSArray<ObjectType> *)array;
- (void)addObject:(ObjectType)object;
- (void)addObjectsFromArray:(NSArray<ObjectType> *)array;
- (void)insertObject:(ObjectType)object atIndex:(NSUInteger)idx;
- (void)removeObject:(ObjectType)object;
- (void)removeObjectAtIndex:(NSUInteger)idx;
- (void)removeAllObjects;
- (void)replaceObjectAtIndex:(NSUInteger)idx withObject:(ObjectType)object;
- (void)exchangeObjectAtIndex:(NSUInteger)idx1 withObjectAtIndex:(NSUInteger)idx2;
- (void)moveObjectsAtIndexes:(NSIndexSet *)indexes toIndex:(NSUInteger)idx;
- (void)setObject:(ObjectType)obj atIndexedSubscript:(NSUInteger)idx;
@end

/* ---- attributed strings and documents ---- */
typedef NS_ENUM(NSInteger, NSUnderlineStyle) { NSUnderlineStyleNone = 0x00, NSUnderlineStyleSingle = 0x01, NSUnderlineStyleThick = 0x02, NSUnderlineStyleDouble = 0x09 };
enum { NSUnderlineStylePatternSolid = 0x0000, NSUnderlineStylePatternDot = 0x0100, NSUnderlineStylePatternDash = 0x0200, NSUnderlineStyleByWord = 0x8000 };
typedef NSString *NSAttributedStringDocumentType;
typedef NSString *NSAttributedStringDocumentReadingOptionKey;
typedef NSString *NSAttributedStringDocumentAttributeKey;
extern NSAttributedStringDocumentType const NSWebArchiveTextDocumentType, NSOpenDocumentTextDocumentType, NSDocFormatTextDocumentType, NSOfficeOpenXMLTextDocumentType, NSWordMLTextDocumentType;
@interface NSAttributedString (PearFoundationAdds)
- (instancetype)initWithURL:(NSURL *)url options:(NSDictionary<NSAttributedStringDocumentReadingOptionKey, id> *)options documentAttributes:(NSDictionary<NSAttributedStringDocumentAttributeKey, id> **)dict error:(NSError **)error;
- (instancetype)initWithData:(NSData *)data options:(NSDictionary<NSAttributedStringDocumentReadingOptionKey, id> *)options documentAttributes:(NSDictionary<NSAttributedStringDocumentAttributeKey, id> **)dict error:(NSError **)error;
@end

/* ---- AppleScript ---- */
@class NSAppleEventDescriptor;
extern NSString *const NSAppleScriptErrorMessage, *const NSAppleScriptErrorNumber, *const NSAppleScriptErrorBriefMessage;
@interface NSAppleScript : NSObject <NSCopying>
- (instancetype)initWithContentsOfURL:(NSURL *)url error:(NSDictionary<NSString *, id> **)errorInfo;
- (instancetype)initWithSource:(NSString *)source;
@property (readonly, copy) NSString *source;
@property (readonly, getter=isCompiled) BOOL compiled;
- (BOOL)compileAndReturnError:(NSDictionary<NSString *, id> **)errorInfo;
- (NSAppleEventDescriptor *)executeAndReturnError:(NSDictionary<NSString *, id> **)errorInfo;
@end
@interface NSAppleEventDescriptor : NSObject <NSCopying, NSSecureCoding>
+ (NSAppleEventDescriptor *)nullDescriptor;
+ (NSAppleEventDescriptor *)descriptorWithString:(NSString *)string;
+ (NSAppleEventDescriptor *)descriptorWithBoolean:(Boolean)boolean;
+ (NSAppleEventDescriptor *)descriptorWithInt32:(SInt32)signedInt;
@property (readonly) NSInteger numberOfItems;
@property (readonly) Boolean booleanValue;
@property (readonly) SInt32 int32Value;
@property (readonly, copy) NSString *stringValue;
- (NSAppleEventDescriptor *)descriptorAtIndex:(NSInteger)index;
@end

/* ---- URLs, strings, files, formatters, collections (the long tail) ---- */
@interface NSString (PearFoundationURLAdds)
- (NSString *)stringByAddingPercentEncodingWithAllowedCharacters:(NSCharacterSet *)allowedCharacters;
@property (readonly, copy) NSString *stringByRemovingPercentEncoding;
@end
@interface NSURL (PearFoundationAdds)
+ (instancetype)fileURLWithPath:(NSString *)path isDirectory:(BOOL)isDir;
@end
@interface NSURLQueryItem : NSObject <NSCopying, NSSecureCoding>
+ (instancetype)queryItemWithName:(NSString *)name value:(NSString *)value;
- (instancetype)initWithName:(NSString *)name value:(NSString *)value;
@property (readonly, copy) NSString *name;
@property (readonly, copy) NSString *value;
@end
@interface NSURLComponents : NSObject <NSCopying>
+ (instancetype)componentsWithString:(NSString *)URLString;
+ (instancetype)componentsWithURL:(NSURL *)url resolvingAgainstBaseURL:(BOOL)resolve;
- (instancetype)init;
@property (copy) NSString *scheme;
@property (copy) NSString *user;
@property (copy) NSString *password;
@property (copy) NSString *host;
@property (copy) NSNumber *port;
@property (copy) NSString *path;
@property (copy) NSString *query;
@property (copy) NSString *fragment;
@property (copy) NSArray<NSURLQueryItem *> *queryItems;
@property (readonly, copy) NSURL *URL;
@property (readonly, copy) NSString *string;
@end
@interface NSFileManager (PearFoundationURLAdds)
- (NSArray<NSURL *> *)URLsForDirectory:(NSSearchPathDirectory)directory inDomains:(NSSearchPathDomainMask)domainMask;
- (NSArray<NSURL *> *)contentsOfDirectoryAtURL:(NSURL *)url includingPropertiesForKeys:(NSArray<NSURLResourceKey> *)keys options:(NSDirectoryEnumerationOptions)mask error:(NSError **)error;
@end
@interface NSHost (PearFoundationAdds)
@property (readonly, copy) NSString *localizedName;
@end
@interface NSNumberFormatter (PearFoundationAdds)
+ (NSString *)localizedStringFromNumber:(NSNumber *)num numberStyle:(NSNumberFormatterStyle)nstyle;
@end
@interface NSFileHandle (PearFoundationAdds)
@property (copy) void (^readabilityHandler)(NSFileHandle *);
@property (copy) void (^writeabilityHandler)(NSFileHandle *);
@end
@interface NSMutableData (PearFoundationAdds)
@end
@interface NSData (PearFoundationRangeAdds)
- (NSRange)rangeOfData:(NSData *)dataToFind options:(NSUInteger)mask range:(NSRange)searchRange;
@end
@interface NSIndexSet (PearFoundationAdds)
- (void)enumerateIndexesUsingBlock:(void (^)(NSUInteger idx, BOOL *stop))block;
@end
@interface NSOrderedSet (PearFoundationAdds)
+ (instancetype)orderedSetWithObjects:(id)firstObj, ...;
@end
@interface NSScanner (PearFoundationAdds)
@property (getter=isAtEnd, readonly) BOOL atEnd;
@end
@interface NSDateFormatter (PearFoundationStyleAdds)
@property NSDateFormatterStyle dateStyle;
@property NSDateFormatterStyle timeStyle;
@end

@interface NSTimer (PearFoundationAdds)
+ (NSTimer *)timerWithTimeInterval:(NSTimeInterval)interval repeats:(BOOL)repeats block:(void (^)(NSTimer *timer))block;
@end
@interface NSString (PearFoundationCompareAdds)
- (NSComparisonResult)localizedStandardCompare:(NSString *)string;
@end
@interface NSTextCheckingResult (PearFoundationAdds)
- (NSRange)rangeAtIndex:(NSUInteger)idx;
@end
enum { NSURLRequestReloadIgnoringLocalCacheData = 1 };

/* ---- URL sessions ---- */
@class NSURLSessionConfiguration, NSURLSessionTask, NSURLSessionDataTask;
@interface NSURLSessionTask : NSObject <NSCopying>
@property (readonly) NSUInteger taskIdentifier;
@property (readonly, copy) NSURLRequest *originalRequest;
@property (readonly, copy) NSURLResponse *response;
@property (readonly, copy) NSError *error;
- (void)resume;
- (void)suspend;
- (void)cancel;
@end
@interface NSURLSessionDataTask : NSURLSessionTask
@end
@interface NSURLSession : NSObject
@property (class, readonly, strong) NSURLSession *sharedSession;
+ (NSURLSession *)sessionWithConfiguration:(NSURLSessionConfiguration *)configuration;
- (NSURLSessionDataTask *)dataTaskWithRequest:(NSURLRequest *)request completionHandler:(void (^)(NSData *data, NSURLResponse *response, NSError *error))completionHandler;
- (NSURLSessionDataTask *)dataTaskWithURL:(NSURL *)url completionHandler:(void (^)(NSData *data, NSURLResponse *response, NSError *error))completionHandler;
- (void)invalidateAndCancel;
@end

@interface NSProcessInfo (PearFoundationUptimeAdds)
@property (readonly) NSTimeInterval systemUptime;
@end

/* ---- uniform type identifiers (the constants UniformTypeIdentifiers exports) ---- */
@class UTType;
extern UTType *const UTTypeItem, *const UTTypeContent, *const UTTypeData, *const UTTypeDirectory, *const UTTypeFolder, *const UTTypeApplicationBundle, *const UTTypeApplication, *const UTTypeArchive,
	*const UTTypeImage, *const UTTypeMovie, *const UTTypeAudio, *const UTTypeVideo, *const UTTypeText, *const UTTypePlainText, *const UTTypeUTF8PlainText, *const UTTypeRTF, *const UTTypeRTFD, *const UTTypeHTML,
	*const UTTypeJSON, *const UTTypeXML, *const UTTypePDF, *const UTTypePNG, *const UTTypeJPEG, *const UTTypeGIF, *const UTTypeTIFF, *const UTTypeURL, *const UTTypeFileURL, *const UTTypeSourceCode,
	*const UTTypeAudiovisualContent, *const UTTypeMPEG4Audio, *const UTTypeQuickTimeMovie, *const UTTypeMPEG4Movie, *const UTTypeMP3, *const UTTypeWAV, *const UTTypeUnixExecutable, *const UTTypeDiskImage, *const UTTypeZIP;

@interface NSCache<KeyType, ObjectType> : NSObject
@property (copy) NSString *name;
@property NSUInteger totalCostLimit;
@property NSUInteger countLimit;
@property BOOL evictsObjectsWithDiscardedContent;
- (ObjectType)objectForKey:(KeyType)key;
- (void)setObject:(ObjectType)obj forKey:(KeyType)key;
- (void)setObject:(ObjectType)obj forKey:(KeyType)key cost:(NSUInteger)g;
- (void)removeObjectForKey:(KeyType)key;
- (void)removeAllObjects;
@end
@interface NSURL (PearFoundationPathAdds)
@property (readonly) const char *fileSystemRepresentation;
@end
@class NSFileWrapper;
@interface NSFileWrapper (PearFoundationAdds)
- (instancetype)initRegularFileWithContents:(NSData *)contents;
@end
@interface NSAttributedString (PearFoundationDocumentAdds)
- (NSData *)dataFromRange:(NSRange)range documentAttributes:(NSDictionary<NSAttributedStringDocumentAttributeKey, id> *)dict error:(NSError **)error;
- (NSFileWrapper *)fileWrapperFromRange:(NSRange)range documentAttributes:(NSDictionary<NSAttributedStringDocumentAttributeKey, id> *)dict error:(NSError **)error;
- (NSData *)RTFFromRange:(NSRange)range documentAttributes:(NSDictionary<NSAttributedStringDocumentAttributeKey, id> *)dict;
- (NSFileWrapper *)RTFDFileWrapperFromRange:(NSRange)range documentAttributes:(NSDictionary<NSAttributedStringDocumentAttributeKey, id> *)dict;
- (instancetype)initWithPath:(NSString *)path documentAttributes:(NSDictionary<NSAttributedStringDocumentAttributeKey, id> **)dict;
- (instancetype)initWithRTFDFileWrapper:(NSFileWrapper *)wrapper documentAttributes:(NSDictionary<NSAttributedStringDocumentAttributeKey, id> **)dict;
- (void)enumerateAttribute:(NSAttributedStringKey)attrName inRange:(NSRange)enumerationRange options:(NSUInteger)opts usingBlock:(void (^)(id value, NSRange range, BOOL *stop))block;
@end
@interface NSKeyedUnarchiver (PearFoundationAdds)
+ (id)unarchivedObjectOfClass:(Class)cls fromData:(NSData *)data error:(NSError **)error;
@end

/* NSRect, NSPoint and NSSize are the CoreGraphics structs: Apple's conversions are the identity */
static inline NSRect NSRectFromCGRect(CGRect cgrect) { return cgrect; }
static inline NSPoint NSPointFromCGPoint(CGPoint cgpoint) { return cgpoint; }
static inline NSSize NSSizeFromCGSize(CGSize cgsize) { return cgsize; }

typedef NSString *NSErrorDomain;
typedef NSString *NSNotificationName;

typedef NS_ENUM(NSInteger, NSURLSessionAuthChallengeDisposition) { NSURLSessionAuthChallengeUseCredential = 0, NSURLSessionAuthChallengePerformDefaultHandling = 1, NSURLSessionAuthChallengeCancelAuthenticationChallenge = 2, NSURLSessionAuthChallengeRejectProtectionSpace = 3 };

/* Network.framework type that WKWebsiteDataStore.h names (an opaque object; the header only passes it) */
@protocol OS_nw_proxy_config <NSObject>
@end
typedef NSObject<OS_nw_proxy_config> *nw_proxy_config_t;
@interface NSObject (PearFoundationKVOAdds)
- (void)removeObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath context:(void *)context;
@end
enum { NSURLErrorUnknown = -1, NSURLErrorCancelled = -999, NSURLErrorBadURL = -1000, NSURLErrorTimedOut = -1001, NSURLErrorUnsupportedURL = -1002, NSURLErrorCannotFindHost = -1003,
	NSURLErrorCannotConnectToHost = -1004, NSURLErrorNetworkConnectionLost = -1005, NSURLErrorNotConnectedToInternet = -1009 };
extern NSString *const NSURLErrorFailingURLErrorKey, *const NSURLErrorFailingURLStringErrorKey, *const NSURLErrorDomain;
@interface NSCoder (PearFoundationSecureAdds)
- (id)decodeObjectOfClass:(Class)aClass forKey:(NSString *)key;
- (id)decodeObjectOfClasses:(NSSet<Class> *)classes forKey:(NSString *)key;
@end
@interface NSKeyedUnarchiver (PearFoundationSetAdds)
+ (id)unarchivedObjectOfClasses:(NSSet<Class> *)classes fromData:(NSData *)data error:(NSError **)error;
@end
@interface NSAppleEventManager : NSObject
+ (NSAppleEventManager *)sharedAppleEventManager;
- (void)setEventHandler:(id)handler andSelector:(SEL)handleEventSelector forEventClass:(uint32_t)eventClass andEventID:(uint32_t)eventID;
- (void)removeEventHandlerForEventClass:(uint32_t)eventClass andEventID:(uint32_t)eventID;
@property (readonly, retain) NSAppleEventDescriptor *currentAppleEvent;
@end

/* Apple Event constants (AEDataModel.h / AERegistry.h) */
#ifndef kInternetEventClass
enum { kInternetEventClass = 'GURL', kAEGetURL = 'GURL', kCoreEventClass = 'aevt', kAEOpenApplication = 'oapp', kAEOpenDocuments = 'odoc', kAEQuitApplication = 'quit', keyDirectObject = '----' };
#endif

NSDictionary *_NSDictionaryOfVariableBindings(NSString *commaSeparatedKeysString, id firstValue, ...);
#define NSDictionaryOfVariableBindings(...) _NSDictionaryOfVariableBindings(@#__VA_ARGS__, __VA_ARGS__, nil)

@interface NSAppleEventDescriptor (PearFoundationParams)
- (NSAppleEventDescriptor *)paramDescriptorForKeyword:(uint32_t)keyword;
@end
extern NSURLResourceKey const NSURLVolumeNameKey, NSURLVolumeTotalCapacityKey, NSURLVolumeAvailableCapacityKey, NSURLVolumeIsReadOnlyKey, NSURLVolumeLocalizedNameKey;
@interface NSURL (PearFoundationValues)
- (NSDictionary<NSURLResourceKey, id> *)resourceValuesForKeys:(NSArray<NSURLResourceKey> *)keys error:(NSError **)error;
@end
typedef NS_OPTIONS(NSUInteger, NSVolumeEnumerationOptions) { NSVolumeEnumerationSkipHiddenVolumes = 1UL << 1, NSVolumeEnumerationProduceFileReferenceURLs = 1UL << 2 };
@interface NSFileManager (PearFoundationVolumes)
- (NSArray<NSURL *> *)mountedVolumeURLsIncludingResourceValuesForKeys:(NSArray<NSURLResourceKey> *)propertyKeys options:(NSVolumeEnumerationOptions)options;
@end
@interface NSFileWrapper (PearFoundationURL)
- (instancetype)initWithURL:(NSURL *)url options:(NSUInteger)options error:(NSError **)outError;
@end

enum { NSNotificationSuspensionBehaviorDrop = 1, NSNotificationSuspensionBehaviorCoalesce = 2, NSNotificationSuspensionBehaviorHold = 3, NSNotificationSuspensionBehaviorDeliverImmediately = 4 };
