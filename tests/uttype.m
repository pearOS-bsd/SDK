/* UTType on the same Mac, Apple's framework against ours (tests/uttype.sh runs this program twice and compares the two outputs):
 * lookups, the underscored members, coding and dynamic identifiers. Only what does not depend on the applications of the computer
 * is printed: no kind strings, no descendants of types. */
#import <Foundation/Foundation.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include <stdlib.h>

typedef struct { uint8_t type, pad[3]; union { struct { uint8_t r, g, b; } rgb; int32_t index; } value; } Colour;
@interface UTType (SPI)
+ (id)_typeWithDeviceModelCode:(NSString *)code enclosureColor:(Colour)color;
+ (id)_typeWithIdentifier:(NSString *)i allowUndeclared:(BOOL)a;
+ (id)_typeWithIdentifier:(NSString *)i constantIndex:(NSInteger)x error:(NSError **)e;
+ (id)_typeWithHFSTypeCode:(uint32_t)c conformingToType:(UTType *)s;
+ (id)_typeWithBluetoothProductID:(uint32_t)p vendorID:(uint16_t)v;
+ (id)_exportedTypeWithIdentifier:(NSString *)i bundle:(NSBundle *)b conformingToType:(UTType *)p;
+ (id)_importedTypeWithIdentifier:(NSString *)i bundle:(NSBundle *)b conformingToType:(UTType *)p;
+ (id)_typeOfItemAtFileURL:(NSURL *)u error:(NSError **)e;
+ (id)_typeOfPromiseAtFileURL:(NSURL *)u error:(NSError **)e;
+ (NSDictionary *)_typesWithIdentifiers:(NSSet *)s;
+ (void)_enumerateAllDeclaredTypesUsingBlock:(void (^)(id, BOOL *))block;
- (NSInteger)_constantIndex;
- (BOOL)_isCoreType;
- (BOOL)_isExported;
- (BOOL)_isImported;
- (BOOL)_isWildcard;
- (NSOrderedSet *)_parentTypes;
- (NSString *)_localizedDescriptionWithPreferredLocalizations:(NSArray *)l;
- (BOOL)_getPreferredHFSTypeCode:(uint32_t *)c;
- (NSUInteger)_getHFSTypeCodes:(uint32_t *)c count:(NSUInteger)n;
- (BOOL)_getEnclosureColor:(Colour *)c;
- (BOOL)_getPreferredEnclosureColor:(Colour *)c;
- (NSUInteger)_getEnclosureColors:(Colour *)c count:(NSUInteger)n;
@end

static const char *ID(id t) { return [[t identifier] UTF8String] ?: "-"; }
static const char *list(id c) { NSMutableArray *a = [NSMutableArray array]; for (UTType *t in c) [a addObject:t.identifier]; [a sortUsingSelector:@selector(compare:)]; return [a componentsJoinedByString:@","].UTF8String; }

static void show(UTType *t)
{
	printf("== %s decl %d dyn %d public %d description %s\n", ID(t), t.isDeclared, t.isDynamic, t.isPublicType, t.description.UTF8String);
	printf(" const %ld core %d exported %d imported %d wildcard %d\n", (long)t._constantIndex, t._isCoreType, t._isExported, t._isImported, t._isWildcard);
	printf(" parents %s supers %s\n", list(t._parentTypes), list(t.supertypes));
	printf(" ext %s mime %s de %s xx %s\n", t.preferredFilenameExtension.UTF8String ?: "-", t.preferredMIMEType.UTF8String ?: "-",
	    [t _localizedDescriptionWithPreferredLocalizations:@[ @"de" ]].UTF8String ?: "-", [t _localizedDescriptionWithPreferredLocalizations:@[ @"xx" ]].UTF8String ?: "-");
	uint32_t code = 0x3f3f3f3f;
	BOOL got = [t _getPreferredHFSTypeCode:&code];
	Colour c = { 0 };
	printf(" hfs %d %08x none %lu colour %d %d %lu\n", got, code, (unsigned long)[t _getHFSTypeCodes:&code count:0], [t _getEnclosureColor:&c], c.value.index,
	    (unsigned long)[t _getEnclosureColors:&c count:0]);
	NSData *d = [NSKeyedArchiver archivedDataWithRootObject:t requiringSecureCoding:YES error:NULL];
	NSDictionary *p = [NSPropertyListSerialization propertyListWithData:d options:0 format:NULL error:NULL];
	NSArray *objects = p[@"$objects"];
	printf(" archive keys %s index %s objects %lu class %s\n", [[[objects[1] allKeys] sortedArrayUsingSelector:@selector(compare:)] componentsJoinedByString:@","].UTF8String,
	    [objects[1][@"constantIndex"] description].UTF8String, (unsigned long)objects.count, [objects.lastObject[@"$classname"] UTF8String]);
	NSError *e = nil;
	UTType *back = [NSKeyedUnarchiver unarchivedObjectOfClass:[UTType class] fromData:d error:&e];
	printf(" unarchived %s %ld equal %d\n", ID(back), (long)e.code, [back isEqual:t]);
}

