#undef TRACE_SYSTEM
#define TRACE_SYSTEM scx_tracer

#if !defined(_TRACE_SCX_TRACER_H_) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_SCX_TRACER_H_

#include <linux/tracepoint.h>

TRACE_EVENT(scx_custom_trace_event,
    TP_PROTO(
        char track_event_type,
        const char *slice_name
    ),
    TP_ARGS(track_event_type, slice_name),
    TP_STRUCT__entry(
        __field(char, track_event_type)
        __string(slice_name, slice_name)
    ),
    TP_fast_assign(
        __entry->track_event_type = track_event_type;
        __assign_str(slice_name);
    ),
    TP_printk(
        "type=%c slice_name=%s",
        __entry->track_event_type,
        __get_str(slice_name)
    )
);

#endif /* _TRACE_SCX_TRACER_H_ */

/* This part must be outside protection */
#include <trace/define_trace.h>
