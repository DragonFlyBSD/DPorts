--- src/common/proctitle.c.orig
+++ src/common/proctitle.c
@@ -112,6 +112,11 @@
 # endif
 #endif
 
+#ifdef __DragonFly__
+# undef SPT_TYPE
+# define SPT_TYPE	SPT_BUILTIN	/* setproctitle is in libc */
+#endif
+
 #ifdef __GNU_HURD__
 # define SPT_TYPE	SPT_CHANGEARGV
 #endif /* GNU */
