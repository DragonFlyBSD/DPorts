--- moonshine-core/src/session/application/mod.rs.orig
+++ moonshine-core/src/session/application/mod.rs
@@ -133,7 +133,7 @@
 		envs.push("SDL_AUDIODRIVER=pulseaudio".to_string());
 		envs.push("AUDIODRIVER=pulse".to_string());
 	}
-	#[cfg(target_os = "freebsd")]
+	#[cfg(any(target_os = "freebsd", target_os = "dragonfly"))]
 	{
 		envs.push("SDL_AUDIODRIVER=dsp".to_string());
 		envs.push("SDL_AUDIODEV=/dev/dsp.loop".to_string());
