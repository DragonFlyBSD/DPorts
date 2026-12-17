--- src/utils.c.orig
+++ src/utils.c
@@ -37,7 +37,7 @@
 #include <sys/wait.h>
 #include <unistd.h>
 
-#if defined(__FreeBSD__)
+#if defined(__FreeBSD__) || defined(__DragonFly__)
 #include <sys/sysctl.h>
 #include <sys/types.h>
 #endif
@@ -377,7 +377,7 @@
 
   if (localtime_r (epoch_time, &tm) == NULL)
     return NULL;
-#ifdef __FreeBSD__
+#if defined(__FreeBSD__) || defined(__DragonFly__)
   if (tm.tm_gmtoff == 0)
 #else
   if (timezone == 0)
@@ -1023,7 +1023,19 @@
 {
   uint64_t retval;
 
-#if defined(__FreeBSD__)
+#if defined(__DragonFly__)
+  /* No _SC_AVPHYS_PAGES; v_free_count is a long, v_page_size a u_int. */
+  long npages = 0;
+  u_int pagesize = 0;
+  size_t len;
+
+  len = sizeof(npages);
+  sysctlbyname("vm.stats.vm.v_free_count", &npages, &len, NULL, 0);
+  len = sizeof(pagesize);
+  sysctlbyname("vm.stats.vm.v_page_size", &pagesize, &len, NULL, 0);
+
+  retval = (uint64_t)npages * pagesize;
+#elif defined(__FreeBSD__)
   uint64_t npages, pagesize;
   size_t npages_len = sizeof(npages);
   size_t pagesize_len = sizeof(pagesize);
