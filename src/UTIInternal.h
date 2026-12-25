/* What UTI.m (the table, the C API, the public class) shares with UTIPrivate.m (the underscored members). */
#import <Foundation/Foundation.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

NSDictionary *UTIRecord(NSString *identifier);		/* the record of a declared type, any letter case */
NSArray<NSString *> *UTIDeclared(void);			/* every declared identifier, in the order of declaration */
NSString *UTIPreferred(NSString *tableClass, NSString *tag, NSString *conformsTo);	/* a dynamic identifier if none */
NSArray<NSString *> *UTITagged(NSString *tableClass, NSString *tag);	/* the declared types with this tag */
NSArray<NSString *> *UTIParents(NSString *identifier);
NSInteger UTIConstantIndex(NSString *identifier);

@interface UTType (PearInternal)
- (instancetype)_initWithIdentifier:(NSString *)identifier;
/* declared types in the table's spelling and dynamic identifiers; nil otherwise */
+ (instancetype)_typeWithKnownIdentifier:(NSString *)identifier;
/* what an exported or imported declaration that the system does not know gives: the identifier alone */
+ (instancetype)_placeholderWithIdentifier:(NSString *)identifier;
- (NSString *)_localizedDescriptionWithPreferredLocalizations:(NSArray *)localizations;
@end

#ifndef __APPLE__
@interface NSCoder (UTFail)	/* 10.11; asked for before it is sent */
- (void)failWithError:(NSError *)error;
@end
#endif

@interface _UTConstantType : UTType
@end
