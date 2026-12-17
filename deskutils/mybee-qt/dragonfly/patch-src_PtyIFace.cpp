--- src/PtyIFace.cpp.orig
+++ src/PtyIFace.cpp
@@ -37,7 +37,7 @@
 #include <pty.h>
 #elif defined(Q_OS_MAC)
 #include <util.h>
-#elif defined(Q_OS_FREEBSD)
+#elif defined(Q_OS_FREEBSD) || defined(__DragonFly__)
 #include <termios.h>
 #include <libutil.h>
 #endif
