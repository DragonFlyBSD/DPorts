--- 3rdparty/libossia/3rdparty/libremidi/include/libremidi/system_error2.hpp.orig
+++ 3rdparty/libossia/3rdparty/libremidi/include/libremidi/system_error2.hpp
@@ -3246,8 +3246,10 @@
       return "Protocol not available";
     case std::errc::no_space_on_device:
       return "No space left on device";
+#ifndef __DragonFly__ // no STREAMS errnos here
     case std::errc::no_stream_resources:
       return "Out of streams resources";
+#endif
     case std::errc::no_such_device_or_address:
       return "No such device or address";
     case std::errc::no_such_device:
@@ -3260,8 +3262,10 @@
       return "Not a directory";
     case std::errc::not_a_socket:
       return "Socket operation on non-socket";
+#ifndef __DragonFly__ // no STREAMS errnos here
     case std::errc::not_a_stream:
       return "Device not a stream";
+#endif
     case std::errc::not_connected:
       return "Transport endpoint is not connected";
     case std::errc::not_enough_memory:
@@ -3300,8 +3304,10 @@
       return "Numerical result out of range";
     case std::errc::state_not_recoverable:
       return "State not recoverable";
+#ifndef __DragonFly__ // no STREAMS errnos here
     case std::errc::stream_timeout:
       return "Timer expired";
+#endif
     case std::errc::text_file_busy:
       return "Text file busy";
     case std::errc::timed_out:
