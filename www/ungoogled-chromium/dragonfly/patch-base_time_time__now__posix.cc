--- base/time/time_now_posix.cc.orig
+++ base/time/time_now_posix.cc
@@ -151,7 +151,11 @@
 // ChromeOS, and Android). Apple platforms use an alternate implementation in
 // time_apple.mm.
 time_internal::RealTicks RealTicksNowIgnoringOverride() {
+#if defined(__DragonFly__)
+  return time_internal::RealTicks() + Microseconds(ClockNow(CLOCK_UPTIME));
+#else
   return time_internal::RealTicks() + Microseconds(ClockNow(CLOCK_BOOTTIME));
+#endif
 }
 }  // namespace subtle
 
