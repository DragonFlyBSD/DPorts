--- argus/ArgusSource.c.orig
+++ argus/ArgusSource.c
@@ -55,7 +55,10 @@
 
 #include <stdlib.h>
 
-#if defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__) || defined(__APPLE__) || defined(__sun__)
+#if defined(__DragonFly__)
+/* pcap/bpf.h has its own BPF structs here, not a net/bpf.h wrapper. */
+#include <net/if_dl.h>
+#elif defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__) || defined(__APPLE__) || defined(__sun__)
 #define PCAP_DONT_INCLUDE_PCAP_BPF_H
 #include <pcap/bpf.h>
 #include <net/if_dl.h>
@@ -645,11 +648,13 @@
                   type = ARGUS_CISCO_DATA_SOURCE;
                   proto = IPPROTO_UDP;
                } else
+#ifdef IPPROTO_SCTP
                if (!(strncmp("ipfix-sctp:", tptr, 6))) {
                   protoStr = "sctp";
                   type = ARGUS_IPFIX_DATA_SOURCE;
                   proto = IPPROTO_SCTP;
                } else
+#endif
                if (!(strncmp("ipfix-tcp:", tptr, 6))) {
                   protoStr = "tcp";
                   type = ARGUS_IPFIX_DATA_SOURCE;
