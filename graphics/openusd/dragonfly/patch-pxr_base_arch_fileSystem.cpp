--- pxr/base/arch/fileSystem.cpp.orig
+++ pxr/base/arch/fileSystem.cpp
@@ -45,6 +45,9 @@
 #include <unistd.h>
 #endif
 
+#if defined(__DragonFly__)
+#include <sys/param.h>
+#endif
 #if defined(ARCH_OS_FREEBSD)
 #include <sys/types.h>
 #include <sys/sysctl.h>
@@ -542,6 +545,14 @@
         buf, sizeof(buf));
     if (r != -1) {
         result.assign(buf, buf + r);
+    }
+    return result;
+#elif defined(__DragonFly__)
+    // No KERN_PROC_FILEDESC here; F_GETPATH as on macOS.
+    string result;
+    char buf[MAXPATHLEN];
+    if (fcntl(fileno(file), F_GETPATH, buf) != -1) {
+        result = buf;
     }
     return result;
 #elif defined (ARCH_OS_DARWIN)
