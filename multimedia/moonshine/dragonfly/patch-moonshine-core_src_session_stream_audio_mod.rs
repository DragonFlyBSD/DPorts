--- moonshine-core/src/session/stream/audio/mod.rs.orig
+++ moonshine-core/src/session/stream/audio/mod.rs
@@ -19,7 +19,7 @@
 #[cfg(target_os = "linux")]
 use self::pulse_server::PulseServer;
 
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 use self::oss_capture::OssCapture;
 
 mod buffer;
@@ -29,7 +29,7 @@
 #[cfg(target_os = "linux")]
 mod pulse_server;
 
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 mod oss_capture;
 
 /// Configuration for the audio stream.
@@ -214,7 +214,7 @@
 
 /// Path to `/dev/dsp.loop` — the `virtual_oss(8)` loopback device that games
 /// write PCM to via `SDL_AUDIODEV`, and that moonshine reads back on FreeBSD.
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 const OSS_LOOP_DEVICE: &str = "/dev/dsp.loop";
 
 #[cfg(target_os = "linux")]
@@ -225,7 +225,7 @@
 	stop: ShutdownManager<SessionShutdownReason>,
 }
 
-#[cfg(target_os = "freebsd")]
+#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 pub(crate) struct AudioStream {
 	/// Kept on the struct so `ApplicationContext` still has a `PathBuf` to
 	/// stuff into `PULSE_SERVER=unix:...`. It points at nothing — the FreeBSD
@@ -276,7 +276,7 @@
 			})
 		}
 
-		#[cfg(target_os = "freebsd")]
+		#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 		{
 			tracing::debug!("Audio will be captured from {}.", OSS_LOOP_DEVICE);
 			Ok(AudioStream {
@@ -321,7 +321,7 @@
 		)
 		.map_err(|e| tracing::error!("Failed to create PulseServer: {e}"))?;
 
-		#[cfg(target_os = "freebsd")]
+		#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 		OssCapture::spawn(
 			context.audio_config.channels as u8,
 			context.packet_duration_ms,
