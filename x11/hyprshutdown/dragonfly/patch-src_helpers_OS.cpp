--- src/helpers/OS.cpp.orig
+++ src/helpers/OS.cpp
@@ -55,7 +55,9 @@
     if (len == 0)
         return "";
 
-#if defined(__FreeBSD__) || defined(__DragonFly__)
+#if defined(__DragonFly__)
+    return kp.kp_comm;
+#elif defined(__FreeBSD__)
     return kp.ki_comm;
 #elif defined(__NetBSD__) || defined(__OpenBSD__)
     return kp.p_comm;
@@ -76,21 +78,29 @@
     std::vector<int64_t> pids;
 
 #if defined(KERN_PROC_PID)
+#if defined(__DragonFly__)
+    int                     mib[3] = {CTL_KERN, KERN_PROC, KERN_PROC_ALL};
+#else
     int                     mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PROC, 0};
+#endif
     size_t                  len    = 0;
     std::vector<kinfo_proc> procs;
 
-    if (sysctl(mib, 4, nullptr, &len, nullptr, 0) == -1)
+    if (sysctl(mib, sizeof(mib) / sizeof(mib[0]), nullptr, &len, nullptr, 0) == -1)
         return {};
 
     procs.resize(len / sizeof(kinfo_proc));
 
-    if (sysctl(mib, 4, procs.data(), &len, nullptr, 0) == -1)
+    if (sysctl(mib, sizeof(mib) / sizeof(mib[0]), procs.data(), &len, nullptr, 0) == -1)
         return {};
 
     pids.reserve(procs.size());
     for (const auto& p : procs) {
+#if defined(__DragonFly__)
+        pids.emplace_back(p.kp_pid);
+#else
         pids.emplace_back(p.ki_pid);
+#endif
     }
 #else
     std::error_code ec;
