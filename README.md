# GadTools

GadTools is a C++17 implementation of the shared desktop controls.
The Debian package and native installer each install only `/System/Libraries/Interface/GadTools.so` and documentation.
They build from this repository alone. The running library opens Intuition for drawing and window events.

## Menus

GadTools keeps the standard File, Edit, View, Go and Help order. Applications choose their commands.
`CreateMenusA` owns the menu definitions. `LayoutMenusA` and `LayoutMenuItemsA` calculate positions.
Give a standard command its ID and leave the caption and shortcut empty to use the defaults. A custom caption can still inherit the shortcut. After `CreateMenusA`, `MenuStrip::command` returns the resolved entry for toolbars, tooltips and keyboard help. Read it again after rebuilding the strip.
The same enabled shortcuts work with the menu bar hidden. The toolbar uses the same geometry for painting and mouse input.

## Gadgets

`CreateContext` groups controls. `CreateGadgetA` creates a control, `GT_SetGadgetAttrsA` changes its state,
`GT_RefreshWindow` repaints it, `GT_GetIMsg` receives events and `GT_FilterIMsg` processes input. ASL owns the file chooser layout.
The public names follow gadtools.library in AmigaOS 2.04. Calls use this project's C++17 types.

## Hosted controls

[visual.hpp](include/infiltratr/visual.hpp) describes a borrowed VisualInfo returned
by GetVisualInfoA. Its typed operations build gadget trees, group mutually exclusive
toggles, update transfer gauges, filter commands by selection and size popup menus.
Hosted and native menus share dimensions and standard command captions. The caller
provides rendering operations, its model and actions. No toolkit library is linked.
