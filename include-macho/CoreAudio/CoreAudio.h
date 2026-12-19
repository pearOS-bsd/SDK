/* <CoreAudio/CoreAudio.h> for the Mach-O build: HAND-WRITTEN declarations of the public CoreAudio (AudioHardware.h, CoreAudioTypes.h) API that the applications of the apps repository use, written from the documented API (Apple's header is not
 * open).  The implementation is the Mac's framework that dyld loads at run time; every signature here must be the documented one.  Only what an application uses is declared. */
#import <CoreFoundation/CoreFoundation.h>
typedef UInt32 AudioObjectID;
typedef UInt32 AudioClassID;
typedef UInt32 AudioObjectPropertySelector;
typedef UInt32 AudioObjectPropertyScope;
typedef UInt32 AudioObjectPropertyElement;
typedef UInt32 AudioDeviceID;
typedef UInt32 AudioFormatID;
typedef struct AudioObjectPropertyAddress { AudioObjectPropertySelector mSelector; AudioObjectPropertyScope mScope; AudioObjectPropertyElement mElement; } AudioObjectPropertyAddress;
typedef struct AudioValueRange { Float64 mMinimum; Float64 mMaximum; } AudioValueRange;
typedef struct AudioBuffer { UInt32 mNumberChannels; UInt32 mDataByteSize; void *mData; } AudioBuffer;
typedef struct AudioBufferList { UInt32 mNumberBuffers; AudioBuffer mBuffers[1]; } AudioBufferList;
enum { kAudioObjectUnknown = 0, kAudioObjectSystemObject = 1 };
enum { kAudioObjectPropertyScopeGlobal = 'glob', kAudioObjectPropertyScopeInput = 'inpt', kAudioObjectPropertyScopeOutput = 'outp', kAudioObjectPropertyScopePlayThrough = 'ptru' };
enum { kAudioObjectPropertyElementMain = 0, kAudioObjectPropertyElementMaster = 0 };
enum { kAudioObjectPropertyName = 'lnam', kAudioObjectPropertyManufacturer = 'lmak' };
enum { kAudioHardwarePropertyDevices = 'dev#', kAudioHardwarePropertyDefaultInputDevice = 'dIn ', kAudioHardwarePropertyDefaultOutputDevice = 'dOut', kAudioHardwarePropertyDefaultSystemOutputDevice = 'sOut' };
enum { kAudioDevicePropertyVolumeScalar = 'volm', kAudioDevicePropertyVolumeDecibels = 'vold', kAudioDevicePropertyMute = 'mute', kAudioDevicePropertyNominalSampleRate = 'nsrt',
	kAudioDevicePropertyAvailableNominalSampleRates = 'nsr#', kAudioDevicePropertyStreamConfiguration = 'slay', kAudioDevicePropertyDeviceUID = 'uid ' };
enum { kAudioFormatLinearPCM = 'lpcm', kAudioFormatMPEG4AAC = 'aac ', kAudioFormatAppleLossless = 'alac' };
OSStatus AudioObjectGetPropertyData(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, UInt32 inQualifierDataSize, const void *inQualifierData, UInt32 *ioDataSize, void *outData);
OSStatus AudioObjectSetPropertyData(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, UInt32 inQualifierDataSize, const void *inQualifierData, UInt32 inDataSize, const void *inData);
OSStatus AudioObjectGetPropertyDataSize(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, UInt32 inQualifierDataSize, const void *inQualifierData, UInt32 *outDataSize);
Boolean AudioObjectHasProperty(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress);
OSStatus AudioObjectIsPropertySettable(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, Boolean *outIsSettable);
