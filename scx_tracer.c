#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/btf.h>
#include <linux/bpf.h>
#include <linux/btf_ids.h>

#define CREATE_TRACE_POINTS
#include "trace/events/scx_tracer.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Perfetto");
MODULE_DESCRIPTION("scx_tracer: A kernel module for tracing SCX events.");
MODULE_VERSION("0.1");

//BPF kfunc
__bpf_kfunc void scx_custom_trace_event_begin(const char *name__str);
__bpf_kfunc void scx_custom_trace_event_end(void);
__bpf_kfunc void scx_custom_trace_event_instant(const char *name__str);

__bpf_kfunc_start_defs();

__bpf_kfunc void scx_custom_trace_event_begin(const char *name__str){
    trace_scx_custom_trace_event('B', name__str);
}

__bpf_kfunc void scx_custom_trace_event_end(void){
    trace_scx_custom_trace_event('E', "");
}

__bpf_kfunc void scx_custom_trace_event_instant(const char *name__str){
    trace_scx_custom_trace_event('I', name__str);
}

BTF_KFUNCS_START(scx_marker_kfuncs)
BTF_ID_FLAGS(func, scx_custom_trace_event_begin, 0)
BTF_ID_FLAGS(func, scx_custom_trace_event_end, 0)
BTF_ID_FLAGS(func, scx_custom_trace_event_instant, 0)
BTF_KFUNCS_END(scx_marker_kfuncs);

static const struct btf_kfunc_id_set scx_marker_kfunc_set = {
    .owner = THIS_MODULE,
    .set = &scx_marker_kfuncs,
};

__bpf_kfunc_end_defs();

static int __init ticker_init(void)
{
    int ret = register_btf_kfunc_id_set(BPF_PROG_TYPE_STRUCT_OPS, &scx_marker_kfunc_set);
    if (ret) {
        pr_err("scx_tracer: failed to register kfunc set: %d\n", ret);
        return ret;
    }

    pr_info("scx_tracer: Initializing...\n");
    pr_info("scx_tracer: View events under /sys/kernel/tracing/events/scx_tracer/\n");

    return 0;
}

static void __exit ticker_exit(void)
{
    pr_info("scx_tracer: Exiting...\n");
    pr_info("scx_tracer: stopped and module unloaded.\n");
}

module_init(ticker_init);
module_exit(ticker_exit);
