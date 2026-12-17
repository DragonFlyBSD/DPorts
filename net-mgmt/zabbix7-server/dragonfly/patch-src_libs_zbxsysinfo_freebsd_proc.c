--- src/libs/zbxsysinfo/freebsd/proc.c.orig
+++ src/libs/zbxsysinfo/freebsd/proc.c
@@ -23,7 +23,31 @@
 #	include <jail.h>
 #endif
 
-#if (__FreeBSD_version) < 500000
+#if defined(__DragonFly__)
+#	define ZBX_PROC_PID		kp_pid
+#	define ZBX_PROC_PPID		kp_ppid
+#	define ZBX_PROC_JID		kp_jailid
+#	define ZBX_PROC_TID		kp_lwp.kl_tid
+#	define ZBX_PROC_TNAME		kp_lwp.kl_comm
+#	define ZBX_PROC_COMM		kp_comm
+#	define ZBX_PROC_STAT		kp_stat
+#	define ZBX_PROC_TSIZE		kp_vm_tsize
+#	define ZBX_PROC_DSIZE		kp_vm_dsize
+#	define ZBX_PROC_SSIZE		kp_vm_ssize
+#	define ZBX_PROC_RSSIZE		kp_vm_rssize
+#	define ZBX_PROC_VSIZE		kp_vm_map_size
+#	define ZBX_PROC_NUMTHREADS	kp_nthreads
+#	define ZBX_PROC_MAJFLT		kp_ru.ru_majflt
+#	define ZBX_PROC_SWAP		kp_ru.ru_nswap
+#	define ZBX_PROC_INBLOCK		kp_ru.ru_inblock
+#	define ZBX_PROC_OUBLOCK		kp_ru.ru_oublock
+#	define ZBX_PROC_NVCSW		kp_ru.ru_nvcsw
+#	define ZBX_PROC_NIVCSW		kp_ru.ru_nivcsw
+#	define ZBX_PROC_UTIME		kp_ru.ru_utime.tv_sec
+#	define ZBX_PROC_STIME		kp_ru.ru_stime.tv_sec
+#	define ZBX_PROC_UID		kp_ruid
+#	define ZBX_PROC_GID		kp_rgid
+#elif (__FreeBSD_version) < 500000
 #	define ZBX_PROC_PID		kp_proc.p_pid
 #	define ZBX_PROC_PPID		kp_eproc.e_ppid
 #	define ZBX_PROC_COMM		kp_proc.p_comm
@@ -70,7 +94,13 @@
 #	define ZBX_PROC_GID		ki_rgid
 #endif
 
-#if (__FreeBSD_version) < 500000
+#if defined(__DragonFly__)
+/* Run and sleep are LWP states here, the process is SACTIVE. */
+#	define ZBX_PROC_RUNNING(p)	(SACTIVE == (p).kp_stat && LSRUN == (p).kp_lwp.kl_stat)
+#	define ZBX_PROC_SLEEPING(p)	(SACTIVE == (p).kp_stat && LSSLEEP == (p).kp_lwp.kl_stat)
+#	define ZBX_PROC_SINTR(p)	(0 != ((p).kp_lwp.kl_flags & LWP_SINTR) || \
+		0 != ((p).kp_lwp.kl_tdflags & TDF_SINTR))
+#elif (__FreeBSD_version) < 500000
 #	define ZBX_PROC_FLAG	kp_proc.p_flag
 #	define ZBX_PROC_MASK	P_INMEM
 #elif (__FreeBSD_version) < 700000
@@ -238,7 +268,7 @@
 	unsigned int	mibs;
 	zbx_uint64_t	mem_size = 0, byte_value = 0;
 	double		pct_size = 0.0, pct_value = 0.0;
-#if (__FreeBSD_version) < 500000
+#if !defined(__DragonFly__) && (__FreeBSD_version) < 500000
 	int		mem_pages;
 #else
 	unsigned long	mem_pages;
@@ -433,6 +463,9 @@
 				byte_value = proc[i].ZBX_PROC_VSIZE;
 				break;
 			case ZBX_PMEM:
+#if defined(__DragonFly__)
+				pct_value = ((float)proc[i].ZBX_PROC_RSSIZE / mem_pages) * 100.0;
+#else
 				if (0 != (proc[i].ZBX_PROC_FLAG & ZBX_PROC_MASK))
 #if (__FreeBSD_version) < 500000
 					pct_value = ((float)(proc[i].ZBX_PROC_RSSIZE + UPAGES) / mem_pages) * 100.0;
@@ -441,6 +474,7 @@
 #endif
 				else
 					pct_value = 0.0;
+#endif
 				break;
 			case ZBX_TSIZE:
 				byte_value = proc[i].ZBX_PROC_TSIZE * pagesize;
