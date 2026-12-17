--- src/state/HyprlandIPC.cpp.orig
+++ src/state/HyprlandIPC.cpp
@@ -14,6 +14,7 @@
 #include <algorithm>
 #include <charconv>
 #include <csignal>
+#include <cstring>
 
 #include <hyprutils/memory/Casts.hpp>
 #include <hyprutils/utils/ScopeGuard.hpp>
