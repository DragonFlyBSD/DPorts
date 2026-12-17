--- src/core/toolsupport.cpp.orig
+++ src/core/toolsupport.cpp
@@ -54,13 +54,23 @@
 		return false;
 	}
 
+#ifdef __DragonFly__ // gcc wants struct flock's declaration order
 	struct flock lock = {
+	    .l_start = 0,
+	    .l_len = 0,
+	    .l_pid = 0,
 	    .l_type = F_WRLCK,
 	    .l_whence = SEEK_SET, // NOLINT (fcntl.h??)
+	};
+#else
+	struct flock lock = {
+	    .l_type = F_WRLCK,
+	    .l_whence = SEEK_SET, // NOLINT (fcntl.h??)
 	    .l_start = 0,
 	    .l_len = 0,
 	    .l_pid = 0,
 	};
+#endif
 
 	if (fcntl(file->handle(), F_SETLK, &lock) == 0) {
 		qCInfo(logTooling) << "Acquired tooling support lock";
