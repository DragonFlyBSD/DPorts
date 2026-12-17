--- src/Compositor.cpp.orig
+++ src/Compositor.cpp
@@ -74,7 +74,9 @@
 #include <sys/stat.h>
 #include <sys/resource.h>
 #include <sys/ioctl.h>
+#ifndef __DragonFly__
 #include <malloc.h>
+#endif
 #include <unistd.h>
 #include <xf86drm.h>
 
