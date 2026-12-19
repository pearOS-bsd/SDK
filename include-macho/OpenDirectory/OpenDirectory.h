/* <OpenDirectory/OpenDirectory.h> for the Mach-O build: HAND-WRITTEN declarations of the public OpenDirectory (ODSession, ODNode, ODQuery, ODRecord) API that the applications of the apps repository use, written from the documented API (Apple's header is not
 * open).  The implementation is the Mac's framework that dyld loads at run time; every signature here must be the documented one.  Only what an application uses is declared. */
#import <Foundation/Foundation.h>
typedef NSString *ODRecordType;
typedef NSString *ODAttributeType;
typedef uint32_t ODMatchType;
enum { kODMatchAny = 0x0001, kODMatchEqualTo = 0x2001, kODMatchBeginsWith = 0x2002, kODMatchContains = 0x2003, kODMatchEndsWith = 0x2004, kODMatchInsensitiveEqualTo = 0x2101 };
extern NSString *const ODSessionProxyAddress, *const ODSessionProxyPort, *const ODSessionProxyUsername, *const ODSessionProxyPassword;
extern ODRecordType const kODRecordTypeUsers, kODRecordTypeGroups, kODRecordTypeComputers, kODRecordTypeComputerGroups, kODRecordTypeComputerLists, kODRecordTypeAliases, kODRecordTypeMounts,
	kODRecordTypePresetUsers, kODRecordTypePresetGroups, kODRecordTypePresetComputers, kODRecordTypePresetComputerGroups, kODRecordTypePresetComputerLists, kODRecordTypeConfig;
extern ODAttributeType const kODAttributeTypeStandardOnly, kODAttributeTypeNativeOnly, kODAttributeTypeAllAttributes, kODAttributeTypeRecordName, kODAttributeTypeSearchPath, kODAttributeTypeFullName, kODAttributeTypeUniqueID;
@class ODNode, ODRecord, ODQuery, ODSession;
@interface ODSession : NSObject
@property (class, readonly, strong) ODSession *defaultSession;
+ (instancetype)sessionWithOptions:(NSDictionary *)inOptions error:(NSError **)outError;
- (instancetype)initWithOptions:(NSDictionary *)inOptions error:(NSError **)outError;
@end
@interface ODNode : NSObject
+ (instancetype)nodeWithSession:(ODSession *)inSession name:(NSString *)inName error:(NSError **)outError;
@property (readonly, copy) NSString *nodeName;
- (NSArray<NSString *> *)subnodeNamesAndReturnError:(NSError **)error;
- (NSDictionary *)nodeDetailsForKeys:(NSArray *)inKeys error:(NSError **)outError;
- (ODRecord *)recordWithRecordType:(ODRecordType)inRecordType name:(NSString *)inRecordName attributes:(id)inAttributes error:(NSError **)outError;
@end
@interface ODRecord : NSObject
@property (readonly, copy) NSString *recordName;
@property (readonly, copy) ODRecordType recordType;
- (NSDictionary *)recordDetailsForAttributes:(NSArray *)inAttributes error:(NSError **)outError;
- (NSArray *)valuesForAttribute:(ODAttributeType)inAttribute error:(NSError **)outError;
@end
@interface ODQuery : NSObject
+ (instancetype)queryWithNode:(ODNode *)inNode forRecordTypes:(id)inRecordTypeOrList attribute:(ODAttributeType)inAttribute matchType:(ODMatchType)inMatchType queryValues:(id)inQueryValueOrList returnAttributes:(id)inReturnAttributeOrList maximumResults:(NSInteger)inMaximumResults error:(NSError **)outError;
- (NSArray *)resultsAllowingPartial:(BOOL)inAllowPartialResults error:(NSError **)outError;
@end
