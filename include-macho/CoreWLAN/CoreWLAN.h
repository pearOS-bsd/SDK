/* <CoreWLAN/CoreWLAN.h>: HAND-WRITTEN declarations of the public API of CoreWLAN that the applications of the apps repository use, written from the documented API (Apple's header is not open).  The implementation
 * is the Mac's framework that dyld loads at run time; every signature here must be the documented one. */
#include_next <CoreWLAN/CoreWLAN.h>
@class CWInterface;
@interface CWWiFiClient (PearCoreWLANAdds)

- (CWInterface *)interface;
@end
