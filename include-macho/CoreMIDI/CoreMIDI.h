/* <CoreMIDI/CoreMIDI.h> for the Mach-O build: HAND-WRITTEN declarations of the public CoreMIDI (MIDIServices.h, MIDISetup.h) API that the applications of the apps repository use, written from the documented API (Apple's header is not
 * open).  The implementation is the Mac's framework that dyld loads at run time; every signature here must be the documented one.  Only what an application uses is declared. */
#import <CoreFoundation/CoreFoundation.h>
typedef UInt32 MIDIObjectRef;
typedef MIDIObjectRef MIDIDeviceRef;
typedef MIDIObjectRef MIDIEntityRef;
typedef MIDIObjectRef MIDIEndpointRef;
typedef unsigned long ItemCount;
extern const CFStringRef kMIDIPropertyName, kMIDIPropertyManufacturer, kMIDIPropertyModel, kMIDIPropertyUniqueID, kMIDIPropertyDisplayName;
ItemCount MIDIGetNumberOfDevices(void);
MIDIDeviceRef MIDIGetDevice(ItemCount deviceIndex0);
ItemCount MIDIDeviceGetNumberOfEntities(MIDIDeviceRef device);
MIDIEntityRef MIDIDeviceGetEntity(MIDIDeviceRef device, ItemCount entityIndex0);
ItemCount MIDIEntityGetNumberOfSources(MIDIEntityRef entity);
ItemCount MIDIEntityGetNumberOfDestinations(MIDIEntityRef entity);
OSStatus MIDIObjectGetStringProperty(MIDIObjectRef obj, CFStringRef propertyID, CFStringRef *str);
