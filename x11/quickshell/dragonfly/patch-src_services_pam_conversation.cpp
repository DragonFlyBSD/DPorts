--- src/services/pam/conversation.cpp.orig
+++ src/services/pam/conversation.cpp
@@ -8,7 +8,7 @@
 #include <qtmetamacros.h>
 #include <sys/signal.h>
 #include <sys/wait.h>
-#ifdef __FreeBSD__
+#if defined(__FreeBSD__) || defined(__DragonFly__)
 #include <signal.h>
 #endif
 
