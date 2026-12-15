#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <switch.h>

static const uint8_t UBIART_IPK_MAGIC[4] = {0x50, 0xEC, 0x12, 0xBA};
static const char* IPK_PATH = "sdmc:/switch/RaymanOrigins/bundle_PC.ipk";

int main(int argc, char* argv[]) {
    consoleInit(NULL);

    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);

    printf("\x1b[1;33m=================================================\x1b[0m\n");
    printf("\x1b[1;33m   Rayman Origins NX - Bootstrap Loader (v0.1)   \x1b[0m\n");
    printf("\x1b[1;33m=================================================\x1b[0m\n\n");

    printf("[INFO] Checking for game archive at:\n       %s\n\n", IPK_PATH);

    FILE* fp = fopen(IPK_PATH, "rb");
    if (!fp) {
        printf("\x1b[1;31m[ERROR] bundle_PC.ipk not found!\x1b[0m\n");
        printf("Please copy bundle_PC.ipk from your PC version into:\n");
        printf("sdmc:/switch/RaymanOrigins/bundle_PC.ipk\n\n");
    } else {
        uint8_t magic[4] = {0};
        size_t read_bytes = fread(magic, 1, 4, fp);

        fseek(fp, 0, SEEK_END);
        long file_size = ftell(fp);
        fclose(fp);

        if (read_bytes == 4 && memcmp(magic, UBIART_IPK_MAGIC, 4) == 0) {
            printf("\x1b[1;32m[OK] Valid UbiArt IPK archive detected!\x1b[0m\n");
            printf("[INFO] Archive size: %.2f MB\n", (double)file_size / (1024.0 * 1024.0));
            printf("[INFO] Ready for static recompilation entry point.\n\n");
        } else {
            printf("\x1b[1;31m[ERROR] Invalid IPK header (expected UbiArt magic).\x1b[0m\n\n");
        }
    }

    printf("Press [+] (PLUS) to exit to Homebrew Menu.\n");

    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 kDown = padGetButtonsDown(&pad);

        if (kDown & HidNpadButton_Plus) {
            break;
        }

        consoleUpdate(NULL);
    }

    consoleExit(NULL);
    return 0;
}
