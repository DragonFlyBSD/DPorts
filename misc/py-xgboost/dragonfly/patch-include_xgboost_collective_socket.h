--- ../include/xgboost/collective/socket.h.orig
+++ ../include/xgboost/collective/socket.h
@@ -310,7 +310,13 @@
 #elif defined(__APPLE__)
     return domain_;
 #elif defined(__unix__)
-#ifndef __PASE__
+#if defined(__DragonFly__)
+    // No SO_DOMAIN here: take the family of the socket's own address.
+    struct sockaddr_storage sa;
+    socklen_t sizeofsa = sizeof(sa);
+    xgboost_CHECK_SYS_CALL(getsockname(handle_, reinterpret_cast<sockaddr *>(&sa), &sizeofsa), 0);
+    return ret_iafamily(sa.ss_family);
+#elif !defined(__PASE__)
     std::int32_t domain;
     socklen_t len = sizeof(domain);
     xgboost_CHECK_SYS_CALL(
