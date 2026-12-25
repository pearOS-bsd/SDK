/* UTType: the members that are not in the public headers but are exported and used by libswiftUniformTypeIdentifiers (and others), over the same table as UTI.m.
 * Behaviour observed and disassembled on UniformTypeIdentifiers.framework of macOS 26.7.2 (names of the classes' methods, the enclosure colour tags "@ECOLOR=n"
 * or "@ECOLOR=r,g,b" of device model codes, the errors). Differences that remain are listed in the README. */
#import <Foundation/Foundation.h>
#import <sys/stat.h>
#import <sys/param.h>
#import <sys/mount.h>
#import <dlfcn.h>
#import "UTIInternal.h"

@implementation _UTConstantType
@end

/* the colour of a device's case, as callers pass it: type 1 is an index, type 0 red, green and blue */
typedef struct { uint8_t type, pad[3]; union { struct { uint8_t r, g, b; } rgb; int32_t index; } value; } UTHardwareColor;

static NSDictionary *LocTable(void)
{
	static NSDictionary *table; static dispatch_once_t once;
	dispatch_once(&once, ^{		/* Apple's own file, where the system has it; without it descriptions are English */
		table = [[NSDictionary alloc] initWithContentsOfFile: @"/System/Library/CoreServices/CoreTypes.bundle/Contents/Resources/InfoPlist.loctable"] ?: [NSDictionary new];
	});
	return table;
}
/* language -> text, and LSDefaultLocalizedValue; nothing for a text that is nil */
static NSDictionary *Localized(NSString *text)
{
	NSMutableDictionary *d = [NSMutableDictionary dictionary]; if (![text length]) return d;
	NSDictionary *table = LocTable();
	for (NSString *lang in table) { NSDictionary *strings = table[lang]; id v = [strings isKindOfClass: [NSDictionary class]] ? strings[text] : nil; if ([v isKindOfClass: [NSString class]]) d[lang] = v; }
	if (!d[@"en"]) d[@"en"] = text;
	d[@"LSDefaultLocalizedValue"] = text;
	return d;
}
static NSString *Pick(NSDictionary *d, NSArray *preferences)
{
	if (![d count]) return nil;
	NSMutableArray *langs = [[d allKeys] mutableCopy]; [langs removeObject: @"LSDefaultLocalizedValue"];
	NSArray *best = [NSBundle preferredLocalizationsFromArray: langs forPreferences: preferences];
	NSString *chosen = nil;
	for (NSString *p in preferences) if (([best count] && [p hasPrefix: [[best[0] componentsSeparatedByString: @"_"] objectAtIndex: 0]])) { chosen = d[best[0]]; break; }
	return chosen ?: d[@"en"];
}

@implementation UTType (PearPrivate)

/* a declared type without a description of its own shows the nearest supertype's (com.apple.macbookpro-14-2021 reads "MacBook Pro") */
- (NSString *)_description
{
	if (!UTIRecord([self identifier])) return nil;
	NSMutableArray *todo = [NSMutableArray arrayWithObject: [self identifier]];
	for (NSUInteger i = 0; i < [todo count] && i < 64; i++) {
		id d = UTIRecord(todo[i])[@"desc"]; if ([d isKindOfClass: [NSString class]]) return d;
		[todo addObjectsFromArray: UTIParents(todo[i])];
	}
	return nil;
}
/* The system takes the kind string from the applications' document claims in Launch Services; here it is the description with a capital,
 * and "Document" where the system says so for the types without a claim of their own. */
static NSString *Capital(NSString *s) { return [[[s substringToIndex: 1] uppercaseString] stringByAppendingString: [s substringFromIndex: 1]]; }
- (NSDictionary *)_kindStringDictionary
{
	NSString *i = [self identifier], *d = [self _description];
	if (![d length] || [i isEqual: @"public.data"] || [i isEqual: @"public.item"]) return Localized(@"Document");
	NSMutableDictionary *out = [NSMutableDictionary dictionary];	/* the description of each language, with a capital */
	NSDictionary *all = Localized(d);
	for (NSString *lang in all) if ([all[lang] length]) out[lang] = Capital(all[lang]);
	return out;
}
- (NSDictionary *)_localizedDescriptionDictionary { return Localized([self _description]); }
- (NSString *)_kindString { return [self _kindStringWithPreferredLocalizations: [NSLocale preferredLanguages]]; }
- (NSString *)_kindStringWithPreferredLocalizations:(NSArray *)l { return Pick([self _kindStringDictionary], l); }
- (NSString *)_localizedDescriptionWithPreferredLocalizations:(NSArray *)l { return Pick([self _localizedDescriptionDictionary], l); }

