/* <MapKit/MapKit.h> for the Mach-O build: HAND-WRITTEN declarations of the public MapKit API that the applications of the apps repository use, written from the documented API (Apple's header is not
 * open).  The implementation is the Mac's framework that dyld loads at run time; every signature here must be the documented one.  Only what an application uses is declared. */
#import <Cocoa/Cocoa.h>
#import <CoreLocation/CoreLocation.h>
typedef struct { CLLocationDegrees latitudeDelta; CLLocationDegrees longitudeDelta; } MKCoordinateSpan;
typedef struct { CLLocationCoordinate2D center; MKCoordinateSpan span; } MKCoordinateRegion;
static inline MKCoordinateSpan MKCoordinateSpanMake(CLLocationDegrees latitudeDelta, CLLocationDegrees longitudeDelta) { MKCoordinateSpan s; s.latitudeDelta = latitudeDelta; s.longitudeDelta = longitudeDelta; return s; }
static inline MKCoordinateRegion MKCoordinateRegionMake(CLLocationCoordinate2D centerCoordinate, MKCoordinateSpan span) { MKCoordinateRegion r; r.center = centerCoordinate; r.span = span; return r; }
typedef NS_ENUM(NSUInteger, MKMapType) { MKMapTypeStandard = 0, MKMapTypeSatellite = 1, MKMapTypeHybrid = 2 };
@interface MKMapView : NSView
@property (assign) id delegate;
@property MKCoordinateRegion region;
@property CLLocationCoordinate2D centerCoordinate;
@property MKMapType mapType;
@property (getter=isZoomEnabled) BOOL zoomEnabled;
@property (getter=isScrollEnabled) BOOL scrollEnabled;
- (void)setRegion:(MKCoordinateRegion)region animated:(BOOL)animated;
- (void)setCenterCoordinate:(CLLocationCoordinate2D)coordinate animated:(BOOL)animated;
@end
