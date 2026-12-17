--- src/services/pam/subprocess.cpp.orig
+++ src/services/pam/subprocess.cpp
@@ -7,7 +7,7 @@
 #include <qloggingcategory.h>
 #include <qstring.h>
 #include <sched.h>
-#ifdef __FreeBSD__
+#if defined(__FreeBSD__) || defined(__DragonFly__)
 #include <security/pam_types.h>
 #else
 #include <security/_pam_types.h>
@@ -87,7 +87,7 @@
 	logIf(this->log) << "Starting pam session for user \"" << user << "\" with config \"" << config
 	                 << "\" in dir \"" << configDir << "\"" << std::endl;
 
-#ifdef __FreeBSD__
+#if defined(__FreeBSD__) || defined(__DragonFly__)
 	auto result = pam_start(config, user, &conv, &handle);
 #else
 	auto result = pam_start_confdir(config, user, &conv, configDir, &handle);
