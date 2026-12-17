--- third_party/blink/common/page_state/page_state_serialization.cc.orig
+++ third_party/blink/common/page_state/page_state_serialization.cc
@@ -928,8 +928,9 @@
   // `HistoryItem::GetReferencedFilePathsForSerialization`) only insert non-null
   // file paths, and this code has historically unwrapped each element with
   // `.value()`.
-  CHECK(std::ranges::all_of(state.referenced_files,
-                            &std::optional<std::u16string>::has_value));
+  CHECK(std::ranges::all_of(
+      state.referenced_files,
+      [](const std::optional<std::u16string>& f) { return f.has_value(); }));
   page->referenced_files = base::ToVector(state.referenced_files);
   page->top = WriteMojoFrameState(state.top);
 
