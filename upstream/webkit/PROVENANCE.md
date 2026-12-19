# WebKit public Cocoa API headers

* What: the public headers of the WebKit framework (`WKWebView.h`, `WKWebViewConfiguration.h`, `WKNavigationDelegate.h`, `WKDownload.h`, ... and the umbrella `WebKit.h`, `WKFoundation.h`), unmodified, laid out as `WebKit/<header>` so that `#import <WebKit/WebKit.h>` finds them.  Private and internal headers (`*Private.h`, `*Internal.h`, `_WK*`) are not copied.
* Where from: https://github.com/WebKit/WebKit, commit `8be3ce5b7090478b7185ade40ca1bcb04a1e7a40` (2026-12-18), directories `Source/WebKit/UIProcess/API/Cocoa` and `Source/WebKit/Shared/API/Cocoa`.
* Licence: BSD-2-Clause (each file carries Apple's notice, kept).
* Used for: the Mach-O build of the apps (`apps/common/build-bsd-generic.sh`: Pafari, Captive Network Assistant).  Declarations only; the implementation is the Mac's WebKit framework that dyld loads at run time.
