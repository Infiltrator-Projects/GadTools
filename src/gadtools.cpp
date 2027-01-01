// SPDX-License-Identifier: GPL-3.0-or-later
#include <infiltratr/gadtools_v1.h>
#include <stddef.h>
#include "menu_defaults.hpp"
#include "menu_metrics.hpp"
#include <string.h>

#define COUNT(a) ((int32_t)(sizeof(a) / sizeof((a)[0])))
#define ITEM(id, name, shortcut, key, mods, mnemonic) \
    { id, name, shortcut, key, mods, mnemonic, 0, 0 }
#define RULE { NULL, NULL, NULL, 0, 0, 0, IF_MENU_SEPARATOR, 0 }

static const IfMenuItemV1 file_items[] = {
    ITEM("new", "New", "Ctrl+N", 'n', IF_MENU_CTRL, 'n'),
    ITEM("open", "Open…", "Ctrl+O", 'o', IF_MENU_CTRL, 'o'),
    RULE,
    ITEM("save", "Save", "Ctrl+S", 's', IF_MENU_CTRL, 's'),
    ITEM("saveas", "Save As…", "Ctrl+Shift+S", 's', IF_MENU_CTRL | IF_MENU_SHIFT, 'a'),
    ITEM("print", "Print…", "Ctrl+P", 'p', IF_MENU_CTRL, 'p'),
    RULE,
    ITEM("close", "Close", "Ctrl+W", 'w', IF_MENU_CTRL, 'c'),
    ITEM("quit", "Quit", "Ctrl+Q", 'q', IF_MENU_CTRL, 'q')
};

static const IfMenuItemV1 edit_items[] = {
    ITEM("undo", "Undo", "Ctrl+Z", 'z', IF_MENU_CTRL, 'u'),
    ITEM("redo", "Redo", "Ctrl+Shift+Z", 'z', IF_MENU_CTRL | IF_MENU_SHIFT, 'r'),
    RULE,
    ITEM("cut", "Cut", "Ctrl+X", 'x', IF_MENU_CTRL, 't'),
    ITEM("copy", "Copy", "Ctrl+C", 'c', IF_MENU_CTRL, 'c'),
    ITEM("paste", "Paste", "Ctrl+V", 'v', IF_MENU_CTRL, 'p'),
    ITEM("all", "Select All", "Ctrl+A", 'a', IF_MENU_CTRL, 'a'),
    RULE,
    ITEM("preferences", "Preferences…", "Ctrl+,", ',', IF_MENU_CTRL, 'f')
};

static const IfMenuItemV1 view_items[] = {
    ITEM("toolbar", "Toolbar", NULL, 0, 0, 't'),
    ITEM("status", "Status Bar", NULL, 0, 0, 's'),
    RULE,
    ITEM("fullscreen", "Full Screen", "F11", IF_MENU_F11, 0, 'f'),
    ITEM("in", "Zoom In", "+", '+', 0, 'i'),
    ITEM("out", "Zoom Out", "−", '-', 0, 'o'),
    ITEM("normal", "Actual Size", "Ctrl+0", '0', IF_MENU_CTRL, 'a'),
    ITEM("fit", "Best Fit", "F", 'f', 0, 'b')
};

static const IfMenuItemV1 go_items[] = {
    ITEM("previous", "Previous", "Left", IF_MENU_LEFT, 0, 'p'),
    ITEM("next", "Next", "Right", IF_MENU_RIGHT, 0, 'n'),
    ITEM("first", "First", "Home", IF_MENU_HOME, 0, 'f'),
    ITEM("last", "Last", "End", IF_MENU_END, 0, 'l')
};

static const IfMenuItemV1 help_items[] = {
    ITEM("help", "Keyboard Shortcuts", "F1", IF_MENU_F1, 0, 'k'),
    ITEM("about", "About", NULL, 0, 0, 'a')
};

static const IfMenuGroupV1 standard[] = {
    { "File", 'f', file_items, COUNT(file_items) },
    { "Edit", 'e', edit_items, COUNT(edit_items) },
    { "View", 'v', view_items, COUNT(view_items) },
    { "Go", 'g', go_items, COUNT(go_items) },
    { "Help", 'h', help_items, COUNT(help_items) }
};

const IfMenuItemV1 *menuDefaults::command(const char *id)
{
    if (!id || !*id) return NULL;
    for (int i = 0; i < COUNT(standard); ++i) {
        for (int j = 0; j < standard[i].count; ++j) {
            const IfMenuItemV1 *item = &standard[i].items[j];
            if (item->command && !strcmp(id, item->command)) return item;
        }
    }
    return NULL;
}

