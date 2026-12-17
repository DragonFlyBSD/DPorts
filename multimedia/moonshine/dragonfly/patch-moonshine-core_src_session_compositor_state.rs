--- moonshine-core/src/session/compositor/state.rs.orig
+++ moonshine-core/src/session/compositor/state.rs
@@ -544,6 +544,8 @@
 				m.rdev()
 			})
 			.expect("Failed to get render node device id");
+		#[cfg(target_os = "dragonfly")] // dev_t is u32 here
+		let render_node_dev = render_node_dev as libc::dev_t;
 		let default_feedback = DmabufFeedbackBuilder::new(render_node_dev, dmabuf_formats.clone())
 			.build()
 			.expect("Failed to build DmabufFeedback");
