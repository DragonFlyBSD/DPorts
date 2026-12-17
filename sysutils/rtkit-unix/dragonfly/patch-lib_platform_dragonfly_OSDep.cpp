--- lib/platform/dragonfly/OSDep.cpp.orig
+++ lib/platform/dragonfly/OSDep.cpp
@@ -0,0 +1,142 @@
+/*
+ * DragonFly version of lib/platform/freebsd/OSDep.cpp: kinfo_proc kp_*
+ * fields, lwp_kill() and lwp_rtprio() (thread ids are per process here).
+ * SPDX-License-Identifier: BSD-3-Clause
+ */
+
+#include <QtGlobal>
+
+#include <limits.h>
+#include <fcntl.h>
+#include <kvm.h>
+#include <sched.h>
+#include <signal.h>
+#include <sys/param.h>
+#include <sys/resource.h>
+#include <sys/sysctl.h>
+#include <sys/user.h>
+#include <sys/lwp.h>
+#include <sys/rtprio.h>
+
+#include "OSDep.h"
+
+static kvm_t* KVM = nullptr;
+static char KVMErrorBuf[_POSIX2_LINE_MAX];
+static bool Entered = false;
+
+namespace OSDep
+{
+
+bool Init()
+{
+    if (KVM)
+        Fini();
+
+    KVM = kvm_openfiles(nullptr, "/dev/null", nullptr, O_RDONLY, KVMErrorBuf);
+
+    return KVM != nullptr;
+}
+void Fini()
+{
+    if (KVM) {
+        kvm_close(KVM);
+        KVM = nullptr;
+    }
+}
+
+void ForEachProcess(const std::function<void(pid_t, uid_t, qulonglong)>& f)
+{
+    Q_ASSERT(!Entered);
+    Entered = true;
+
+    int count = 0;
+    struct kinfo_proc *kinfo = kvm_getprocs(KVM, KERN_PROC_ALL, 0, &count);
+    for (int i = 0; i < count; i++)
+        f(kinfo[i].kp_pid, kinfo[i].kp_uid, kinfo[i].kp_start.tv_sec);
+
+    Entered = false;
+}
+
+std::optional<uid_t> GetUIDForPID(pid_t process)
+{
+    Q_ASSERT(!Entered);
+    Entered = true;
+
+    int count = 0;
+    struct kinfo_proc *kinfo = kvm_getprocs(KVM, KERN_PROC_PID, static_cast<pid_t>(process), &count);
+
+    Entered = false;
+
+    if (count < 1)
+        return {};
+    return kinfo->kp_uid;
+}
+
+bool PIDContainsTID(pid_t process, qulonglong thread)
+{
+    return lwp_kill(process, static_cast<lwpid_t>(thread), 0) == 0;
+}
+
+bool PIDHasNonStandardSchedulingPolicy(pid_t process)
+{
+    int policy = sched_getscheduler(process);
+    return policy != SCHED_OTHER;
+}
+
+void ResolvePID(pid_t process, uid_t* userOut, qulonglong* startTimeOut)
+{
+    Q_ASSERT(!Entered);
+    Entered = true;
+
+    int count = 0;
+    struct kinfo_proc *kinfo = kvm_getprocs(KVM, KERN_PROC_PID, static_cast<pid_t>(process), &count);
+
+    Entered = false;
+
+    if (count < 1)
+        return;
+
+    *userOut = kinfo->kp_uid;
+    *startTimeOut = kinfo->kp_start.tv_sec;
+}
+
+static bool SetThreadRtprio(pid_t process, qulonglong thread, ushort type, ushort prio)
+{
+    struct rtprio rtp;
+    rtp.prio = prio;
+    rtp.type = type;
+
+    return lwp_rtprio(RTP_SET, process, static_cast<lwpid_t>(thread), &rtp) == 0;
+}
+
+bool SetHighPriority(pid_t process, qulonglong thread, int priority)
+{
+    bool ret = SetThreadRtprio(process, thread, RTP_PRIO_NORMAL, 0);
+
+    ret &= setpriority(PRIO_PROCESS, static_cast<pid_t>(process), priority) == 0;
+    return ret;
+}
+
+bool SetRealtimePriority(pid_t process, qulonglong thread, uint priority)
+{
+    return SetThreadRtprio(process, thread, RTP_PRIO_REALTIME, priority);
+}
+
+bool SetIdlePriority(pid_t process, qulonglong thread, uint priority)
+{
+    return SetThreadRtprio(process, thread, RTP_PRIO_IDLE, priority);
+}
+
+bool ResetAllPriorities(pid_t process, qulonglong thread)
+{
+    if (thread)
+        return SetThreadRtprio(process, thread, RTP_PRIO_NORMAL, 0);
+
+    struct rtprio rtp;
+    rtp.prio = 0;
+    rtp.type = RTP_PRIO_NORMAL;
+
+    return rtprio(RTP_SET, static_cast<pid_t>(process), &rtp) == 0;
+}
+
+}
