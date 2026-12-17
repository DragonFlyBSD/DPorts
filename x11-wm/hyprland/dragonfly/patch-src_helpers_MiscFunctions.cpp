--- src/helpers/MiscFunctions.cpp.orig
+++ src/helpers/MiscFunctions.cpp
@@ -838,7 +838,11 @@
     });
 
     return [&](auto&&... prefixes) -> bool {
+#ifdef __DragonFly__ // libstdc++ 15 has no ranges::starts_with
+        return (... || (std::ranges::mismatch(str_view, prefixes).in2 == std::ranges::end(prefixes)));
+#else
         return (... || std::ranges::starts_with(str_view, prefixes));
+#endif
     }("true"sv, "yes"sv, "on"sv);
     // clang-format on
 }
