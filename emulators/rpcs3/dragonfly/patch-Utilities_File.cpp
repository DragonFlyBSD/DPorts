--- Utilities/File.cpp.orig
+++ Utilities/File.cpp
@@ -170,7 +170,11 @@
 #include <linux/fs.h>
 #else
 #include <fstream>
+#ifdef __DragonFly__
+#include <sys/diskslice.h>
+#else
 #include <sys/disk.h>
+#endif
 #include <sys/param.h>
 #include <sys/mount.h>
 #endif
