# GadTools

GadTools is a C++17 implementation of the shared desktop controls.
The Debian package and native installer each install only `/System/Libraries/gadtools.so` and documentation.
They build from this repository alone. The running library opens Intuition for drawing and window events.

## Menus

`GetDefaultMenus` supplies File, Edit, View, Go and Help. Applications choose their commands.
`CreateMenusA` owns the menu definitions. `LayoutMenusA` and `LayoutMenuItemsA` calculate positions.
`DrawToolbar` and `ToolbarItemAt` share the same button geometry.

## Gadgets

`CreateContext` groups controls. `CreateGadgetA` creates a control, `GT_SetGadgetAttrsA` changes its state,
`GT_RefreshWindow` repaints it and `GT_FilterIMsg` processes input. ASL owns the file chooser layout.
The native calls use C++17 types and the corresponding Amiga names.