int main(void)
{
	@autoreleasepool {
		for (NSString *i in @[ @"public.png", @"public.data", @"public.item", @"public.folder", @"com.apple.application", @"public.html", @"com.apple.macbookpro-14-2021", @"com.adobe.photoshop-image" ])
			show([UTType typeWithIdentifier:i]);
		show([UTType typeWithFilenameExtension:@"qqqzz"]);
		show([UTType _exportedTypeWithIdentifier:@"com.example.exported" bundle:NSBundle.mainBundle conformingToType:UTTypeJSON]);
		NSArray *constants = @[ UTTypeItem, UTTypePNG, UTTypePDF, UTTypeZIP, UTTypeFolder, UTTypeSwiftSource ];
		for (UTType *t in constants) printf("constant %s %ld\n", ID(t), (long)t._constantIndex);

		for (NSArray *a in @[ @[ @"public.png", @0 ], @[ @"public.png", @99999 ], @[ @"com.example.nothing", @-1 ], @[ @"PUBLIC.PNG", @-1 ], @[ @"", @-1 ] ]) {
			NSError *e = nil;
			UTType *t = [UTType _typeWithIdentifier:a[0] constantIndex:[a[1] integerValue] error:&e];
			printf("decode %s %s -> %s %s %ld %s\n", [a[0] UTF8String], [a[1] description].UTF8String, ID(t), e.domain.UTF8String ?: "-", (long)e.code, [e.userInfo[@"UTIdentifier"] UTF8String] ?: "-");
		}
		for (NSString *s in @[ @"public.png", @"PUBLIC.PNG", @"com.example.nothing", @"dyn.zzz", @"not a uti" ])
			printf("allow %s -> %s / %s\n", s.UTF8String, ID([UTType _typeWithIdentifier:s allowUndeclared:NO]), ID([UTType _typeWithIdentifier:s allowUndeclared:YES]));

		NSFileManager *fm = NSFileManager.defaultManager;
		NSString *dir = [NSTemporaryDirectory() stringByAppendingPathComponent:@"pear-uttype"];
		[fm removeItemAtPath:dir error:NULL];
		for (NSString *d in @[ @"dir.png", @"A.app", @"plain" ])
			[fm createDirectoryAtPath:[dir stringByAppendingPathComponent:d] withIntermediateDirectories:YES attributes:nil error:NULL];
		for (NSString *f in @[ @"a.txt", @"noext", @"u.qqqzz", @"exe" ])
			[@"x" writeToFile:[dir stringByAppendingPathComponent:f] atomically:NO encoding:NSUTF8StringEncoding error:NULL];
		[fm setAttributes:@{ NSFilePosixPermissions : @0755 } ofItemAtPath:[dir stringByAppendingPathComponent:@"exe"] error:NULL];
		[fm createSymbolicLinkAtPath:[dir stringByAppendingPathComponent:@"link"] withDestinationPath:@"a.txt" error:NULL];
		for (NSString *f in @[ @"a.txt", @"noext", @"u.qqqzz", @"exe", @"link", @"dir.png", @"A.app", @"plain", @"missing.txt", @"/", @"/dev/null" ]) {
			NSURL *u = [NSURL fileURLWithPath:[f hasPrefix:@"/"] ? f : [dir stringByAppendingPathComponent:f]];
			NSError *e = nil, *pe = nil;
			UTType *t = [UTType _typeOfItemAtFileURL:u error:&e], *p = [UTType _typeOfPromiseAtFileURL:u error:&pe];
			printf("item %s -> %s %s %ld promise %s %ld\n", f.UTF8String, ID(t), e.domain.UTF8String ?: "-", (long)e.code, ID(p), (long)pe.code);
		}

		for (NSNumber *c in @[ @0x50444620, @0x54455854, @0x666f6c64, @0x41505041, @0, @0x7a7a7a7a ])
			for (UTType *s in @[ UTTypeData, UTTypeItem, UTTypeImage ])
				printf("hfs %08x %s -> %s\n", c.unsignedIntValue, ID(s), ID([UTType _typeWithHFSTypeCode:c.unsignedIntValue conformingToType:s]));
		printf("bluetooth %s %s\n", ID([UTType _typeWithBluetoothProductID:0x200e vendorID:0x4c]), ID([UTType _typeWithBluetoothProductID:1 vendorID:1]));
		for (NSNumber *index in @[ @1, @2, @4, @99 ]) {
			Colour c = { 1, { 0 }, { .index = index.intValue } };
			UTType *t = [UTType _typeWithDeviceModelCode:@"MacBookPro18,3" enclosureColor:c];
			Colour own = { 0 };
			printf("device %d -> %s colour %d %d %d\n", index.intValue, ID(t), [t _getPreferredEnclosureColor:&own], own.type, own.value.index);
		}
		for (NSString *s in @[ @"com.example.exported", @"public.png", @"Public.PNG" ]) {
			UTType *a = [UTType _exportedTypeWithIdentifier:s bundle:NSBundle.mainBundle conformingToType:nil], *b = [UTType _importedTypeWithIdentifier:s bundle:NSBundle.mainBundle conformingToType:UTTypeData];
			UTType *c = [UTType exportedTypeWithIdentifier:s], *d = [UTType importedTypeWithIdentifier:s conformingToType:UTTypeData];
			printf("declare %s -> %s %s %s %s decl %d parents %s\n", s.UTF8String, ID(a), ID(b), ID(c), ID(d), a.isDeclared, list(b._parentTypes));
		}
		NSDictionary *m = [UTType _typesWithIdentifiers:[NSSet setWithArray:@[ @"public.png", @"PUBLIC.JPEG", @"no.such" ]]];
		for (NSString *k in [m.allKeys sortedArrayUsingSelector:@selector(compare:)]) printf("many %s=%s\n", k.UTF8String, ID(m[k]));
		__block int seen = 0;
		[UTType _enumerateAllDeclaredTypesUsingBlock:^(id t, BOOL *stop) { *stop = ++seen == 5; }];
		printf("enumerated %d\n", seen);

		NSURL *base = [NSURL fileURLWithPath:@"/tmp/x"];
		for (NSString *n in @[ @"a", @"a.png", @"a.jpg", @"a.jpeg" ])
			printf("append %s -> %s | %s | %s\n", n.UTF8String, [[base URLByAppendingPathComponent:n conformingToType:UTTypeJPEG].path UTF8String],
			    [[base URLByAppendingPathComponent:n].path stringByAppendingPathExtensionForType:UTTypeImage].UTF8String,
			    [[[base URLByAppendingPathComponent:n] URLByAppendingPathExtensionForType:UTTypePNG].path UTF8String]);

		/* dynamic identifiers and tag lookups over random tags */
		const char *alphabet = "abcdefghijklmnopqrstuvwxyz0123456789-_+PZ";
		NSArray *supers = @[ UTTypeData, UTTypeDirectory, UTTypeImage, UTTypeItem, UTTypePackage, UTTypeApplicationBundle, UTTypePlainText ];
		srandom(7);
		for (int n = 0; n < 1500; n++) {
			char tag[16];
			int len = 1 + (int)(random() % 10);
			for (int i = 0; i < len; i++) tag[i] = alphabet[random() % strlen(alphabet)];
			tag[len] = 0;
			if (n % 6 == 0 && len > 2) tag[len / 2] = '/';
			UTType *s = supers[random() % supers.count];
			NSString *cls = n % 3 == 0 ? @"public.mime-type" : n % 3 == 1 ? @"public.filename-extension" : @"com.apple.ostype";
			UTType *t = [UTType typeWithTag:@(tag) tagClass:cls conformingToType:s];
			printf("tag %s %s %s -> %s [%s]\n", tag, cls.UTF8String, ID(s), ID(t), [[t.tags[cls] firstObject] UTF8String] ?: "-");
		}
	}
	return 0;
}
