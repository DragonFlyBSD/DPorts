--- src/ipc.c.orig
+++ src/ipc.c
@@ -17,7 +17,7 @@
 
 #include <errno.h>
 #include <sys/sem.h>
-#if defined(__FreeBSD__)
+#if defined(__FreeBSD__) || defined(__DragonFly__)
 #include <sys/time.h>
 #endif
 
@@ -43,14 +43,16 @@
 /**
  * @brief Union type for values of semctl actions
  */
+#ifndef __DragonFly__
 union semun {
   int val;                ///< Value for SETVAL
   struct semid_ds *buf;   ///< Buffer for IPC_STAT, IPC_SET
   unsigned short *array;  ///< Array for GETALL, SETALL
   struct seminfo *__buf;  ///< Buffer for IPC_INFO (Linux-specific)
 };
+#endif
 
-#if defined(__FreeBSD__)
+#if defined(__FreeBSD__) || defined(__DragonFly__)
 /**
  * FreeBSD not support semtimedop function. I have added here an old implementation
  * shared at FreeBSD mail list by Michael B Allen <ioplex at gmail.com>:
@@ -362,7 +364,7 @@
     tv_sec: timeout,
   };
 
-#if defined(__FreeBSD__)
+#if defined(__FreeBSD__) || defined(__DragonFly__)
   ret = _semtimedop (semaphore_set, &op, 1, timeout > 0 ? &ts : NULL);
 #else
   ret = semtimedop (semaphore_set, &op, 1, timeout > 0 ? &ts : NULL);
