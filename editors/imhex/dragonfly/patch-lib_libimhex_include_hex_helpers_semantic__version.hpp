--- lib/libimhex/include/hex/helpers/semantic_version.hpp.orig
+++ lib/libimhex/include/hex/helpers/semantic_version.hpp
@@ -6,6 +6,13 @@
 #include <string>
 #include <vector>
 
+#ifdef __DragonFly__
+// sys/types.h's major()/minor() macros would expand in the method names.
+#include <sys/types.h>
+#undef major
+#undef minor
+#endif
+
 EXPORT_MODULE namespace hex {
 
     class SemanticVersion {