- (NSInteger)_constantIndex { return UTIConstantIndex([self identifier]); }
- (BOOL)_flag:(NSString *)f { return [UTIRecord([self identifier])[@"flags"] containsObject: f]; }
- (BOOL)_isCoreType { return [self _flag: @"core"]; }
- (BOOL)_isExported { return [self _flag: @"exported"]; }
- (BOOL)_isImported { return [self _flag: @"imported"]; }
- (BOOL)_isWildcard { return [self _flag: @"is-wildcard"]; }

- (NSOrderedSet *)_parentTypes
{
	NSMutableOrderedSet *out = [NSMutableOrderedSet orderedSet];
	for (NSString *p in UTIParents([self identifier])) { UTType *t = [UTType _typeWithKnownIdentifier: p]; if (t) [out addObject: t]; }
	return out;
}
- (NSSet *)_childTypes
{
	NSMutableSet *out = [NSMutableSet set]; NSString *me = [self identifier];
	for (NSString *u in UTIDeclared()) if ([UTIParents(u) containsObject: me]) [out addObject: [UTType _typeWithKnownIdentifier: u]];
	return out;
}
- (NSSet *)_subtypes
{
	NSMutableDictionary *children = [NSMutableDictionary dictionary];
	for (NSString *u in UTIDeclared()) for (NSString *p in UTIParents(u)) { if (!children[p]) children[p] = [NSMutableArray array]; [children[p] addObject: u]; }
	NSMutableSet *seen = [NSMutableSet set], *out = [NSMutableSet set]; NSMutableArray *todo = [NSMutableArray arrayWithObject: [self identifier]];
	while ([todo count]) {
		NSString *u = [todo lastObject]; [todo removeLastObject];
		for (NSString *c in children[u]) if (![seen containsObject: c]) { [seen addObject: c]; [todo addObject: c]; [out addObject: [UTType _typeWithKnownIdentifier: c]]; }
	}
	return out;
}

- (NSURL *)referenceAccessoryURL { return nil; }	/* only ARKit's .referenceaccessory items have one */

/* ---- classic type codes ---- */
static uint32_t Code(NSString *s)
{
	NSData *d = [s dataUsingEncoding: NSMacOSRomanStringEncoding]; const uint8_t *p = [d bytes]; uint32_t c = 0;
	for (int i = 0; i < 4; i++) c = c << 8 | (i < (int)[d length] ? p[i] : ' ');
	return c;
}
- (BOOL)_getPreferredHFSTypeCode:(uint32_t *)code
{
	NSArray *a = [self tags][@"com.apple.ostype"]; if (![a count]) return NO;
	if (code) *code = Code(a[0]); return YES;
}
- (NSUInteger)_getHFSTypeCodes:(uint32_t *)codes count:(NSUInteger)count
{
	NSArray *a = [self tags][@"com.apple.ostype"]; NSUInteger n = MIN(count, [a count]);
	for (NSUInteger i = 0; i < n; i++) codes[i] = Code(a[i]);
	return n;
}

/* ---- enclosure colours ---- */
- (NSUInteger)_getEnclosureColors:(UTHardwareColor *)colors count:(NSUInteger)count
{
	NSUInteger n = 0;
	for (NSString *code in [self tags][@"com.apple.device-model-code"]) {
		NSRange r = [code rangeOfString: @"@ECOLOR="]; if (r.location == NSNotFound || n >= count) continue;
		NSArray *parts = [[code substringFromIndex: NSMaxRange(r)] componentsSeparatedByString: @","];
		UTHardwareColor c; memset(&c, 0, sizeof c);
		if ([parts count] == 3) { c.value.rgb.r = [parts[0] intValue]; c.value.rgb.g = [parts[1] intValue]; c.value.rgb.b = [parts[2] intValue]; }
		else { c.type = 1; c.value.index = [parts[0] intValue]; }
		NSUInteger k = 0; while (k < n && memcmp(&colors[k], &c, sizeof c)) k++;
		if (k == n) colors[n++] = c;
	}
	return n;
}
- (BOOL)_getPreferredEnclosureColor:(UTHardwareColor *)color { return [self _getEnclosureColors: color count: 1] == 1; }
- (BOOL)_getEnclosureColor:(UTHardwareColor *)color { return [self _getPreferredEnclosureColor: color]; }

