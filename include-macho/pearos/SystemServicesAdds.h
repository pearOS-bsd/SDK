/* <pearos/SystemServicesAdds.h>: HAND-WRITTEN declarations of the public API of TextInputSources (HIToolbox), ColorSync (ApplicationServices) and DictionaryServices (CoreServices) that the applications of the apps repository use, written from the documented API (Apple's header is not open).  The implementation
 * is the Mac's framework that dyld loads at run time; every signature here must be the documented one. */
#import <CoreFoundation/CoreFoundation.h>
typedef struct __TISInputSource *TISInputSourceRef;
extern const CFStringRef kTISPropertyInputSourceCategory, kTISPropertyInputSourceType, kTISPropertyInputSourceID, kTISPropertyBundleID, kTISPropertyInputModeID, kTISPropertyLocalizedName,
	kTISPropertyInputSourceLanguages, kTISPropertyInputSourceIsEnabled, kTISPropertyInputSourceIsEnableCapable, kTISPropertyInputSourceIsSelectCapable, kTISPropertyInputSourceIsSelected,
	kTISCategoryKeyboardInputSource, kTISCategoryPaletteInputSource, kTISCategoryInkInputSource, kTISNotifySelectedKeyboardInputSourceChanged, kTISNotifyEnabledKeyboardInputSourcesChanged;
CFArrayRef TISCreateInputSourceList(CFDictionaryRef properties, Boolean includeAllInstalled);
void *TISGetInputSourceProperty(TISInputSourceRef inputSource, CFStringRef propertyKey);
OSStatus TISEnableInputSource(TISInputSourceRef inputSource);
OSStatus TISSelectInputSource(TISInputSourceRef inputSource);
OSStatus TISDisableInputSource(TISInputSourceRef inputSource);
typedef struct CF_BRIDGED_TYPE(id) __ColorSyncProfile *ColorSyncProfileRef;
typedef bool (*ColorSyncProfileIterateCallback)(CFDictionaryRef profileInfo, void *userInfo);
typedef bool (*ColorSyncDeviceProfileIterateCallback)(CFDictionaryRef colorSyncDeviceProfileInfo, void *userInfo);
extern const CFStringRef kColorSyncProfileURL, kColorSyncProfileDescription, kColorSyncDeviceDescription, kColorSyncDeviceID, kColorSyncDeviceClass, kColorSyncProfileUserScope, kColorSyncProfileHostScope;
ColorSyncProfileRef ColorSyncProfileCreateWithURL(CFURLRef url, CFErrorRef *error);
bool ColorSyncProfileVerify(ColorSyncProfileRef prof, CFErrorRef *errors, CFErrorRef *warnings);
void ColorSyncIterateInstalledProfiles(ColorSyncProfileIterateCallback callBack, uint32_t *seed, void *userInfo, CFErrorRef *error);
void ColorSyncIterateDeviceProfiles(ColorSyncDeviceProfileIterateCallback callBack, void *userInfo);
typedef const struct __DCSDictionary *DCSDictionaryRef;
