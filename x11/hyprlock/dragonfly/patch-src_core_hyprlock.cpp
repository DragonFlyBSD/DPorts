--- src/core/hyprlock.cpp.orig
+++ src/core/hyprlock.cpp
@@ -22,7 +22,9 @@
 #include <algorithm>
 #include <sdbus-c++/sdbus-c++.h>
 #include <hyprutils/os/Process.hpp>
+#ifndef __DragonFly__
 #include <malloc.h>
+#endif
 
 using namespace Hyprutils::OS;
 
