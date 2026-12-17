--- src/SystemSignal.cpp.orig
+++ src/SystemSignal.cpp
@@ -200,7 +200,12 @@
     if (sig == SIGURG) {
         sigval sv;
         sv.sival_int = val;
+#ifdef __DragonFly__
+        (void)sv; // no sigqueue(): the value is lost
+        if (::kill(pid, sig) < 0) {
+#else
         if (::sigqueue(pid, sig, sv) < 0) {
+#endif
             qWarning() << Q_FUNC_INFO << "sigqueue" << ::strerror(errno);
             return false;
         }
@@ -223,7 +228,9 @@
         if ((!ignore_uid && info->si_uid != my_uid) || (check_pid && info->si_pid != check_pid))
             return;
         signum = info->si_signo;
-#ifdef Q_OS_FREEBSD
+#if defined(__DragonFly__)
+        sigval = info->si_value.sival_int;
+#elif defined(Q_OS_FREEBSD)
         sigval = info->si_mqd;
 #else
         sigval = info->si_int;
