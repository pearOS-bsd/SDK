/* The data symbols of the Mach-O UniformTypeIdentifiers.framework: every UTType... constant of the system's export list and the tag classes.
 * Built only for Mach-O (build-uttype.sh); the constants are objects made when the library is loaded, without reading the table. */
#import "UTIInternal.h"
#import "UTIConstants.h"

#define DECLARE(name, identifier) UTType *name;
UT_CONSTANTS(DECLARE)

NSString *const _UTTagClassBluetoothVendorProductID = @"public.bluetooth-vendor-product-id";
NSString *const _UTTagClassDeviceModelCode = @"com.apple.device-model-code";
NSString *const _UTTagClassHFSTypeCode = @"com.apple.ostype";
NSString *const _UTTagClassPasteboardType = @"com.apple.nspboard-type";

/* the enclosure colour of this computer: none, it is not a Mac */
BOOL _UTHardwareColorGetCurrentEnclosureColor(void *color) { return NO; }

__attribute__((constructor)) static void MakeConstants(void)
{
	@autoreleasepool {
#define MAKE(name, identifier) name = [[_UTConstantType alloc] _initWithIdentifier: @identifier];
		UT_CONSTANTS(MAKE)
	}
}
