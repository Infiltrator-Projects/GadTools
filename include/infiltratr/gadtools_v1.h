#ifndef INFILTRATR_GADTOOLS_V1_H
#define INFILTRATR_GADTOOLS_V1_H

#include <infiltratr/menu_v1.h>

#ifdef __cplusplus
extern "C" {
#endif

#define IF_GADTOOLS_PATH "/System/Libraries/gadtools.so"

typedef int32_t (*IfMenuMeasureV1)(void *context, const char *text, int32_t size);

int LayoutMenuItemsA(IfMenuLayoutV1 *layout, int32_t i, IfMenuMeasureV1 measure, void *ctx);
int LayoutMenusA(IfMenuLayoutV1 *out, uint32_t capacity, const IfMenuGroupV1 *groups,
                  int32_t count, int32_t titles, int32_t width, int32_t height,
                  IfMenuMeasureV1 measure, void *ctx);

typedef struct IfGadToolsV1 {
    uint32_t size, version;
    /* Read-only standard definitions, valid until the library is unloaded.
       Copy a definition before adjusting its label or flags. */
    const IfMenuItemV1 *(*command)(const char *id);
    const IfMenuGroupV1 *(*defaults)(int32_t *count);
    /* The first titles groups are visible. Remaining groups are popups.
       Failure returns zero and leaves the caller's output untouched. */
    int (*layout)(IfMenuLayoutV1 *out, uint32_t capacity,
                  const IfMenuGroupV1 *groups, int32_t count, int32_t titles,
                  int32_t width, int32_t height, IfMenuMeasureV1 measure, void *context);
} IfGadToolsV1;

typedef const IfGadToolsV1 *(*IfGetGadToolsV1)(void);
const IfGadToolsV1 *infiltratr_gadtools_v1(void);

#ifdef __cplusplus
}
#endif
#endif
