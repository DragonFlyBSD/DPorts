--- rpcs3/Emu/Cell/lv2/sys_rsxaudio.cpp.orig
+++ rpcs3/Emu/Cell/lv2/sys_rsxaudio.cpp
@@ -2017,7 +2017,12 @@
 	const itimerspec tspec = {{}, { secs, nsecs }};
 	ensure(timerfd_settime(timer_handle, 0, &tspec, nullptr) == 0);
 #elif defined(BSD) || defined(__APPLE__)
+#ifdef __DragonFly__
+	// EVFILT_TIMER counts milliseconds only
+	handle[TIMER_ID].data = std::max<u64>((interval + 500) / 1000, 1);
+#else
 	handle[TIMER_ID].data = interval * 1000;
+#endif
 	if (interval)
 	{
 		handle[TIMER_ID].flags = (handle[TIMER_ID].flags & ~EV_DISABLE) | EV_ENABLE;
@@ -2099,6 +2104,8 @@
 
 #if defined(__APPLE__)
 	static constexpr unsigned int TMR_CFG = NOTE_NSECONDS | NOTE_CRITICAL;
+#elif defined(__DragonFly__)
+	static constexpr unsigned int TMR_CFG = 0;
 #else
 	static constexpr unsigned int TMR_CFG = NOTE_NSECONDS;
 #endif
