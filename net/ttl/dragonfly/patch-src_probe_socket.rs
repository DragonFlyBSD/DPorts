--- src/probe/socket.rs.orig
+++ src/probe/socket.rs
@@ -67,7 +67,7 @@
 /// Check socket permissions and return capability level
 /// On FreeBSD/NetBSD, uses RAW sockets for both sending and receiving
 /// (these BSDs do not support SOCK_DGRAM + IPPROTO_ICMP)
-#[cfg(any(target_os = "freebsd", target_os = "netbsd"))]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd"))]
 pub fn check_permissions() -> Result<SocketCapability> {
     if create_raw_icmp_socket(false).is_err() {
         return Err(anyhow!(
@@ -86,7 +86,7 @@
 
 /// Check socket permissions and return capability level
 /// On Linux, requires RAW sockets for traceroute functionality
-#[cfg(not(any(target_os = "macos", target_os = "freebsd", target_os = "netbsd")))]
+#[cfg(not(any(target_os = "macos", target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd")))]
 pub fn check_permissions() -> Result<SocketCapability> {
     // RAW sockets required - DGRAM can't receive Time Exceeded from intermediate routers
     if create_raw_icmp_socket(false).is_ok() {
@@ -135,7 +135,7 @@
 
 /// Create an unprivileged IPv4 ICMP socket (SOCK_DGRAM)
 /// This socket type allows IP_TTL to be set on macOS
-#[cfg(not(any(target_os = "freebsd", target_os = "netbsd")))]
+#[cfg(not(any(target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd")))]
 pub fn create_dgram_icmp_socket() -> Result<Socket> {
     let socket = Socket::new(Domain::IPV4, Type::DGRAM, Some(Protocol::ICMPV4))?;
     socket.set_nonblocking(false)?;
@@ -145,7 +145,7 @@
 
 /// Create an unprivileged IPv6 ICMPv6 socket (SOCK_DGRAM)
 /// Used on macOS for IP_TTL support, and on Linux for unprivileged ICMP fallback
-#[cfg(not(any(target_os = "freebsd", target_os = "netbsd")))]
+#[cfg(not(any(target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd")))]
 pub fn create_dgram_icmpv6_socket() -> Result<Socket> {
     let socket = Socket::new(Domain::IPV6, Type::DGRAM, Some(Protocol::ICMPV6))?;
     socket.set_nonblocking(false)?;
@@ -155,7 +155,7 @@
 
 /// Create DGRAM ICMP socket for either IPv4 or IPv6
 /// Used on macOS for IP_TTL support, and on Linux for unprivileged ICMP fallback
-#[cfg(not(any(target_os = "freebsd", target_os = "netbsd")))]
+#[cfg(not(any(target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd")))]
 pub fn create_dgram_icmp_socket_any(ipv6: bool) -> Result<Socket> {
     if ipv6 {
         create_dgram_icmpv6_socket()
@@ -187,7 +187,7 @@
         })
     }
 
-    #[cfg(any(target_os = "freebsd", target_os = "netbsd"))]
+    #[cfg(any(target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd"))]
     {
         // FreeBSD/NetBSD: Use RAW directly (SOCK_DGRAM + IPPROTO_ICMP not supported)
         let socket = create_raw_icmp_socket(ipv6)?;
@@ -197,7 +197,7 @@
         })
     }
 
-    #[cfg(not(any(target_os = "macos", target_os = "freebsd", target_os = "netbsd")))]
+    #[cfg(not(any(target_os = "macos", target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd")))]
     {
         // Linux: Prefer RAW, fall back to DGRAM for unprivileged
         if let Ok(socket) = create_raw_icmp_socket(ipv6) {
@@ -220,7 +220,7 @@
 /// (DGRAM sockets only receive Echo Reply, not error messages from intermediate routers)
 /// On Linux, tries RAW first, falls back to DGRAM for unprivileged ICMP
 pub fn create_recv_socket(ipv6: bool) -> Result<SocketInfo> {
-    #[cfg(any(target_os = "macos", target_os = "freebsd", target_os = "netbsd"))]
+    #[cfg(any(target_os = "macos", target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd"))]
     {
         // macOS/FreeBSD/NetBSD: Must use RAW (DGRAM can't receive Time Exceeded from routers)
         let socket = create_raw_icmp_socket(ipv6)?;
@@ -233,7 +233,7 @@
         })
     }
 
-    #[cfg(not(any(target_os = "macos", target_os = "freebsd", target_os = "netbsd")))]
+    #[cfg(not(any(target_os = "macos", target_os = "freebsd", target_os = "dragonfly", target_os = "netbsd")))]
     {
         // Linux: Try RAW first, fall back to DGRAM for unprivileged ICMP
         if let Ok(socket) = create_raw_icmp_socket(ipv6) {
@@ -336,7 +336,7 @@
 /// Set Don't Fragment flag for Path MTU Discovery (NetBSD)
 /// - IPv4: Returns error (NetBSD lacks IP_DONTFRAG; PMTUD unsupported for IPv4)
 /// - IPv6: Sets IPV6_DONTFRAG = 1
-#[cfg(target_os = "netbsd")]
+#[cfg(any(target_os = "netbsd", target_os = "dragonfly"))]
 pub fn set_dont_fragment(socket: &Socket, ipv6: bool) -> Result<()> {
     use std::os::unix::io::AsRawFd;
 
@@ -451,9 +451,9 @@
     const IP_RECVTTL: libc::c_int = 24;
     #[cfg(target_os = "macos")]
     const IPV6_RECVHOPLIMIT: libc::c_int = 37;
-    #[cfg(target_os = "freebsd")]
+    #[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
     const IP_RECVTTL: libc::c_int = 65;
-    #[cfg(target_os = "freebsd")]
+    #[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
     const IPV6_RECVHOPLIMIT: libc::c_int = 37;
     #[cfg(target_os = "netbsd")]
     const IP_RECVTTL: libc::c_int = 23;
@@ -574,7 +574,7 @@
         // Accept both IP_TTL (4) and IP_RECVTTL (24) since macOS may deliver either
         cmsg_type == 4 || cmsg_type == 24
     }
-    #[cfg(target_os = "freebsd")]
+    #[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
     fn is_ip_ttl_type(cmsg_type: libc::c_int) -> bool {
         // Accept both IP_TTL (4) and IP_RECVTTL (65) since FreeBSD may deliver either
         cmsg_type == 4 || cmsg_type == 65
@@ -808,7 +808,7 @@
         let ip_ttl_type = 2;
         #[cfg(any(target_os = "macos", target_os = "ios"))]
         let ip_ttl_type = 24;
-        #[cfg(target_os = "freebsd")]
+        #[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
         let ip_ttl_type = 65;
         #[cfg(target_os = "netbsd")]
         let ip_ttl_type = 23;
@@ -817,6 +817,7 @@
             target_os = "macos",
             target_os = "ios",
             target_os = "freebsd",
+            target_os = "dragonfly",
             target_os = "netbsd"
         )))]
         let ip_ttl_type = 2;
