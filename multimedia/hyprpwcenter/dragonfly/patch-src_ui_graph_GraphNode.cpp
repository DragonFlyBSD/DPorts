--- src/ui/graph/GraphNode.cpp.orig
+++ src/ui/graph/GraphNode.cpp
@@ -80,9 +80,17 @@
         const auto& p = m_node->m_ports.at(i);
 
         if (p->m_output)
+#ifdef __DragonFly__ // libstdc++ 14 has no append_range
+            outputVec.insert(outputVec.end(), p->m_channels.begin(), p->m_channels.end());
+#else
             outputVec.append_range(p->m_channels);
+#endif
         else
+#ifdef __DragonFly__
+            inputVec.insert(inputVec.end(), p->m_channels.begin(), p->m_channels.end());
+#else
             inputVec.append_range(p->m_channels);
+#endif
     }
 
     size_t      maxRows = std::max(inputVec.size(), outputVec.size());
