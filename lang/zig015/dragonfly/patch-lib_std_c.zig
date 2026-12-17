--- lib/std/c.zig.orig
+++ lib/std/c.zig
@@ -5741,6 +5741,22 @@
         pub const WAITFORONE = 0x1000;
         pub const CMSG_CLOFORK = 0x2000;
     },
+    .dragonfly => struct {
+        pub const OOB = 0x0001;
+        pub const PEEK = 0x0002;
+        pub const DONTROUTE = 0x0004;
+        pub const EOR = 0x0008;
+        pub const TRUNC = 0x0010;
+        pub const CTRUNC = 0x0020;
+        pub const WAITALL = 0x0040;
+        pub const DONTWAIT = 0x0080;
+        pub const NOSIGNAL = 0x0400;
+        pub const SYNC = 0x0800;
+        pub const CMSG_CLOEXEC = 0x1000;
+        pub const CMSG_CLOFORK = 0x2000;
+        pub const FBLOCKING = 0x10000;
+        pub const FNONBLOCKING = 0x20000;
+    },
     else => void,
 };
 pub const SOCK = switch (native_os) {
@@ -7059,7 +7075,9 @@
         else => private.__errno_location,
     },
     .emscripten => private.__errno_location,
-    .wasi, .dragonfly => private.errnoFromThreadLocal,
+    .wasi => private.errnoFromThreadLocal,
+    // libc's errno is TLS, which -fsingle-threaded reads as a plain global.
+    .dragonfly => private.__errno_location,
     .windows => private._errno,
     .macos, .ios, .tvos, .watchos, .visionos, .freebsd => private.__error,
     .solaris, .illumos => private.___errno,
