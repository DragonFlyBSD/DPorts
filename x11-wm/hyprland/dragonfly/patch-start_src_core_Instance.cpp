--- start/src/core/Instance.cpp.orig
+++ start/src/core/Instance.cpp
@@ -14,7 +14,7 @@
 
 #if defined(__linux__)
 #include <sys/prctl.h>
-#elif defined(__FreeBSD__)
+#elif defined(__FreeBSD__) || defined(__DragonFly__)
 #include <signal.h>
 #include <sys/procctl.h>
 #endif
@@ -53,7 +53,7 @@
         // Make hyprland die on our SIGKILL
 #if defined(__linux__)
         prctl(PR_SET_PDEATHSIG, SIGKILL);
-#elif defined(__FreeBSD__)
+#elif defined(__FreeBSD__) || defined(__DragonFly__)
         int sig = SIGKILL;
         procctl(P_PID, getpid(), PROC_PDEATHSIG_CTL, &sig);
 #endif