+ (id)_typeWithDeviceModelCode:(NSString *)code enclosureColor:(UTHardwareColor)color
{
	NSString *with = color.type == 1 ? [NSString stringWithFormat: @"%@@ECOLOR=%d", code, color.value.index]
	    : [NSString stringWithFormat: @"%@@ECOLOR=%u,%u,%u", code, color.value.rgb.r, color.value.rgb.g, color.value.rgb.b];
	NSArray *found = UTITagged(@"model", with); if (![found count]) found = UTITagged(@"model", code);
	return [found count] ? [UTType _typeWithKnownIdentifier: found[0]] : nil;
}

/* ---- lookups ---- */
+ (id)_typeWithIdentifier:(NSString *)identifier allowUndeclared:(BOOL)allow
{
	if (!identifier || (!allow && ![identifier length])) return nil;
	return [UTType _typeWithKnownIdentifier: identifier] ?: (allow ? [UTType _placeholderWithIdentifier: identifier] : nil);
}
+ (id)_typeWithIdentifier:(NSString *)identifier constantIndex:(NSInteger)index error:(NSError **)error
{
	UTType *t = [UTType _typeWithKnownIdentifier: identifier];
	if (!t && error) *error = [NSError errorWithDomain: NSCocoaErrorDomain code: 4864
	    userInfo: @{ @"NSDebugDescription" : @"Unrecognized type identifier.", @"UTIdentifier" : identifier ?: @"" }];
	return t;
}
+ (id)_typeWithHFSTypeCode:(uint32_t)code conformingToType:(UTType *)supertype
{
	if (!code) return nil;
	uint8_t b[4] = { code >> 24, code >> 16, code >> 8, code };
	NSString *tag = [[NSString alloc] initWithBytes: b length: 4 encoding: NSMacOSRomanStringEncoding];
	NSString *u = UTIPreferred(@"ostype", tag, [supertype identifier]);
	return u ? [[UTType alloc] _initWithIdentifier: u] : nil;
}
+ (id)_typeWithBluetoothProductID:(uint32_t)product vendorID:(uint16_t)vendor
{
	NSArray *found = UTITagged(@"bt", [NSString stringWithFormat: @"%u:%u", vendor, product]);
	return [found count] ? [UTType _typeWithKnownIdentifier: found[0]] : nil;
}
+ (id)_exportedTypeWithIdentifier:(NSString *)identifier bundle:(NSBundle *)bundle conformingToType:(UTType *)parent { return [UTType exportedTypeWithIdentifier: identifier]; }
+ (id)_importedTypeWithIdentifier:(NSString *)identifier bundle:(NSBundle *)bundle conformingToType:(UTType *)parent { return [UTType exportedTypeWithIdentifier: identifier]; }

