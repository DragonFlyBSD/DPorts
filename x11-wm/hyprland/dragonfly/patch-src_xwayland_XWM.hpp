--- src/xwayland/XWM.hpp.orig
+++ src/xwayland/XWM.hpp
@@ -216,7 +216,11 @@
     std::vector<SP<CX11DataOffer>>            m_dndDataOffers;
 
     inline xcb_connection_t*                  getConnection() {
+#ifdef __DragonFly__ // gcc: no common type for CXCBConnection and nullptr
+        return m_connection ? sc<xcb_connection_t*>(*m_connection) : nullptr;
+#else
         return m_connection ? *m_connection : nullptr;
+#endif
     }
     struct {
         CHyprSignalListener newWLSurface;
