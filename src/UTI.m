/* Uniform type identifiers: the C API of CoreServices (UTType.h) and the class UTType of UniformTypeIdentifiers, over the table of the reference Mac (launchservices/uti_table.json: 2407 types with their
 * conformances, tags and flags, tools/ut_dump.py, tools/ut_build.py). Rules were fitted on the real system with tools/utprobe: the preferred identifier of a tag is the first active declaration (four
 * exceptions are listed in the table); tags without a declaration (or not conforming to the requested type) give a dynamic identifier "dyn.<base 32>" built bit for bit as the system builds it.
 * The class follows -[UTType] of UniformTypeIdentifiers.framework 26.7.2 (coding disassembled, the rest observed); the underscored members are in UTIPrivate.m. */
#import <Foundation/Foundation.h>
#ifndef __APPLE__
#import <CoreServices/CoreServices.h>
#else	/* the Mach-O framework: only the C declarations, CoreServices' headers bring Apple's UTType with them */
#import <CoreFoundation/CoreFoundation.h>
Boolean UTTypeConformsTo(CFStringRef uti, CFStringRef to);
#define kUTTagClassFilenameExtension CFSTR("public.filename-extension")
#define kUTTagClassMIMEType CFSTR("public.mime-type")
#endif
#import "UTIInternal.h"
#import "UTIConstants.h"
#pragma clang diagnostic ignored "-Wdeprecated-declarations"

NSString *const UTTagClassFilenameExtension = @"public.filename-extension";
NSString *const UTTagClassMIMEType = @"public.mime-type";
static NSString *const kTableClasses[][2] = { { @"ext", @"public.filename-extension" }, { @"mime", @"public.mime-type" }, { @"ostype", @"com.apple.ostype" }, { @"pboard", @"com.apple.nspboard-type" },
	{ @"model", @"com.apple.device-model-code" }, { @"bt", @"public.bluetooth-vendor-product-id" } };
static NSArray *gOrder;                      /* identifiers in declaration order */

static NSDictionary *gTypes;                 /* identifier (as declared) -> record */
static NSDictionary *gLower;                 /* lowercased identifier -> identifier as declared */
static NSDictionary *gTags;                  /* "ext:txt" -> [identifiers] in declaration order */
static NSDictionary *gPrefer, *gCodes;

/* only ASCII letters change case (the system compares tags that way) */
static NSString *Low(NSString *s) { NSData *d = [s dataUsingEncoding: NSUTF8StringEncoding]; NSMutableData *m = [d mutableCopy]; unsigned char *p = [m mutableBytes]; for (NSUInteger i = 0; i < [m length]; i++) if (p[i] >= 'A' && p[i] <= 'Z') p[i] += 32; return [[NSString alloc] initWithData: m encoding: NSUTF8StringEncoding] ?: s; }
static NSString *TableClass(NSString *cls) { for (int i = 0; i < 6; i++) if ([cls isEqual: kTableClasses[i][1]]) return kTableClasses[i][0]; return nil; }
static NSString *TagKey(NSString *tc, NSString *tag) { return [NSString stringWithFormat: @"%@:%@", tc, [tc isEqual: @"ostype"] ? tag : Low(tag)]; }
static void Load(void)
{
	static dispatch_once_t once; dispatch_once(&once, ^{
		const char *e = getenv("WSBSD_UTI_TABLE"); NSString *path = e ? @(e) : @"/System/Library/CoreServices/CoreTypes.bundle/Contents/Resources/uti_table.json";
		NSData *d = [NSData dataWithContentsOfFile: path]; NSDictionary *t = d ? [NSJSONSerialization JSONObjectWithData: d options: 0 error: NULL] : nil;
		NSMutableDictionary *types = [NSMutableDictionary dictionary], *lower = [NSMutableDictionary dictionary], *tags = [NSMutableDictionary dictionary];
		for (NSDictionary *r in t[@"types"]) {
			types[r[@"uti"]] = r; lower[[r[@"uti"] lowercaseString]] = r[@"uti"];
			for (int c = 0; c < 6; c++) for (NSString *v in r[@"tags"][kTableClasses[c][0]]) { NSString *key = TagKey(kTableClasses[c][0], v); NSMutableArray *a = tags[key]; if (!a) a = tags[key] = [NSMutableArray array]; [a addObject: r[@"uti"]]; }
		}
		gOrder = [t[@"types"] valueForKey: @"uti"] ?: @[];
		gTypes = types; gLower = lower; gTags = tags; gPrefer = t[@"prefer"] ?: @{}; gCodes = t[@"dyn_codes"] ?: @{};
	});
}

