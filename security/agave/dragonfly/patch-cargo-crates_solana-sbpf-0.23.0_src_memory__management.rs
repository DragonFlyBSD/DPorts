--- cargo-crates/solana-sbpf-0.23.0/src/memory_management.rs.orig
+++ cargo-crates/solana-sbpf-0.23.0/src/memory_management.rs
@@ -233,6 +233,8 @@
                 let errno = *libc::__errno();
                 #[cfg(target_os = "linux")]
                 let errno = *libc::__errno_location();
+                #[cfg(target_os = "dragonfly")]
+                let errno = std::io::Error::last_os_error().raw_os_error().unwrap_or(0);
                 return Err(EbpfError::LibcInvocationFailed(stringify!($function), args, errno));
             }
         }
