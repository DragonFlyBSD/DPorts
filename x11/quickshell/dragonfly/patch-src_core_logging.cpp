--- src/core/logging.cpp.orig
+++ src/core/logging.cpp
@@ -32,9 +32,19 @@
 #include <sys/sendfile.h>
 #include <sys/types.h>
 #endif
-#ifdef __FreeBSD__
+#if defined(__FreeBSD__) || defined(__DragonFly__)
 #include <unistd.h>
 #endif
+#ifdef __DragonFly__ // no memfd_create; an unlinked temp file serves
+#include <cstdlib>
+static int qsMemfd() {
+	char path[] = "/tmp/quickshell-XXXXXX";
+	auto fd = mkstemp(path);
+	if (fd != -1) unlink(path);
+	return fd;
+}
+#define memfd_create(name, flags) qsMemfd()
+#endif
 
 #include "instanceinfo.hpp"
 #include "logcat.hpp"
@@ -472,13 +482,23 @@
 		delete detailedFile;
 		detailedFile = nullptr;
 	} else {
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
 
 		if (fcntl(detailedFile->handle(), F_SETLK, &lock) != 0) { // NOLINT
 			qCWarning(logLogging) << "Unable to set lock marker on detailed log file. --follow from "
@@ -976,13 +996,23 @@
 }
 
 void LogFollower::FcntlWaitThread::run() {
+#ifdef __DragonFly__ // gcc wants struct flock's declaration order
 	struct flock lock = {
+	    .l_start = 0,
+	    .l_len = 0,
+	    .l_pid = 0,
 	    .l_type = F_RDLCK, // won't block other read locks when we take it
 	    .l_whence = SEEK_SET,
+	};
+#else
+	struct flock lock = {
+	    .l_type = F_RDLCK, // won't block other read locks when we take it
+	    .l_whence = SEEK_SET,
 	    .l_start = 0,
 	    .l_len = 0,
 	    .l_pid = 0,
 	};
+#endif
 
 	auto r = fcntl(this->follower->reader->file->handle(), F_SETLKW, &lock); // NOLINT
 
