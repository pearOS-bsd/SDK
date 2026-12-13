/* <servers/bootstrap.h> for the wsbsd SDK. */
#ifndef WSBSD_BOOTSTRAP_H
#define WSBSD_BOOTSTRAP_H
#include <mach/mach.h>
#define BOOTSTRAP_SUCCESS 0
#define BOOTSTRAP_UNKNOWN_SERVICE 1102
#ifdef __APPLE__
/* A Mach-O program (the apps built on FreeBSD that run on Apple's libraries under darwinator): the declarations of the Mac's header, the calls go to Apple's libxpc, which
 * talks to launchd (github.com/pearOS-bsd/d).  The stubs below were used here too: the Dock never checked in com.apple.dock.server, so no application could reach it
 * (Command-M did nothing). */
typedef char name_t[128];
extern mach_port_t bootstrap_port;
kern_return_t bootstrap_look_up(mach_port_t bp, const name_t service_name, mach_port_t *sp);
kern_return_t bootstrap_check_in(mach_port_t bp, const name_t service_name, mach_port_t *sp);
#else
/* FreeBSD (ELF) builds: no launchd, no bootstrap ports. */
static mach_port_t bootstrap_port = MACH_PORT_NULL;
static inline kern_return_t bootstrap_look_up(mach_port_t b, const char *n, mach_port_t *p) { (void)b; (void)n; if (p) *p = MACH_PORT_NULL; return BOOTSTRAP_UNKNOWN_SERVICE; }
static inline kern_return_t bootstrap_check_in(mach_port_t b, const char *n, mach_port_t *p) { (void)b; (void)n; if (p) *p = MACH_PORT_NULL; return BOOTSTRAP_UNKNOWN_SERVICE; }
#endif
#endif
