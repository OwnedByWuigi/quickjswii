#include <gccore.h>
#include <wiiuse/wpad.h>
#include <fat.h>
#include <ogc/usbkeyboard.h>
#include <ogc/usb.h>
#include <stdio.h>
#include <stdlib.h>
#include "quickjs.h"
#include "usbmouse.h"

static void *xfb;
static GXRModeObj *rmode;

void init_video() {
    VIDEO_Init();
    rmode = VIDEO_GetPreferredMode(NULL);
    xfb = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));
    console_init(xfb, 20, 20, rmode->fbWidth, rmode->xfbHeight, rmode->fbWidth*VI_DISPLAY_PIX_SZ);
    VIDEO_Configure(rmode);
    VIDEO_SetNextFramebuffer(xfb);
    VIDEO_SetBlack(FALSE);
    VIDEO_Flush();
    VIDEO_WaitVSync();
    if (rmode->viTVMode & VI_NON_INTERLACE) VIDEO_WaitVSync();
}

void init_input() {
    WPAD_Init();
    USB_Keyboard_Init();
    usb_mouse_init();
}

void poll_keyboard() {
    struct keyboard_event ke;
    while (USB_Keyboard_GetEvent(&ke)) {
        if (ke.type == KEYBOARD_PRESSED) {
            printf("Key: %c (%d)\n", (char)ke.symbol, ke.symbol);
        }
    }
}

int main(int argc, char **argv) {
    init_video();
    fatInitDefault();
    init_input();

    printf("QuickJS Wii starting...\n");

    JSRuntime *rt = JS_NewRuntime();
    JSContext *ctx = JS_NewContext(rt);

    FILE *f = fopen("sd:/script.js", "r");
    if (!f) {
        printf("No script found at sd:/script.js\n");
        return 1;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);
    char *buf = malloc(size + 1);
    fread(buf, 1, size, f);
    buf[size] = 0;
    fclose(f);

    JSValue val = JS_Eval(ctx, buf, size, "script.js", JS_EVAL_TYPE_GLOBAL);

    if (JS_IsException(val)) {
        JSValue exc = JS_GetException(ctx);
        const char *err = JS_ToCString(ctx, exc);
        printf("JS Error: %s\n", err);
        JS_FreeCString(ctx, err);
        JS_FreeValue(ctx, exc);
    }

    JS_FreeValue(ctx, val);
    free(buf);

    printf("Press HOME to exit.\n");

    while (1) {
        WPAD_ScanPads();
        if (WPAD_ButtonsDown(0) & WPAD_BUTTON_HOME)
            break;
        poll_keyboard();
        poll_mouse();
        VIDEO_WaitVSync();
    }

    JS_FreeContext(ctx);
    JS_FreeRuntime(rt);
    return 0;
}
