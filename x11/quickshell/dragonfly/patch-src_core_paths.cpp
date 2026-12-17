--- src/core/paths.cpp.orig
+++ src/core/paths.cpp
@@ -361,13 +361,23 @@
 			return;
 		}
 
+#ifdef __DragonFly__ // gcc wants struct flock's declaration order
 		struct flock lock = {
+		    .l_start = 0,
+		    .l_len = 0,
+		    .l_pid = 0,
 		    .l_type = F_WRLCK,
 		    .l_whence = SEEK_SET,
+		};
+#else
+		struct flock lock = {
+		    .l_type = F_WRLCK,
+		    .l_whence = SEEK_SET,
 		    .l_start = 0,
 		    .l_len = 0,
 		    .l_pid = 0,
 		};
+#endif
 
 		if (fcntl(file->handle(), F_SETLK, &lock) != 0) { // NOLINT
 			qCCritical(logPaths).nospace() << "Could not lock instance lock at " << path
@@ -389,13 +399,23 @@
 	auto file = QFile(QDir(path).filePath("instance.lock"));
 	if (!file.open(QFile::ReadOnly)) return false;
 
+#ifdef __DragonFly__ // gcc wants struct flock's declaration order
 	struct flock lock = {
+	    .l_start = 0,
+	    .l_len = 0,
+	    .l_pid = 0,
 	    .l_type = F_WRLCK,
 	    .l_whence = SEEK_SET,
+	};
+#else
+	struct flock lock = {
+	    .l_type = F_WRLCK,
+	    .l_whence = SEEK_SET,
 	    .l_start = 0,
 	    .l_len = 0,
 	    .l_pid = 0,
 	};
+#endif
 
 	fcntl(file.handle(), F_GETLK, &lock); // NOLINT
 	auto isLocked = lock.l_type != F_UNLCK;
