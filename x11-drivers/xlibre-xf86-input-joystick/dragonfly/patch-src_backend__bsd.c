--- src/backend_bsd.c.orig
+++ src/backend_bsd.c
@@ -40,8 +40,16 @@
 #include <xf86_OSproc.h>
 
 #include <usbhid.h>
+#ifdef __DragonFly__
+#include <bus/u4b/usb.h>
+#include <bus/u4b/usbhid.h>
+#ifdef HAVE_BUS_U4B_USB_IOCTL_H
+    #include <bus/u4b/usb_ioctl.h>
+#endif
+#else
 #include <dev/usb/usb.h>
 #include <dev/usb/usbhid.h>
+#endif
 #ifdef HAVE_DEV_HID_HID_H
     #include <dev/hid/hid.h>
 #endif
