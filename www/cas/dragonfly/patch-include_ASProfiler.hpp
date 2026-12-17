--- include/ASProfiler.hpp.orig
+++ include/ASProfiler.hpp
@@ -39,6 +39,9 @@
 #include "ASTypes.hpp"
 #include "STLString.hpp"
 #include "STLVector.hpp"
+#ifdef __DragonFly__
+#include <time.h>
+#endif
 
 namespace CAS // C++ Application Server
 {
