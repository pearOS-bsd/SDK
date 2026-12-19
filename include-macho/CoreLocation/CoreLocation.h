/* <CoreLocation/CoreLocation.h> for the Mach-O build: HAND-WRITTEN declarations of the public CoreLocation API that the applications of the apps repository use, written from the documented API (Apple's header is not
 * open).  The implementation is the Mac's framework that dyld loads at run time; every signature here must be the documented one.  Only what an application uses is declared. */
#import <Foundation/Foundation.h>
typedef double CLLocationDegrees;
typedef struct { CLLocationDegrees latitude; CLLocationDegrees longitude; } CLLocationCoordinate2D;
static inline CLLocationCoordinate2D CLLocationCoordinate2DMake(CLLocationDegrees latitude, CLLocationDegrees longitude) { CLLocationCoordinate2D c; c.latitude = latitude; c.longitude = longitude; return c; }