/* the type of what is on disk, without following a symbolic link */
+ (id)_typeOfItemAtFileURL:(NSURL *)url error:(NSError **)error
{
	const char *path = [[url path] fileSystemRepresentation]; struct stat st;
	if (!path || lstat(path, &st)) {
		if (error) *error = [NSError errorWithDomain: NSCocoaErrorDomain code: 260 userInfo: url ? @{ @"NSURL" : url } : @{}];
		return nil;
	}
	NSString *ext = [[url path] pathExtension], *u = @"public.item";
	if (S_ISLNK(st.st_mode)) u = @"public.symlink";
	else if (S_ISCHR(st.st_mode)) u = @"public.character-special";
	else if (S_ISBLK(st.st_mode)) u = @"public.block-special";
	else if (S_ISFIFO(st.st_mode)) u = @"public.named-pipe";
	else if (S_ISSOCK(st.st_mode)) u = @"public.socket";
	else if (S_ISDIR(st.st_mode)) {
		struct statfs fs; u = @"public.folder";
		if (!statfs(path, &fs) && !strcmp(fs.f_mntonname, path)) u = @"public.volume";
		else if ([ext length]) {	/* a package extension (.app, .bundle) names a directory type, any other stays a folder */
			NSString *p = UTIPreferred(@"ext", ext, @"public.directory");
			if (UTIRecord(p)) u = p;
		}
	} else if (S_ISREG(st.st_mode)) {
		if ([ext length]) u = UTIPreferred(@"ext", ext, @"public.data");
		else u = (st.st_mode & 0111) ? @"public.unix-executable" : @"public.data";
	}
	return [[UTType alloc] _initWithIdentifier: u];
}
/* No file provider here, so no file is a promise: the error the system gives for one that is not. */
+ (id)_typeOfPromiseAtFileURL:(NSURL *)url error:(NSError **)error
{
	if (error) *error = [NSError errorWithDomain: NSOSStatusErrorDomain code: -10817 userInfo: nil];
	return nil;
}
+ (NSDictionary *)_typesWithIdentifiers:(NSSet *)identifiers
{
	NSMutableDictionary *d = [NSMutableDictionary dictionary];
	for (NSString *i in identifiers) { UTType *t = [UTType _typeWithKnownIdentifier: i]; if (t) d[i] = t; }
	return d;
}
+ (void)_enumerateAllDeclaredTypesUsingBlock:(void (^)(id, BOOL *))block
{
	BOOL stop = NO;
	for (NSString *u in UTIDeclared()) {
		@autoreleasepool { block([UTType _typeWithKnownIdentifier: u], &stop); }
		if (stop) break;
	}
}

/* LSApplicationRecord's bundle identifier becomes the handler of every role, through the C call of Launch Services */
- (void)_setDefaultHandlerToApplicationRecord:(id)application completionHandler:(void (^)(BOOL, NSError *))handler
{
	int32_t (*set)(CFStringRef, uint32_t, CFStringRef) = (int32_t (*)(CFStringRef, uint32_t, CFStringRef))dlsym(RTLD_DEFAULT, "LSSetDefaultRoleHandlerForContentType");
	NSString *bundle = [application respondsToSelector: @selector(bundleIdentifier)] ? [application performSelector: @selector(bundleIdentifier)] : nil;
	int32_t status = set && bundle ? set((__bridge CFStringRef)[self identifier], 0xffffffffu, (__bridge CFStringRef)bundle) : -10814;
	if (handler) handler(status == 0, status ? [NSError errorWithDomain: NSOSStatusErrorDomain code: status userInfo: nil] : nil);
}
@end

/* ---- paths with a type: the categories of the framework on NSString and NSURL ---- */
@implementation NSString (UTAdditions)
- (NSString *)stringByAppendingPathExtensionForType:(UTType *)type
{
	NSString *ext = [self pathExtension], *want = [type preferredFilenameExtension];
	if (![want length]) return self;
	UTType *have = [ext length] ? [UTType typeWithFilenameExtension: ext conformingToType: nil] : nil;
	return [have conformsToType: type] ? self : ([self stringByAppendingPathExtension: want] ?: self);
}
- (NSString *)stringByAppendingPathComponent:(NSString *)component conformingToType:(UTType *)type
{
	return [self stringByAppendingPathComponent: [component stringByAppendingPathExtensionForType: type]];
}
@end

@implementation NSURL (UTAdditions)
- (NSURL *)URLByAppendingPathExtensionForType:(UTType *)type
{
	NSString *name = [self lastPathComponent], *with = [name stringByAppendingPathExtensionForType: type];
	return [with isEqual: name] ? self : [self URLByAppendingPathExtension: [type preferredFilenameExtension]];
}
- (NSURL *)URLByAppendingPathComponent:(NSString *)component conformingToType:(UTType *)type
{
	return [self URLByAppendingPathComponent: [component stringByAppendingPathExtensionForType: type] isDirectory: [type conformsToType: [UTType _typeWithKnownIdentifier: @"public.directory"]]];
}
@end
