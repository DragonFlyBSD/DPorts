--- packager/file/udp_file.cc.orig
+++ packager/file/udp_file.cc
@@ -219,6 +219,11 @@
 
   if (is_multicast) {
     if (options->is_source_specific_multicast()) {
+#if defined(__DragonFly__)
+      // No IP_ADD_SOURCE_MEMBERSHIP on DragonFly.
+      LOG(ERROR) << "Source specific multicast is not supported here";
+      return false;
+#else
       struct ip_mreq_source source_multicast_group;
 
       source_multicast_group.imr_multiaddr = local_in_addr;
@@ -242,6 +247,7 @@
                    << GetSocketErrorCode();
         return false;
       }
+#endif
     } else {
       // this is a v2 join without a specific source.
       struct ip_mreq multicast_group;
