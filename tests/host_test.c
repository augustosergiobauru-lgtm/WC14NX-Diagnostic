#include "diagnostic.h"
#include <stdio.h>
static void report(const char *name, int ok) {
    printf("%s %s\n", ok ? "PASS" : "FAIL", name);
}
int main(void) {
    diag_result r = diag_run(report);
    printf("%u passed, %u failed (host only)\n", r.passed, r.failed);
    return r.failed ? 1 : 0;
}
