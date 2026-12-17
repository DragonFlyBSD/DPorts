--- cargo-crates/quinn-udp-0.5.5/src/unix.rs.orig
+++ cargo-crates/quinn-udp-0.5.5/src/unix.rs
@@ -3,6 +3,7 @@
     target_os = "ios",
     target_os = "openbsd",
     target_os = "solaris",
+    target_os = "dragonfly",
 )))]
 use std::ptr;
 use std::{
@@ -90,7 +91,7 @@
 
         // mac and ios do not support IP_RECVTOS on dual-stack sockets :(
         // older macos versions also don't have the flag and will error out if we don't ignore it
-        #[cfg(not(any(target_os = "openbsd", target_os = "netbsd", target_os = "solaris")))]
+        #[cfg(not(any(target_os = "openbsd", target_os = "netbsd", target_os = "solaris", target_os = "dragonfly")))]
         if is_ipv4 || !io.only_v6()? {
             if let Err(_err) =
                 set_socket_option(&*io, libc::IPPROTO_IP, libc::IP_RECVTOS, OPTION_ON)
@@ -379,6 +380,7 @@
     target_os = "ios",
     target_os = "openbsd",
     target_os = "solaris",
+    target_os = "dragonfly",
 )))]
 fn recv(io: SockRef<'_>, bufs: &mut [IoSliceMut<'_>], meta: &mut [RecvMeta]) -> io::Result<usize> {
     let mut names = [MaybeUninit::<libc::sockaddr_storage>::uninit(); BATCH_SIZE];
@@ -423,6 +425,7 @@
     target_os = "ios",
     target_os = "openbsd",
     target_os = "solaris",
+    target_os = "dragonfly",
 ))]
 fn recv(io: SockRef<'_>, bufs: &mut [IoSliceMut<'_>], meta: &mut [RecvMeta]) -> io::Result<usize> {
     let mut name = MaybeUninit::<libc::sockaddr_storage>::uninit();
@@ -575,7 +578,7 @@
                 ecn_bits = cmsg::decode::<u8, libc::cmsghdr>(cmsg);
             },
             // FreeBSD uses IP_RECVTOS here, and we can be liberal because cmsgs are opt-in.
-            #[cfg(not(any(target_os = "openbsd", target_os = "netbsd", target_os = "solaris")))]
+            #[cfg(not(any(target_os = "openbsd", target_os = "netbsd", target_os = "solaris", target_os = "dragonfly")))]
             (libc::IPPROTO_IP, libc::IP_RECVTOS) => unsafe {
                 ecn_bits = cmsg::decode::<u8, libc::cmsghdr>(cmsg);
             },
