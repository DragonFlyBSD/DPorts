--- src/baconfig.h.orig
+++ src/baconfig.h
@@ -163,6 +163,10 @@
       #define N_(s) (s)
    #endif /* N_ */
 #else /* !ENABLE_NLS */
+#ifdef __DragonFly__
+   /* regex.h includes locale.h: declare setlocale() before the macro below. */
+   #include <locale.h>
+#endif
    #undef _
    #undef N_
    #undef textdomain