@@ -644,6 +678,28 @@
 		if (zbx_proc_stat != ZBX_PROC_STAT_ALL)
 		{
 			switch (zbx_proc_stat) {
+#if defined(__DragonFly__)
+			case ZBX_PROC_STAT_RUN:
+				if (ZBX_PROC_RUNNING(proc[i]))
+					stat_ok = 1;
+				break;
+			case ZBX_PROC_STAT_TRACE:
+				if (SSTOP == proc[i].ZBX_PROC_STAT)
+					stat_ok = 1;
+				break;
+			case ZBX_PROC_STAT_ZOMB:
+				if (SZOMB == proc[i].ZBX_PROC_STAT)
+					stat_ok = 1;
+				break;
+			case ZBX_PROC_STAT_SLEEP:
+				if (ZBX_PROC_SLEEPING(proc[i]) && ZBX_PROC_SINTR(proc[i]))
+					stat_ok = 1;
+				break;
+			case ZBX_PROC_STAT_DISK:
+				if (ZBX_PROC_SLEEPING(proc[i]) && !ZBX_PROC_SINTR(proc[i]))
+					stat_ok = 1;
+				break;
+#else
 			case ZBX_PROC_STAT_RUN:
 				if (SRUN == proc[i].ZBX_PROC_STAT)
 					stat_ok = 1;
@@ -672,6 +728,7 @@
 					stat_ok = 1;
 				break;
 #endif
+#endif
 			}
 		}
 		else
@@ -703,6 +760,18 @@
 {
 	char	*state;
 
+#if defined(__DragonFly__)
+	if (ZBX_PROC_RUNNING(*proc))
+		state = zbx_strdup(NULL, "running");
+	else if (ZBX_PROC_SLEEPING(*proc))
+		state = zbx_strdup(NULL, ZBX_PROC_SINTR(*proc) ? "sleeping" : "disk sleep");
+	else if (SZOMB == proc->ZBX_PROC_STAT)
+		state = zbx_strdup(NULL, "zombie");
+	else if (SSTOP == proc->ZBX_PROC_STAT)
+		state = zbx_strdup(NULL, "tracing stop");
+	else
+		state = zbx_strdup(NULL, "other");
+#else
 	switch (proc->ZBX_PROC_STAT)
 	{
 		case SRUN:
@@ -728,6 +797,7 @@
 		default:
 			state = zbx_strdup(NULL, "other");
 	}
+#endif
 
 	return state;
 }
@@ -741,7 +811,7 @@
 	struct passwd			*usrinfo;
 	zbx_vector_proc_data_ptr_t	proc_data_ctx;
 	struct zbx_json			j;
-#if (__FreeBSD_version) < 500000
+#if !defined(__DragonFly__) && (__FreeBSD_version) < 500000
 	int				mem_pages;
 #else
 	unsigned long			mem_pages;
@@ -894,7 +964,11 @@
 			sz = 0;
 			mib_thread[0] = CTL_KERN;
 			mib_thread[1] = KERN_PROC;
+#if defined(__DragonFly__)
+			mib_thread[2] = KERN_PROC_PID | KERN_PROC_FLAG_LWP;
+#else
 			mib_thread[2] = KERN_PROC_PID | KERN_PROC_INC_THREAD;
+#endif
 			mib_thread[3] = proc[i].ZBX_PROC_PID;
 			mibs_thread = 4;
 
@@ -915,7 +989,7 @@
 			{
 				proc_data = (proc_data_t *)zbx_malloc(NULL, sizeof(proc_data_t));
 
-#if (__FreeBSD_version) < 500000
+#if !defined(__DragonFly__) && (__FreeBSD_version) < 500000
 				proc_data->tid = proc_data->jid = 0;
 				proc_data->tname = NULL;
 #else
@@ -973,6 +1047,9 @@
 			proc_data->cputime_user = proc[i].ZBX_PROC_UTIME;
 			proc_data->cputime_system = proc[i].ZBX_PROC_STIME;
 
+#if defined(__DragonFly__)
+			proc_data->pmem = ((float)proc[i].ZBX_PROC_RSSIZE / mem_pages) * 100.0;
+#else
 			if (0 != (proc[i].ZBX_PROC_FLAG & ZBX_PROC_MASK))
 			{
 #if (__FreeBSD_version) < 500000
@@ -983,10 +1060,11 @@
 			}
 			else
 				proc_data->pmem = 0.0;
+#endif
 
 			if (ZBX_PROC_MODE_PROCESS == zbx_proc_mode)
 			{
-#if (__FreeBSD_version) < 500000
+#if !defined(__DragonFly__) && (__FreeBSD_version) < 500000
 				proc_data->jid = 0;
 #else
 				proc_data->jid = proc[i].ZBX_PROC_JID;
