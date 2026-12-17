--- libs/librepcb/core/systeminfo.cpp.orig
+++ libs/librepcb/core/systeminfo.cpp
@@ -46,7 +46,7 @@
 #if defined(Q_OS_SOLARIS)
 #include <libproc.h>
 #endif
-#if defined(Q_OS_OPENBSD) || defined(Q_OS_FREEBSD)
+#if defined(Q_OS_OPENBSD) || defined(Q_OS_FREEBSD) || defined(Q_OS_DRAGONFLY)
 #include <sys/sysctl.h>
 #endif
 #elif defined(Q_OS_WIN32) || defined(Q_OS_WIN64)  // Windows
@@ -271,7 +271,7 @@
     throw RuntimeError(__FILE__, __LINE__,
                        tr("proc_name() failed with error %1.").arg(errno));
   }
-#elif defined(Q_OS_FREEBSD)
+#elif defined(Q_OS_FREEBSD) || defined(Q_OS_DRAGONFLY)
   char pathbuf[PATH_MAX] = {
       0,
   };
