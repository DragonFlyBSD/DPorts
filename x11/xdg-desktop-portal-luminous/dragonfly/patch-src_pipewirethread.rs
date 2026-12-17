--- src/pipewirethread.rs.orig
+++ src/pipewirethread.rs
@@ -134,7 +134,25 @@
             let datas = unsafe { slice::from_raw_parts_mut(buf.datas, buf.n_datas as usize) };
             for data in datas {
                 let name = c"pipewire-screencopy";
+                #[cfg(not(target_os = "dragonfly"))]
                 let fd = rustix::fs::memfd_create(name, rustix::fs::MemfdFlags::CLOEXEC).unwrap();
+                #[cfg(target_os = "dragonfly")] // no memfd_create: an unlinked temp file
+                let fd: std::os::fd::OwnedFd = {
+                    let path = std::env::temp_dir().join(format!(
+                        "{}-{}-{:p}",
+                        name.to_str().unwrap(),
+                        std::process::id(),
+                        data
+                    ));
+                    let file = std::fs::OpenOptions::new()
+                        .read(true)
+                        .write(true)
+                        .create_new(true)
+                        .open(&path)
+                        .unwrap();
+                    std::fs::remove_file(&path).unwrap();
+                    file.into()
+                };
                 rustix::fs::ftruncate(&fd, (width * height * 4) as _).unwrap();
 
                 data.type_ = libspa_sys::SPA_DATA_MemFd;