/* ---- dynamic identifiers: a bit stream of 8 bit elements, written in the 32 symbols "abcdefghkmnpqrstuvwxyz0123456789" ---- */
static const char kSym[] = "abcdefghkmnpqrstuvwxyz0123456789";
static NSString *kConfHeader = @"001111110011000000111101";   /* then the UTF-8 bytes of the identifier and ":" */
static NSString *CharBits(NSString *s) { NSMutableString *b = [NSMutableString string]; NSData *u = [s dataUsingEncoding: NSUTF8StringEncoding]; const unsigned char *p = [u bytes]; for (NSUInteger i = 0; i < [u length]; i++) for (int k = 7; k >= 0; k--) [b appendString: (p[i] >> k) & 1 ? @"1" : @"0"]; return b; }
static NSString *TagHeader(NSString *tableClass) { return [tableClass isEqual: @"mime"] ? @"0011001100111101" : [tableClass isEqual: @"ostype"] ? @"0011001000111101" : [tableClass isEqual: @"pboard"] ? @"0011010000111101" : @"0011000100111101"; }
static NSString *Symbols(NSString *bits)
{
	NSMutableString *b = [bits mutableCopy]; while ([b length] % 5) [b appendString: @"0"];	/* every byte stays whole */
	NSMutableString *out = [NSMutableString string]; for (NSUInteger i = 0; i < [b length]; i += 5) { int v = 0; for (int k = 0; k < 5; k++) v = v * 2 + ([b characterAtIndex: i + k] == '1'); [out appendFormat: @"%c", kSym[v]]; } return out;
}
static NSString *DynamicIdentifier(NSString *tableClass, NSString *tag, NSString *conformsTo)
{
	NSMutableString *bits = [NSMutableString stringWithString: @"00000"];
	if ([conformsTo length]) { NSString *known = gCodes[conformsTo] ?: gCodes[gLower[[conformsTo lowercaseString]] ?: @""]; if (known) [bits appendString: known]; else { [bits appendString: kConfHeader]; [bits appendString: CharBits(conformsTo)]; [bits appendString: @"00111010"]; } }
	[bits appendString: TagHeader(tableClass)]; [bits appendString: CharBits([tableClass isEqual: @"ostype"] ? tag : Low(tag))];
	return [@"dyn." stringByAppendingString: Symbols(bits)];
}
/* the conformance element and the tag of a dynamic identifier, or nil */
static BOOL DecodeDynamic(NSString *u, NSString **conf, NSString **cls, NSString **tag)
{
	if (![u hasPrefix: @"dyn."]) return NO; NSMutableString *bits = [NSMutableString string];
	for (NSUInteger i = 4; i < [u length]; i++) { const char *p = strchr(kSym, [u characterAtIndex: i]); if (!p || !*p) return NO; int v = (int)(p - kSym); for (int k = 4; k >= 0; k--) [bits appendString: (v >> k) & 1 ? @"1" : @"0"]; }
	if ([bits length] < 5) return NO; NSString *rest = [bits substringFromIndex: 5]; if (conf) *conf = nil;
	if ([rest hasPrefix: kConfHeader]) {
		for (NSString *code in gCodes) if ([rest hasPrefix: gCodes[code]]) { if (conf) *conf = code; rest = [rest substringFromIndex: [gCodes[code] length]]; goto tagpart; }
		NSMutableString *name = [NSMutableString string]; NSUInteger i = [kConfHeader length]; for (; i + 8 <= [rest length]; i += 8) { int v = (int)strtol([[rest substringWithRange: NSMakeRange(i, 8)] UTF8String], NULL, 2); if (v == 0x3A) { i += 8; break; } [name appendFormat: @"%c", v]; }
		if (conf) *conf = name; rest = i <= [rest length] ? [rest substringFromIndex: i] : @"";
	}
tagpart:
	for (NSString *c in @[ @"ext", @"mime", @"ostype", @"pboard" ]) {
		NSString *h = TagHeader(c); if (![rest hasPrefix: h]) continue; NSMutableString *name = [NSMutableString string]; NSMutableData *raw = [NSMutableData data]; NSUInteger i = [h length];
		for (; i + 8 <= [rest length]; i += 8) { int v = (int)strtol([[rest substringWithRange: NSMakeRange(i, 8)] UTF8String], NULL, 2); if (v == 0) break; unsigned char ch = (unsigned char)v; [raw appendBytes: &ch length: 1]; }
		[name appendString: [[NSString alloc] initWithData: raw encoding: NSUTF8StringEncoding] ?: @""]; if (cls) *cls = c; if (tag) *tag = name; return YES;
	}
	return NO;
}
static NSString *Description(NSDictionary *r) { id d = r[@"desc"]; return [d isKindOfClass: [NSString class]] ? d : nil; }	/* null in the table: none */
static NSDictionary *Record(NSString *u) { Load(); NSDictionary *r = gTypes[u]; if (!r) { NSString *real = gLower[[u lowercaseString]]; r = real ? gTypes[real] : nil; } return r; }

