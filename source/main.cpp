#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <switch.h>

// Флаг готовности рекомпилированного ядра (разработчики переключат на true после переноса WinMain)
#define RECOMP_CORE_READY false

static const uint8_t UBIART_IPK_MAGIC[4] = {0x50, 0xEC, 0x12, 0xBA};
static const char* IPK_PATH = "sdmc:/switch/RaymanOrigins/bundle_PC.ipk";

static bool check_ipk(void) {
    FILE* fp = fopen(IPK_PATH, "rb");
    if (!fp) return false;

    uint8_t magic[4] = {0};
    size_t read_bytes = fread(magic, 1, 4, fp);
    fclose(fp);

    return (read_bytes == 4 && memcmp(magic, UBIART_IPK_MAGIC, 4) == 0);
}

int main(int argc, char* argv[]) {
    // Выход сразу, если нет bundle_PC.ipk или ещё не подключён рекомпилированный код игры
    if (!check_ipk() || !RECOMP_CORE_READY) {
        return 1;
    }

    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);

    while (appletMainLoop()) {
        padUpdate(&pad);
        if (padGetButtonsDown(&pad) & HidNpadButton_Plus) {
            break;
        }
        svcSleepThread(16666666ULL); // 60 FPS
    }

    return 0;
}
