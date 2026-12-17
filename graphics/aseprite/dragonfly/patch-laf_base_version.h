--- laf/base/version.h.orig
+++ laf/base/version.h
@@ -12,6 +12,13 @@
 #include <string>
 #include <vector>
 
+#ifdef __DragonFly__
+// sys/types.h's major()/minor() macros would expand in the method names.
+#include <sys/types.h>
+#undef major
+#undef minor
+#endif
+
 namespace base {
 
 class Version {
