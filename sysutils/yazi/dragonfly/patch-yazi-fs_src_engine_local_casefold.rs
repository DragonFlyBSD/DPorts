--- yazi-fs/src/engine/local/casefold.rs.orig
+++ yazi-fs/src/engine/local/casefold.rs
@@ -100,7 +100,7 @@
 	}
 }
 
-#[cfg(any(target_os = "freebsd", target_os = "netbsd", target_os = "openbsd"))]
+#[cfg(any(target_os = "dragonfly", target_os = "freebsd", target_os = "netbsd", target_os = "openbsd"))]
 #[allow(irrefutable_let_patterns)]
 fn casefold_impl(path: PathBuf) -> io::Result<PathBuf> {
 	use std::{ffi::{CString, OsStr, OsString}, fs::File, os::{fd::{AsRawFd, FromRawFd}, unix::{ffi::{OsStrExt, OsStringExt}, fs::MetadataExt}}};
@@ -268,3 +268,24 @@
 
 	None
 }
+
+// No /proc fd links here; F_GETPATH gives the path of the open file.
+#[cfg(target_os = "dragonfly")]
+fn try_from_fd(fd: std::os::fd::RawFd, needle: &Path) -> Option<PathBuf> {
+	use std::{ffi::{CStr, OsString}, os::unix::ffi::{OsStrExt, OsStringExt}};
+
+	let mut buf = [0u8; libc::PATH_MAX as usize];
+	if unsafe { libc::fcntl(fd, libc::F_GETPATH, buf.as_mut_ptr()) } < 0 {
+		return None;
+	}
+
+	let p = unsafe { CStr::from_ptr(buf.as_ptr().cast()) }.to_bytes();
+	let needle = needle.as_os_str().as_bytes();
+	if let Some(b) = p.get(..needle.len())
+		&& b.eq_ignore_ascii_case(needle)
+	{
+		return Some(PathBuf::from(OsString::from_vec(b.to_vec())));
+	}
+
+	None
+}
