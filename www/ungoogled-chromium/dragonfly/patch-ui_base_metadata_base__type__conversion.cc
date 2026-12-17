--- ui/base/metadata/base_type_conversion.cc.orig
+++ ui/base/metadata/base_type_conversion.cc
@@ -442,7 +442,13 @@
 
 std::optional<SkColor> TypeConverter<UNIQUE_TYPE_NAME(SkColor)>::FromString(
     std::u16string_view source_value) {
+#if defined(__DragonFly__)
+  // The libcxx dport's string_view iterator is not u16string's.
+  const std::u16string source(source_value);
+  return GetNextColor(source.cbegin(), source.cend());
+#else
   return GetNextColor(source_value.cbegin(), source_value.cend());
+#endif
 }
 
 ValidStrings TypeConverter<UNIQUE_TYPE_NAME(SkColor)>::GetValidStrings() {
