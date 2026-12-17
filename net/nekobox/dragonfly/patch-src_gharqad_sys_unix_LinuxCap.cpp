--- src/gharqad/sys/unix/LinuxCap.cpp.orig
+++ src/gharqad/sys/unix/LinuxCap.cpp
@@ -8,7 +8,9 @@
 
 #include <sys/stat.h>
 #include <sys/types.h>
+#ifndef __DragonFly__
 #include <sys/acl.h>
+#endif
 #include <grp.h>
 #include <unistd.h>
 #include <string>
@@ -23,6 +25,11 @@ bool prepare_directory_for_shared_acces
         return false;
     }
 
+#ifdef __DragonFly__
+    // No POSIX.1e ACL calls in libc: the setgid group mode only.
+    (void)uid;
+    return true;
+#else
     acl_t acl = acl_init(5);
     if (!acl) return false;
 
@@ -75,6 +82,7 @@ bool prepare_directory_for_shared_acces
 
     acl_free(acl);
     return true;
+#endif
 }
 
 
