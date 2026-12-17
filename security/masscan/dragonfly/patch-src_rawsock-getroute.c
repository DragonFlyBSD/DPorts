--- src/rawsock-getroute.c.orig
+++ src/rawsock-getroute.c
@@ -10,7 +10,7 @@
 #include "massip-parse.h"
 #include "logger.h"
 
-#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__) || defined(__sun__)
+#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__DragonFly__) || defined(__NetBSD__) || defined(__OpenBSD__) || defined(__sun__)
 #include <unistd.h>
 #include <sys/socket.h>
 #include <net/route.h>
@@ -24,6 +24,8 @@
 # define ROUNDUP(a)           ROUNDUP2((a), sizeof(int))
 #elif defined(__NetBSD__)
 # define ROUNDUP(a)           ROUNDUP2((a), sizeof(uint64_t))
+#elif defined(__DragonFly__)
+# define ROUNDUP(a)           ROUNDUP2((a), sizeof(long))
 #elif defined(__FreeBSD__)
 # define ROUNDUP(a)           ROUNDUP2((a), sizeof(int))
 #elif defined(__OpenBSD__)
