--- vendor/smithay/smithay/src/wayland/drm_syncobj/sync_point.rs.orig
+++ vendor/smithay/smithay/src/wayland/drm_syncobj/sync_point.rs
@@ -124,6 +124,13 @@
     }
 
     /// Create an eventfd that will be signaled by the syncpoint
+    #[cfg(target_os = "dragonfly")] // no eventfd here
+    pub fn eventfd(&self) -> io::Result<Arc<OwnedFd>> {
+        Err(io::ErrorKind::Unsupported.into())
+    }
+
+    /// Create an eventfd that will be signaled by the syncpoint
+    #[cfg(not(target_os = "dragonfly"))]
     pub fn eventfd(&self) -> io::Result<Arc<OwnedFd>> {
         let fd = rustix::event::eventfd(
             0,
