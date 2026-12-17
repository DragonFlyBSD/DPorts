--- components/library_mysys/my_system_api/my_system_api_freebsd.cc.orig
+++ components/library_mysys/my_system_api/my_system_api_freebsd.cc
@@ -24,8 +24,12 @@
 #include <cstdint>
 
 #include <unistd.h>  // getpid
+#ifdef __DragonFly__
+#include <sched.h>  // cpu_set_t, sched_getaffinity
+#else
 /* sys/cpuset.h requires sys/types.h which is included in unistd.h */
 #include <sys/cpuset.h>  // cpuset_t
+#endif
 #include <sys/sysctl.h>  // sysctlbyname
 
 #include "my_system_api.h"
@@ -38,12 +42,20 @@
 */
 
 uint32_t num_vcpus_using_affinity() {
+#ifdef __DragonFly__
+  cpu_set_t cs;
+  CPU_ZERO(&cs);
+  if (sched_getaffinity(getpid(), sizeof(cs), &cs) != 0) {
+    return 0;
+  }
+#else
   cpuset_t cs;
   CPU_ZERO(&cs);
   if (cpuset_getaffinity(CPU_LEVEL_WHICH, CPU_WHICH_PID, getpid(), sizeof(cs),
                          &cs) != 0) {
     return 0;
   }
+#endif
   return CPU_COUNT(&cs);
 }
 
