--- src/network/nm/utils.cpp.orig
+++ src/network/nm/utils.cpp
@@ -527,7 +527,11 @@
 
 // NOLINTBEGIN
 QDateTime clockBootTimeToDateTime(qint64 clockBootTime) {
+#ifdef __DragonFly__
+	clockid_t clkId = CLOCK_MONOTONIC;
+#else
 	clockid_t clkId = CLOCK_BOOTTIME;
+#endif
 	struct timespec tp {};
 
 	const QDateTime now = QDateTime::currentDateTime();
