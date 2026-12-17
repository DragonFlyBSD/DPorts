--- src/utils/audio.c.orig	2026-11-30 03:00:00 UTC
+++ src/utils/audio.c
@@ -437,7 +437,7 @@
   num_cores = (int) sysinfo.dwNumberOfProcessors;
 #endif
 
-#if defined(__linux__) || defined(__APPLE__)
+#if defined(__linux__) || defined(__APPLE__) || defined(__DragonFly__)
   num_cores = (int) sysconf (_SC_NPROCESSORS_ONLN);
 #endif
 
