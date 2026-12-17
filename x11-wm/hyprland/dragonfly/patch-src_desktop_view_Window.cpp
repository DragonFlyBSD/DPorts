--- src/desktop/view/Window.cpp.orig
+++ src/desktop/view/Window.cpp
@@ -1326,7 +1326,7 @@
         needle += 512;
     }
     needle += ifs.gcount();
-#elif defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__) || defined(__DragonFly__)
+#elif defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__) // no KERN_PROC_ENV on DragonFly
     int    mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_ENV, sc<int>(PID)};
     size_t len    = 0;
 
