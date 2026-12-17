--- deps/QuickJS/quickjs-libc.c.orig
+++ deps/QuickJS/quickjs-libc.c
@@ -45,7 +45,7 @@
 #include <termios.h>
 #include <sys/ioctl.h>
 #include <sys/wait.h>
-#if defined(__APPLE__) || defined(__FreeBSD__)
+#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__DragonFly__)
 typedef sig_t sighandler_t;
 #elif defined(__HAIKU__)
 typedef __sighandler_t sighandler_t;