/* ---- the C API ---- */
static NSString *Preferred(NSString *tc, NSString *tag, NSString *conf)
{
	Load(); if (!tc || !tag) return nil;
	if ([tc isEqual: @"mime"] && [tag rangeOfString: @"/"].location == NSNotFound) return nil;	/* not a MIME type: no identifier at all */
	NSString *key = TagKey(tc, tag); NSArray *cand = gTags[key]; NSString *pref = gPrefer[key];
	if (pref && [cand containsObject: pref]) { NSMutableArray *c2 = [cand mutableCopy]; [c2 removeObject: pref]; [c2 insertObject: pref atIndex: 0]; cand = c2; }
	for (NSString *u in cand) { if (![conf length]) return u; CFStringRef a = (__bridge CFStringRef)u, b = (__bridge CFStringRef)conf; if (UTTypeConformsTo(a, b)) return u; }
	return DynamicIdentifier(tc, tag, conf);
}
Boolean UTTypeEqual(CFStringRef a, CFStringRef b) { if (!a || !b) return a == b; return CFStringCompare(a, b, kCFCompareCaseInsensitive) == kCFCompareEqualTo; }
static BOOL Conforms(NSString *u, NSString *to, int depth)
{
	if ([u caseInsensitiveCompare: to] == NSOrderedSame) return YES; if (depth > 24) return NO;
	NSString *conf = nil; if (DecodeDynamic(u, &conf, NULL, NULL)) return [conf length] ? Conforms(conf, to, depth + 1) : NO;
	NSDictionary *r = Record(u); for (NSString *p in r[@"conforms"]) if (Conforms(p, to, depth + 1)) return YES;
	return NO;
}
Boolean UTTypeConformsTo(CFStringRef uti, CFStringRef to) { if (!uti || !to) return false; Load(); return Conforms((__bridge NSString *)uti, (__bridge NSString *)to, 0); }
CFStringRef UTTypeCreatePreferredIdentifierForTag(CFStringRef cls, CFStringRef tag, CFStringRef conf) { if (!cls || !tag) return NULL; NSString *r = Preferred(TableClass((__bridge NSString *)cls), (__bridge NSString *)tag, (__bridge NSString *)conf); return r ? (CFStringRef)CFBridgingRetain(r) : NULL; }
CFArrayRef UTTypeCreateAllIdentifiersForTag(CFStringRef cls, CFStringRef tag, CFStringRef conf)
{
	if (!cls || !tag) return NULL; Load(); NSString *tc = TableClass((__bridge NSString *)cls); if (!tc) return NULL; NSString *t = (__bridge NSString *)tag;
	NSArray *cand = gTags[TagKey(tc, t)]; NSMutableArray *out = [NSMutableArray array];
	for (NSString *u in cand) if (![(__bridge NSString *)conf length] || UTTypeConformsTo((__bridge CFStringRef)u, conf)) [out addObject: u];
	if (![out count] && ![tc isEqual: @"mime"]) [out addObject: DynamicIdentifier(tc, t, (__bridge NSString *)conf)];
	else if (![out count] && [t rangeOfString: @"/"].location != NSNotFound) [out addObject: DynamicIdentifier(tc, t, (__bridge NSString *)conf)];
	return (CFArrayRef)CFBridgingRetain(out);
}
CFStringRef UTTypeCopyPreferredTagWithClass(CFStringRef uti, CFStringRef cls)
{
	if (!uti || !cls) return NULL; Load(); NSString *u = (__bridge NSString *)uti, *tc = TableClass((__bridge NSString *)cls); if (!tc) return NULL;
	NSString *dc = nil, *dt = nil; if (DecodeDynamic(u, NULL, &dc, &dt)) return [dc isEqual: tc] && [dt length] ? (CFStringRef)CFBridgingRetain(dt) : NULL;
	NSDictionary *r = Record(u); NSArray *a = r[@"tags"][tc]; return [a count] ? (CFStringRef)CFBridgingRetain(a[0]) : NULL;
}
CFStringRef UTTypeCopyDescription(CFStringRef uti) { if (!uti) return NULL; NSString *d = Description(Record((__bridge NSString *)uti)); return d ? (CFStringRef)CFBridgingRetain(d) : NULL; }
Boolean UTTypeIsDeclared(CFStringRef uti) { return uti && Record((__bridge NSString *)uti) != nil; }
Boolean UTTypeIsDynamic(CFStringRef uti) { return uti && [(__bridge NSString *)uti hasPrefix: @"dyn."]; }
CFDictionaryRef UTTypeCopyDeclaration(CFStringRef uti)
{
	if (!uti) return NULL; NSDictionary *r = Record((__bridge NSString *)uti); if (!r) return NULL;
	NSMutableDictionary *d = [NSMutableDictionary dictionary]; d[@"UTTypeIdentifier"] = r[@"uti"]; if (Description(r)) d[@"UTTypeDescription"] = Description(r); if ([r[@"conforms"] count]) d[@"UTTypeConformsTo"] = r[@"conforms"];
	NSMutableDictionary *spec = [NSMutableDictionary dictionary]; if ([r[@"tags"][@"ext"] count]) spec[@"public.filename-extension"] = r[@"tags"][@"ext"]; if ([r[@"tags"][@"mime"] count]) spec[@"public.mime-type"] = r[@"tags"][@"mime"];
	if ([r[@"tags"][@"ostype"] count]) spec[@"com.apple.ostype"] = r[@"tags"][@"ostype"]; if ([r[@"tags"][@"pboard"] count]) spec[@"com.apple.nspboard-type"] = r[@"tags"][@"pboard"]; if ([spec count]) d[@"UTTypeTagSpecification"] = spec;
	return (CFDictionaryRef)CFBridgingRetain(d);
}

