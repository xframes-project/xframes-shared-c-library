#ifndef XFRAMES_TRANSACTION_H
#define XFRAMES_TRANSACTION_H

#if defined(_WIN32)
#if defined(XFRAMES_SHARED_BUILD)
#define XF_API __declspec(dllexport)
#else
#define XF_API __declspec(dllimport)
#endif
#else
#define XF_API __attribute__((visibility("default")))
#endif

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct xf_surface xf_surface;
/* All strings are UTF-8. Results are borrowed until the next call on this handle.
 * Callers serialize handle access and must copy strings before another call.
 * Null results indicate an unknown native outcome: inspect xf_last_error, then quarantine.
 * No C++ exceptions cross this ABI. Headless creation runs the production commit path. */
XF_API unsigned xf_abi_version(void);
XF_API const char* xf_last_error(void);
XF_API xf_surface* xf_create(void);
/* Additive ABI-1 Windows extension. At most one rendered surface per process.
 * options: {title,width,height,visible,diagnostics}; creation waits for initialization.
 * The renderer owns its Windows thread. Events are queued, never reentrant into callers. */
XF_API xf_surface* xf_create_window(const char* options);
XF_API const char* xf_poll_events(xf_surface* surface);
XF_API const char* xf_frame(xf_surface* surface);
/* Commands: {op:"close"}, {op:"resize",width,height}, {op:"screenshot",path}.
 * Screenshot completion/error arrives in the event queue. */
XF_API int xf_window_command(xf_surface* surface, const char* command);
XF_API const char* xf_apply(xf_surface* surface, const char* wire);
/* Additive ABI-1 extension: forward one widget operation, such as a table's or plot's
 * {op:"setData",...} or {op:"appendData",...}, to a live node created by xf_apply.
 * operation is a JSON object with a string "op". Returns 1 once the widget has handled it,
 * serialized with commits. Returns 0 and sets xf_last_error for malformed JSON, a missing op,
 * an unknown node or a quarantined surface. Operation names a widget does not know are ignored. */
XF_API int xf_element_op(xf_surface* surface, int id, const char* operation);
/* Additive ABI-1 extension: replace a log view's text, or append to it. utf8 is length bytes, not
 * NUL-terminated, and may hold NULs; length 0 clears (set) or does nothing (append). Nothing is parsed.
 * Returns 1 once the widget holds the text, serialized with commits, or 0 and sets xf_last_error for a
 * null surface, a null utf8 with a nonzero length, an unknown node, a node that is not a
 * clipped-multi-line-text-renderer, or a quarantined surface. */
XF_API int xf_set_text(xf_surface* surface, int id, const char* utf8, size_t length);
XF_API int xf_append_text(xf_surface* surface, int id, const char* utf8, size_t length);
/* Additive ABI-1 extension: replace one series of a line or scatter plot or of a composite plot's line or
 * bars item, or append to it; a scatter plot and a line or bars item (plot-item-line, plot-item-bars) have
 * series 0. xy is count x, y pairs of doubles, interleaved; count 0 clears the series (set) or does nothing
 * (append). The series keeps its newest dataPointsLimit points. Returns 1 once the widget holds the points,
 * serialized with commits, or 0 and sets xf_last_error for a null surface, a null xy with a nonzero count,
 * an unknown node, a node that is not a plot-line, plot-scatter, plot-item-line or plot-item-bars, a series
 * index the node does not have, or a quarantined surface. */
XF_API int xf_set_points(xf_surface* surface, int id, int series, const double* xy, size_t count);
XF_API int xf_append_points(xf_surface* surface, int id, int series, const double* xy, size_t count);
/* Additive ABI-1 extension: replace a composite plot's candles item's (plot-item-candles) rows. rows is
 * count rows of five doubles each: time, open, high, low and close; count 0 clears them. There is no
 * append. The item keeps its newest dataPointsLimit rows. Returns 1 once the item holds the rows,
 * serialized with commits, or 0 and sets xf_last_error for a null surface, a null rows with a nonzero
 * count, an unknown node, a node that is not a candles item, or a quarantined surface. */
XF_API int xf_set_candles(xf_surface* surface, int id, const double* rows, size_t count);
XF_API const char* xf_state(xf_surface* surface);
XF_API const char* xf_diagnostics(xf_surface* surface);
/* Success proves safe release. On failure retain the handle and dependent resources. */
XF_API int xf_destroy(xf_surface* surface);

#ifdef __cplusplus
}
#endif
#endif
