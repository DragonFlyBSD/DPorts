--- src/debug/HyprCtl.cpp.orig
+++ src/debug/HyprCtl.cpp
@@ -2244,6 +2244,7 @@
     std::array<char, 1024> readBuffer;
 
     // try to get creds
+#ifndef __DragonFly__ // LOCAL_PEERCRED gives no pid here
     CRED_T   creds;
     uint32_t len = sizeof(creds);
     if (getsockopt(ACCEPTEDCONNECTION, CRED_LVL, CRED_OPT, &creds, &len) == -1)
@@ -2252,6 +2253,7 @@
         g_pHyprCtl->m_currentRequestParams.pid = creds.CRED_PID;
         Log::logger->log(Log::DEBUG, "Hyprctl: new connection from pid {}", creds.CRED_PID);
     }
+#endif
 
     //
     pollfd pollfds[1] = {