/* ---- what the category of UTIPrivate.m needs ---- */
NSDictionary *UTIRecord(NSString *u) { return Record(u); }
NSArray *UTIDeclared(void) { Load(); return gOrder; }
NSString *UTIPreferred(NSString *tc, NSString *tag, NSString *conf) { return Preferred(tc, tag, conf); }
NSArray *UTITagged(NSString *tc, NSString *tag) { Load(); return gTags[TagKey(tc, tag)] ?: @[]; }
NSArray *UTIParents(NSString *u) { NSString *conf = nil; if (DecodeDynamic(u, &conf, NULL, NULL)) return [conf length] ? @[ conf ] : @[]; return Record(u)[@"conforms"] ?: @[]; }
NSInteger UTIConstantIndex(NSString *u)
{
	for (NSInteger i = 0; i < (NSInteger)(sizeof kUTConstantByIndex / sizeof *kUTConstantByIndex); i++)
		if (kUTConstantByIndex[i] && [u isEqual: @(kUTConstantByIndex[i])]) return i;
	return -1;
}
static void Fail(NSCoder *c, NSError *e) { if ([c respondsToSelector: @selector(failWithError:)]) [c failWithError: e]; }
static NSError *UTIError(NSInteger code, NSString *why, id identifier)
{
	NSMutableDictionary *d = [NSMutableDictionary dictionaryWithObject: why forKey: @"NSDebugDescription"]; if (identifier) d[@"UTIdentifier"] = identifier;
	return [NSError errorWithDomain: NSCocoaErrorDomain code: code userInfo: d];
}

