# GadTools

`gadtools.so` supplies shared menu definitions and layout for Infiltrator applications.
An application can take a whole menu, select standard commands or mix in its own commands.
[Intuition](https://github.com/Infiltrator-Projects/Intuition) handles painting and user input.

## Choosing commands

The standard groups are File, Edit, View, Go and Help. The application decides which groups to show.
For example, a program that only opens files and closes its window can use two entries.

```c
#include <infiltratr/gadtools_v1.h>

int build_file_menu(IfMenuLayoutV1 *bar, IfMenuGroupV1 *file, IfMenuItemV1 items[2],
                    int width, int height, IfMenuMeasureV1 measure, void *context)
{
    const IfGadToolsV1 *gt = infiltratr_gadtools_v1();
    items[0] = *gt->command("open");
    items[1] = *gt->command("close");
    *file = (IfMenuGroupV1){"File", 'f', items, 2};
    return gt->layout(bar, sizeof(*bar), file, 1, 1, width, height, measure, context);
}
```

The standard Open command has the label Open… and the Ctrl+O shortcut.
When Intuition returns `open`, the application decides how to handle it.
An image viewer can ask FileRequester to choose a picture.

## Layout and ownership

Load `/System/Libraries/gadtools.so` and resolve `infiltratr_gadtools_v1`.
The [C header](include/infiltratr/gadtools_v1.h) defines the version and size checks.
The library owns its read-only standard definitions. Applications own their copies, strings, group arrays and layout.
Keep these alive until the menu is no longer in use. Keep the library loaded while using its strings.
Changing checked or disabled flags requires a repaint. Changes to text, group membership, fonts or window size require a fresh layout.

The measurement callback returns text width in pixels for the requested font size, or a negative value on failure.
The first groups form the menu bar. Remaining groups are available as context menus and submenus.
A branch refers to a later group by index. This keeps navigation finite.
Layout returns zero on invalid input and preserves the previous layout.

## Native menus and gadgets

[menus.hpp](include/infiltratr/gadtools/menus.hpp) declares `CreateMenusA` for an ordered set of groups, including submenus and popups.
It owns the strings and rows for the window. `LayoutMenusA` measures the titles and calls `LayoutMenuItemsA` for each group.
Intuition attaches the result and handles selection. The application supplies commands and decides when they are available.
`ToolBar` handles button drawing, overflow and pointer positions.

[dialog.hpp](include/infiltratr/gadtools/dialog.hpp) provides `CreateContext`, `CreateGadgetA`, `GT_SetGadgetAttrsA`,
`GT_RefreshWindow` and `GT_FilterIMsg`. A Dialog holds its own focus, edit position and scroll state.
The names follow the Amiga APIs. The native interface uses C++17 values and arrays of options.
FileRequester owns the layout and navigation of the file chooser.

## Build

GitHub Actions builds the Linux amd64 shared object and stages it with its headers and the pinned Intuition build in the `gadtools-amd64` artifact.
Both projects use the same [menu data structures](include/infiltratr/menu_v1.h).
The library has no graphical toolkit dependency.
