/* ---- ServiceManagement: no launchd, so no helper can be installed ---- */
#include <ServiceManagement/ServiceManagement.h>
Boolean SMJobBless(CFStringRef d, CFStringRef l, AuthorizationRef a, CFErrorRef *e) { (void)d; (void)l; (void)a; if (e) *e = NULL; return false; }
CFDictionaryRef SMJobCopyDictionary(CFStringRef d, CFStringRef l) { (void)d; (void)l; return NULL; }
Boolean SMJobRemove(CFStringRef d, CFStringRef l, AuthorizationRef a, Boolean w, CFErrorRef *e) { (void)d; (void)l; (void)a; (void)w; if (e) *e = NULL; return false; }
