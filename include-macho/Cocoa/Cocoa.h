/* <Cocoa/Cocoa.h> for the Mach-O build of pearOS applications (clang -target x86_64-apple-macosx + ld64.lld, apps/common/build-bsd-generic.sh).
 * Declarations only; the implementations are the Mac's frameworks that dyld loads at run time.  Written by us from the documented public API (names, types, constants as Apple
 * documents them); no file of Apple's is copied.  The GNUstep headers of ../Cocoa are for the ELF build and must not be seen by this one. */
#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <pearos/FoundationAdds.h>
#import <pearos/CoreGraphicsAdds.h>
#import <pearos/SystemServicesAdds.h>
#import <AppKit/AppKit.h>
#import <wsbsd/CGEvent.h>
