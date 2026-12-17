--- src/rust/lib_ccxr/src/net/source.rs.orig	2026-02-20 02:08:24.000000000 +0000
+++ src/rust/lib_ccxr/src/net/source.rs	2026-12-02 01:31:57.902344000 +0000
@@ -305,7 +305,7 @@
 
                 if address.is_multicast() {
                     if let Some(src) = source {
-                        socket.join_ssm_v4(&src, &address, &Ipv4Addr::UNSPECIFIED)
+                        join_ssm(&socket, &src, &address)
                     } else {
                         socket.join_multicast_v4(&address, &Ipv4Addr::UNSPECIFIED)
                     }
@@ -412,4 +412,15 @@
 
         false
     }
+}
+
+#[cfg(not(target_os = "dragonfly"))]
+fn join_ssm(socket: &Socket, source: &Ipv4Addr, group: &Ipv4Addr) -> io::Result<()> {
+    socket.join_ssm_v4(source, group, &Ipv4Addr::UNSPECIFIED)
+}
+
+// DragonFly has no IP_ADD_SOURCE_MEMBERSHIP.
+#[cfg(target_os = "dragonfly")]
+fn join_ssm(_socket: &Socket, _source: &Ipv4Addr, _group: &Ipv4Addr) -> io::Result<()> {
+    Err(io::ErrorKind::Unsupported.into())
 }
