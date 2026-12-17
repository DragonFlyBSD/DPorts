--- protolib/src/bsd/bsdNet.cpp.orig	2022-01-12 16:42:39.000000000 +0000
+++ protolib/src/bsd/bsdNet.cpp	2026-12-02 00:21:31.120295000 +0000
@@ -46,6 +46,11 @@
             PLOG(PL_ERROR, "UnixNet::GetInterfaceName() error: invalid address type\n");
             return 0;
     }
+#ifdef __DragonFly__
+    // no getifmaddrs() on DragonFly
+    PLOG(PL_ERROR, "ProtoNet::GetGroupMemberships() error: not supported on DragonFly\n");
+    return false;
+#else
     // use getifmaddrs() to fetch memberships for given interface
     struct ifmaddrs* ifmap;
     if (0 == getifmaddrs(&ifmap))
@@ -108,6 +113,7 @@
         PLOG(PL_ERROR, "ProtoNet::GetGroupMemberships() getifmaddrs() error: %s\n", GetErrorString());
         return false;
     }
+#endif // __DragonFly__
 }   // end ProtoNet::GetGroupMemberships()
 
 // IMPORTANT - The BsdNetMonitor implementation here is currently
