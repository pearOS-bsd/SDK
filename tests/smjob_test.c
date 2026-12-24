/* The ServiceManagement stand-ins of the GNUstep path (src/ServiceManagement.c): they build against gnustep-corebase's CoreFoundation and answer that no helper can be installed. */
#include <ServiceManagement/ServiceManagement.h>
#include <stdio.h>

int main(void)
{
	CFErrorRef e = (CFErrorRef)1;
	int ok = !SMJobBless(NULL, NULL, NULL, &e) && e == NULL;
	e = (CFErrorRef)1;
	ok = ok && !SMJobRemove(NULL, NULL, NULL, 0, &e) && e == NULL && SMJobCopyDictionary(NULL, NULL) == NULL;
	puts(ok ? "ok" : "FAIL");
	return !ok;
}
