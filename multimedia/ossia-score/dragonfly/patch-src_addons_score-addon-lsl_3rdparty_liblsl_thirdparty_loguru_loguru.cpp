--- src/addons/score-addon-lsl/3rdparty/liblsl/thirdparty/loguru/loguru.cpp.orig
+++ src/addons/score-addon-lsl/3rdparty/liblsl/thirdparty/loguru/loguru.cpp
@@ -1101,6 +1101,8 @@
 			#elif defined(__FreeBSD__)
 				long thread_id;
 				(void)thr_self(&thread_id);
+			#elif defined(__DragonFly__)
+				uint64_t thread_id = lwp_gettid();
 			#elif LOGURU_PTHREADS
 				uint64_t thread_id = pthread_self();
 			#else
