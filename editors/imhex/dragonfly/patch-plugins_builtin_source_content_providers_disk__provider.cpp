--- plugins/builtin/source/content/providers/disk_provider.cpp.orig
+++ plugins/builtin/source/content/providers/disk_provider.cpp
@@ -47,6 +47,10 @@
 
 #if defined(OS_LINUX) && !defined(OS_FREEBSD)
     #define lseek lseek64
+#elif defined(__DragonFly__)
+    // sys/disk.h is kernel-only here; the DIOCG* ioctls live in sys/diskslice.h.
+    #include <sys/diskslice.h>
+    #define DEFAULT_SECTOR_SIZE 512
 #elif defined(OS_FREEBSD)
     #include <sys/disk.h>
     #define DEFAULT_SECTOR_SIZE 512
