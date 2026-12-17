--- third_party/vulkan-loader/src/loader/vk_loader_platform.h.orig
+++ third_party/vulkan-loader/src/loader/vk_loader_platform.h
@@ -26,7 +26,7 @@
  */
 #pragma once
 
-#if defined(__FreeBSD__) || defined(__OpenBSD__)
+#if defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__DragonFly__)
 #include <sys/types.h>
 #include <sys/select.h>
 #include <sys/param.h>
