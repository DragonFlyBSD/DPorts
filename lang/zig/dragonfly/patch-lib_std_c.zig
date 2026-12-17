--- lib/std/c.zig.orig
+++ lib/std/c.zig
@@ -7093,7 +7093,9 @@
         else => private.__errno_location,
     },
     .emscripten => private.__errno_location,
-    .wasi, .dragonfly => private.errnoFromThreadLocal,
+    .wasi => private.errnoFromThreadLocal,
+    // libc's errno is TLS, which -fsingle-threaded reads as a plain global.
+    .dragonfly => private.__errno_location,
     .windows => private._errno,
     .driverkit, .ios, .maccatalyst, .macos, .tvos, .visionos, .watchos, .freebsd => private.__error,
     .illumos => private.___errno,
