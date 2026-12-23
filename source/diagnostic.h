#ifndef WC14NX_DIAGNOSTIC_H
#define WC14NX_DIAGNOSTIC_H
#include <stddef.h>
#include <stdint.h>
typedef struct { unsigned passed; unsigned failed; } diag_result;
typedef void (*diag_report)(const char *name, int ok);
diag_result diag_run(diag_report report);
#endif
