#include <switch.h>
#include <stdio.h>
#include "diagnostic.h"

static void report(const char *name, int ok) {
    printf("[%s] %s\n", ok ? "OK" : "FALHA", name);
}

int main(void) {
    consoleInit(NULL);
    PadState pad;
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&pad);
    puts("WC14NX - Diagnostico independente v0.1");
    puts("Sem jogo, sem rede, sem gravacao no SD.\n");
#if defined(__aarch64__)
    puts("Arquitetura compilada: ARM64");
#else
    puts("ERRO: arquitetura inesperada");
#endif
    diag_result r = diag_run(report);
    printf("\nResultado: %u OK / %u falhas.\n", r.passed, r.failed);
    puts("Pressione A para testar controle.");
    puts("Pressione + para fechar.");
    consoleUpdate(NULL);

    int control_ok = 0;
    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 pressed = padGetButtonsDown(&pad);
        if (pressed & HidNpadButton_Plus) break;
        if ((pressed & HidNpadButton_A) && !control_ok) {
            control_ok = 1;
            puts("[OK] Controle reconhecido.");
        }
        consoleUpdate(NULL);
    }
    consoleExit(NULL);
    return 0;
}