int menuDefaults::position(const char *title) {
    for(int i=0;i<COUNT(standard);++i)
        if(!strcmp(standard[i].title,title)) return i;
    return COUNT(standard);
}

static int measure_width(IfMenuMeasureV1 measure, void *ctx, const char *s, int size)
{
    if (!s || !*s) return 0;
    int w = measure(ctx, s, size);
    return w < 0 || w > 1048576 ? -1 : w;
}

int LayoutMenuItemsA(IfMenuLayoutV1 *layout, int32_t i, IfMenuMeasureV1 measure, void *ctx)
{
    if (!layout || !measure || !layout->groups || i < 0 || i >= layout->count ||
        layout->count > IF_MENU_LIMIT || layout->padding != 4 || layout->row_height != 26 ||
        layout->rule_height != 7) return 0;
    const IfMenuGroupV1 *g = &layout->groups[i];
    if (!g->items || g->count < 1 || g->count > IF_MENU_ITEM_LIMIT) return 0;
    IfMenuMetricsV1 metrics = layout->metrics[i];
    IfMenuMetricsV1 *m = &metrics;
    int labels = 0, shortcuts = 0;
    m->height = 2 * layout->padding;
    for (int j = 0; j < g->count; ++j) {
        const IfMenuItemV1 *item = &g->items[j];
        if (item->flags & IF_MENU_SEPARATOR) {
            m->height += layout->rule_height;
            continue;
        }
        if (!item->label || !*item->label) return 0;
        /* Forward indices mean a submenu can never refer back to an ancestor. */
        if (item->flags & IF_MENU_BRANCH) {
            if (item->child <= i || item->child < layout->titles || item->child >= layout->count) return 0;
        } else if (!item->command || !*item->command) return 0;
        int label = measure_width(measure, ctx, item->label, layout->label_size);
        int key = measure_width(measure, ctx, item->flags & IF_MENU_BRANCH ?
                                "›" : item->shortcut, layout->shortcut_size);
        if (label < 0 || key < 0) return 0;
        if (label > labels) labels = label;
        if (key > shortcuts) shortcuts = key;
        m->height += layout->row_height;
    }
    m->width = labels + shortcuts + 52;
    if (m->width < 160) m->width = 160;
    if (m->width > layout->width) m->width = layout->width;
    layout->metrics[i] = metrics;
    return 1;
}

int LayoutMenusA(IfMenuLayoutV1 *out, uint32_t capacity, const IfMenuGroupV1 *groups,
                  int32_t count, int32_t titles, int32_t width, int32_t height,
                  IfMenuMeasureV1 measure, void *ctx)
{
    if (!out || capacity < sizeof(*out) || !groups || !measure ||
        count < 1 || count > IF_MENU_LIMIT || titles < 0 || titles > count ||
        width < 64 || width > 1048576 || height < (titles ? 62 : 34) ||
        height > 1048576) return 0;
    IfMenuLayoutV1 bar{};
    bar.size = sizeof(bar);
    bar.version = IF_MENU_ABI;
    bar.groups = groups;
    bar.count = count;
    bar.titles = titles;
    bar.width = width;
    bar.height = height;
    bar.bar_height = titles ? 28 : 0;
    bar.row_height = gadtools::menuMetrics.row;
    bar.rule_height = gadtools::menuMetrics.separator;
    bar.padding = gadtools::menuMetrics.padding;
    bar.label_size = gadtools::menuMetrics.labelSize;
    bar.shortcut_size = gadtools::menuMetrics.keySize;
    int x = 6;
    for (int i = 0; i < count; ++i) {
        const IfMenuGroupV1 *g = &groups[i];
        if (!g->items || g->count < 1 || g->count > IF_MENU_ITEM_LIMIT) return 0;
        IfMenuMetricsV1 *m = &bar.metrics[i];
        if (i < titles) {
            if (!g->title || !*g->title) return 0;
            int w = measure_width(measure, ctx, g->title, bar.label_size);
            if (w < 0) return 0;
            m->title = IfMenuRectV1{x, 0, w + 21, bar.bar_height};
            x += m->title.w;
        }
        if (!LayoutMenuItemsA(&bar, i, measure, ctx)) return 0;
    }
    if (titles && x + 6 > width) {
        /* Preserve access to every title when the window becomes narrow. */
        int space = width - 12;
        if (space < titles * 12) return 0;
        for (int i = 0; i < titles; ++i) {
            bar.metrics[i].title.x = 6 + space * i / titles;
            bar.metrics[i].title.w = space * (i + 1) / titles - space * i / titles;
        }
    }
    *out = bar;
    return 1;
}

