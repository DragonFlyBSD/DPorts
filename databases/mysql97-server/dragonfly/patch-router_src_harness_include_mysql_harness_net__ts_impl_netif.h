--- router/src/harness/include/mysql/harness/net_ts/impl/netif.h.orig
+++ router/src/harness/include/mysql/harness/net_ts/impl/netif.h
@@ -34,7 +34,7 @@
 #include <string_view>
 
 #if defined(__linux__) || defined(__FreeBSD__) || defined(__APPLE__) || \
-    defined(__sun__)
+    defined(__sun__) || defined(__DragonFly__)
 #define HAVE_IFADDRS_H
 #endif
 
