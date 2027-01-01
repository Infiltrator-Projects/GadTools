# GadTools

GadTools is a C++17 implementation of the shared desktop controls.
The Debian package and native installer each install only `/System/Libraries/gadtools.so` and documentation.
They build from this repository alone. The running library opens Intuition for drawing and window events.

## Menus

GadTools keeps the standard File, Edit, View, Go and Help order. Applications choose their commands.
`CreateMenusA` owns the menu definitions. `LayoutMenusA` and `LayoutMenuItemsA` calculate positions.
The toolbar uses the same geometry for painting and mouse input.

## Gadgets

`CreateContext` groups controls. `CreateGadgetA` creates a control, `GT_SetGadgetAttrsA` changes its state,
`GT_RefreshWindow` repaints it, `GT_GetIMsg` receives events and `GT_FilterIMsg` processes input. ASL owns the file chooser layout.
The public names follow gadtools.library in AmigaOS 2.04. Calls use this project's C++17 types.
