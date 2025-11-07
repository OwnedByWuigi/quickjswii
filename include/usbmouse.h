#ifndef USBMOUSE_H
#define USBMOUSE_H

#include <ogc/usb.h>
#include <ogc/lwp_watchdog.h>

typedef struct {
    s8 dx;
    s8 dy;
    u8 buttons;
} mouse_event;

void usb_mouse_init(void);
void poll_mouse(void);

#endif
