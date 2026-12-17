--- src/lib_ccx/networking.c.orig	2026-02-20 02:08:24.000000000 +0000
+++ src/lib_ccx/networking.c	2026-12-02 01:44:24.560819000 +0000
@@ -1118,11 +1118,17 @@
 		int setsockopt_return = 0;
 		if (src_str != NULL)
 		{
+#ifdef __DragonFly__
+			/* no IP_ADD_SOURCE_MEMBERSHIP on DragonFly */
+			errno = EOPNOTSUPP;
+			setsockopt_return = -1;
+#else
 			struct ip_mreq_source multicast_req;
 			multicast_req.imr_sourceaddr.s_addr = htonl(src);
 			multicast_req.imr_multiaddr.s_addr = htonl(addr);
 			multicast_req.imr_interface.s_addr = htonl(INADDR_ANY);
 			setsockopt_return = setsockopt(sockfd, IPPROTO_IP, IP_ADD_SOURCE_MEMBERSHIP, (char *)&multicast_req, sizeof(multicast_req));
+#endif
 		}
 		else
 		{