/* ---- the class UTType ---- */
@implementation UTType { NSString *_identifier; BOOL _placeholder; }
+ (BOOL)supportsSecureCoding { return YES; }
- (instancetype)_initWithIdentifier:(NSString *)i { if ((self = [super init])) _identifier = [i copy]; return self; }
+ (instancetype)_typeWithKnownIdentifier:(NSString *)i { if (![i length]) return nil; NSDictionary *r = Record(i); if (!r && ![i hasPrefix: @"dyn."]) return nil; return [[UTType alloc] _initWithIdentifier: r ? r[@"uti"] : i]; }
+ (instancetype)_placeholderWithIdentifier:(NSString *)i { UTType *t = [[UTType alloc] _initWithIdentifier: i]; t->_placeholder = YES; return t; }
+ (UTType *)typeWithIdentifier:(NSString *)i { return [UTType _typeWithKnownIdentifier: i]; }
/* without a supertype the system asks for data (for a directory: directory), so unknown tags give a dynamic subtype of it */
+ (UTType *)typeWithFilenameExtension:(NSString *)e { return [self typeWithTag: e tagClass: UTTagClassFilenameExtension conformingToType: [UTType data]]; }
+ (UTType *)typeWithFilenameExtension:(NSString *)e conformingToType:(UTType *)s { return [self typeWithTag: e tagClass: UTTagClassFilenameExtension conformingToType: s]; }
+ (UTType *)typeWithMIMEType:(NSString *)m { return [self typeWithTag: m tagClass: UTTagClassMIMEType conformingToType: [UTType data]]; }
+ (UTType *)typeWithMIMEType:(NSString *)m conformingToType:(UTType *)s { return [self typeWithTag: m tagClass: UTTagClassMIMEType conformingToType: s]; }
+ (UTType *)typeWithTag:(NSString *)tag tagClass:(UTTagClass)cls conformingToType:(UTType *)s { NSString *u = Preferred(TableClass(cls), tag, [s identifier]); return u ? [[UTType alloc] _initWithIdentifier: u] : nil; }
+ (NSArray *)typesWithTag:(NSString *)tag tagClass:(UTTagClass)cls conformingToType:(UTType *)s { CFArrayRef a = UTTypeCreateAllIdentifiersForTag((__bridge CFStringRef)cls, (__bridge CFStringRef)tag, (__bridge CFStringRef)[s identifier]); NSMutableArray *o = [NSMutableArray array]; for (NSString *u in (__bridge_transfer NSArray *)a) [o addObject: [[UTType alloc] _initWithIdentifier: u]]; return o; }
+ (UTType *)exportedTypeWithIdentifier:(NSString *)i { return [UTType _typeWithKnownIdentifier: i] ?: [UTType _placeholderWithIdentifier: i]; }
+ (UTType *)exportedTypeWithIdentifier:(NSString *)i conformingToType:(UTType *)p { return [UTType exportedTypeWithIdentifier: i]; }
+ (UTType *)importedTypeWithIdentifier:(NSString *)i { return [UTType exportedTypeWithIdentifier: i]; }
+ (UTType *)importedTypeWithIdentifier:(NSString *)i conformingToType:(UTType *)p { return [UTType exportedTypeWithIdentifier: i]; }
- (NSString *)identifier { return _identifier; }
- (NSString *)preferredFilenameExtension { return (__bridge_transfer NSString *)UTTypeCopyPreferredTagWithClass((__bridge CFStringRef)_identifier, kUTTagClassFilenameExtension); }
- (NSString *)preferredMIMEType { return (__bridge_transfer NSString *)UTTypeCopyPreferredTagWithClass((__bridge CFStringRef)_identifier, kUTTagClassMIMEType); }
- (NSString *)localizedDescription { return [self _localizedDescriptionWithPreferredLocalizations: [NSLocale preferredLanguages]]; }
- (NSNumber *)version { return nil; }
- (NSURL *)referenceURL { return nil; }
- (NSDictionary *)tags
{
	NSMutableDictionary *d = [NSMutableDictionary dictionary]; NSString *dc = nil, *dt = nil;
	if (DecodeDynamic(_identifier, NULL, &dc, &dt)) { for (int i = 0; i < 6; i++) if ([dc isEqual: kTableClasses[i][0]] && [dt length]) d[kTableClasses[i][1]] = @[ dt ]; return d; }
	NSDictionary *t = Record(_identifier)[@"tags"]; for (int i = 0; i < 6; i++) if ([t[kTableClasses[i][0]] count]) d[kTableClasses[i][1]] = t[kTableClasses[i][0]]; return d;
}
- (BOOL)isDeclared { return _placeholder || Record(_identifier) != nil; }
- (BOOL)isDynamic { return [_identifier hasPrefix: @"dyn."]; }
- (BOOL)isPublicType { return [Record(_identifier)[@"flags"] containsObject: @"public"]; }
- (NSSet *)supertypes { NSMutableSet *out = [NSMutableSet set]; NSMutableArray *todo = [NSMutableArray arrayWithObject: _identifier]; while ([todo count]) { NSString *u = [todo lastObject]; [todo removeLastObject]; for (NSString *p in UTIParents(u)) { UTType *t = [UTType _typeWithKnownIdentifier: p]; if (t && ![out containsObject: t]) { [out addObject: t]; [todo addObject: [t identifier]]; } } } return out; }
- (BOOL)conformsToType:(UTType *)t { return t && UTTypeConformsTo((__bridge CFStringRef)_identifier, (__bridge CFStringRef)[t identifier]); }
- (BOOL)isSubtypeOfType:(UTType *)t { return ![self isEqual: t] && [self conformsToType: t]; }
- (BOOL)isSupertypeOfType:(UTType *)t { return [t isSubtypeOfType: self]; }
- (BOOL)isEqual:(id)o { return o == self || ([o isKindOfClass: [UTType class]] && [[o identifier] caseInsensitiveCompare: _identifier] == NSOrderedSame); }
- (NSUInteger)hash { return [[_identifier lowercaseString] hash]; }
- (id)copyWithZone:(NSZone *)z { return self; }
- (Class)classForCoder { return [UTType class]; }	/* the constants' subclass is not named in an archive */
- (Class)classForKeyedArchiver { return [UTType class]; }
- (NSString *)description { return _identifier; }
- (NSString *)debugDescription { return [NSString stringWithFormat: @"<%@ %p> %@ (%@, %@)", [self class], self, _identifier, [self isDynamic] ? @"dynamic" : @"not dynamic", [self isDeclared] ? @"declared" : @"not declared"]; }
/* the archive of the system: identifier, constantIndex, and declared / dynamic as numbers */
- (void)encodeWithCoder:(NSCoder *)c
{
	[c encodeObject: _identifier forKey: @"identifier"]; [c encodeInteger: UTIConstantIndex(_identifier) forKey: @"constantIndex"];
	[c encodeObject: [NSNumber numberWithBool: [self isDeclared]] forKey: @"declared"]; [c encodeObject: [NSNumber numberWithBool: [self isDynamic]] forKey: @"dynamic"];
}
- (instancetype)initWithCoder:(NSCoder *)c
{
	id i = [c decodeObjectOfClass: [NSString class] forKey: @"identifier"];
	NSNumber *declared = [c decodeObjectOfClass: [NSNumber class] forKey: @"declared"], *dynamic = [c decodeObjectOfClass: [NSNumber class] forKey: @"dynamic"];
	if (![i isKindOfClass: [NSString class]]) { Fail(c, i ? UTIError(4864, @"Type identifier was not a string.", i) : UTIError(4865, @"Type identifier was not encoded.", nil)); return nil; }
	NSDictionary *r = Record(i);
	if (!r && ![i hasPrefix: @"dyn."]) {
		if (declared && ![declared boolValue] && dynamic && ![dynamic boolValue] && [i length]) return [self _initWithIdentifier: i];
		Fail(c, UTIError(4864, @"Unrecognized type identifier.", i)); return nil;
	}
	return [self _initWithIdentifier: r ? r[@"uti"] : i];
}
#define T(name, ident) + (UTType *)name { return [UTType typeWithIdentifier: ident]; }
T(item, @"public.item") T(content, @"public.content") T(compositeContent, @"public.composite-content") T(diskImage, @"public.disk-image") T(data, @"public.data") T(directory, @"public.directory") T(resolvable, @"com.apple.resolvable") T(symbolicLink, @"public.symlink") T(executable, @"public.executable") T(mountPoint, @"com.apple.mount-point") T(aliasFile, @"com.apple.alias-file") T(urlBookmarkData, @"com.apple.bookmark")
T(url, @"public.url") T(fileURL, @"public.file-url") T(text, @"public.text") T(plainText, @"public.plain-text") T(utf8PlainText, @"public.utf8-plain-text") T(utf16PlainText, @"public.utf16-plain-text") T(rtf, @"public.rtf") T(html, @"public.html") T(xml, @"public.xml") T(sourceCode, @"public.source-code") T(cSource, @"public.c-source") T(json, @"public.json") T(pdf, @"com.adobe.pdf")
T(image, @"public.image") T(jpeg, @"public.jpeg") T(png, @"public.png") T(gif, @"com.compuserve.gif") T(tiff, @"public.tiff") T(audio, @"public.audio") T(mp3, @"public.mp3") T(movie, @"public.movie") T(video, @"public.video") T(archive, @"public.archive") T(zip, @"public.zip-archive") T(folder, @"public.folder") T(package, @"com.apple.package") T(bundle, @"com.apple.bundle") T(application, @"com.apple.application") T(applicationBundle, @"com.apple.application-bundle") T(propertyList, @"com.apple.property-list")
@end
