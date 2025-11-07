#include "usbmouse.h"
#include <stdio.h>

#define USB_MOUSE_VID 0x046D // Logitech example VID
#define USB_MOUSE_PID 0xC016 // Logitech generic mouse PID

static usb_device_entry mouse_entry;
static s32 mouse_fd = -1;
static u8 buffer[4];

void usb_mouse_init(void) {
    s32 ret;
    usb_device_entry dev_entry;
    u8 device_count;

    ret = USB_Initialize();
    if (ret < 0) {
        printf("USB init failed: %d\n", ret);
        return;
    }

    ret = USB_GetDeviceList(&dev_entry, 1, &device_count);
    if (ret < 0 || device_count == 0) {
        printf("No USB devices found.\n");
        return;
    }

    ret = USB_OpenDevice(USB_MOUSE_VID, USB_MOUSE_PID, &mouse_fd);
    if (ret < 0) {
        printf("No mouse found or failed to open.\n");
        return;
    }

    printf("USB mouse initialized.\n");
}

void poll_mouse(void) {
    if (mouse_fd < 0) return;

    s32 len = USB_ReadIntrMsg(mouse_fd, 0x81, 4, buffer);
    if (len == 4) {
        mouse_event evt;
        evt.buttons = buffer[0];
        evt.dx = (s8)buffer[1];
        evt.dy = (s8)buffer[2];
        printf("Mouse dx:%d dy:%d buttons:%02X\n", evt.dx, evt.dy, evt.buttons);
    }
}
