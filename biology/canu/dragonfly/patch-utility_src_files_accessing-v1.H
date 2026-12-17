--- utility/src/files/accessing-v1.H.orig
+++ utility/src/files/accessing-v1.H
@@ -22,7 +22,11 @@
 
 #include "types.H"
 
+#ifdef __DragonFly__
+#include <time.h>   //  struct timespec, before the namespace declares its own
+#endif
 
+
 ////////////////////////////////////////
 //
 //  A collection of wrappers for creating, renaming, finding et cetera files
