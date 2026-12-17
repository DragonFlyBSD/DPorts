--- src/services/idle_inhibitor.rs.orig
+++ src/services/idle_inhibitor.rs
@@ -27,7 +27,18 @@
     handle: &QueueHandle<IdleInhibitorManagerData>,
 ) -> Option<WlBuffer> {
     let name = c"ashell-idle-shm";
+    #[cfg(not(target_os = "dragonfly"))]
     let fd = unsafe { libc::memfd_create(name.as_ptr(), libc::MFD_CLOEXEC) };
+    #[cfg(target_os = "dragonfly")] // no memfd_create: an unlinked temp file
+    let fd = unsafe {
+        let _ = name;
+        let mut t = *b"/tmp/ashell-idle-shm.XXXXXX\0";
+        let fd = libc::mkostemp(t.as_mut_ptr().cast(), libc::O_CLOEXEC);
+        if fd >= 0 {
+            libc::unlink(t.as_ptr().cast());
+        }
+        fd
+    };
     if fd < 0 {
         warn!("memfd_create failed; cannot create shm buffer for idle inhibitor");
         return None;
