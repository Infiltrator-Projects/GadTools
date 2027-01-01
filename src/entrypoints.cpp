// SPDX-License-Identifier: GPL-3.0-or-later
#include <infiltratr/gadtools/dialog.hpp>
#include <infiltratr/gadtools/menus.hpp>

extern "C" bool MenuActive(const MenuStrip &self) {
    return self.open();
}
extern "C" int MenuBarHeight(const MenuStrip &self) {
    return self.barHeight();
}
extern "C" void DismissMenus(MenuStrip &self) {
    return self.dismiss();
}
extern "C" bool OpenPopupMenu(MenuStrip &self, const Text & a0, int a1, int a2) {
    return self.popup(a0, std::move(a1), std::move(a2));
}
extern "C" void UpdateMenus(MenuStrip &self, const std::function<bool(const Text &)> & a0, const std::function<bool(const Text &)> & a1) {
    return self.update(a0, a1);
}
extern "C" unsigned FilterMenuEvent(MenuStrip &self, const desktop::Event & a0, Text & a1) {
    return self.handle(a0, a1);
}
extern "C" void RefreshMenus(const MenuStrip &self, Canvas & a0) {
    return self.paint(a0);
}
extern "C" int RunDialog(Dialog &self) {
    return self.run();
}
extern "C" void FocusGadget(Dialog &self, int a0, bool a1) {
    return self.highlight(std::move(a0), std::move(a1));
}
extern "C" void DrawTextEntry(const TextEntry &self, Canvas & a0, Box a1, bool a2, Text a3) {
    return self.draw(a0, std::move(a1), std::move(a2), std::move(a3));
}
extern "C" bool EditTextEntry(TextEntry &self, const Event & a0, Window & a1) {
    return self.edit(a0, a1);
}
extern "C" void DrawToolbar(ToolBar &self, Canvas & a0, int a1, const std::vector<ToolButton> & a2, const Text & a3, int a4) {
    return self.draw(a0, std::move(a1), a2, a3, std::move(a4));
}
extern "C" Text ToolbarItemAt(const ToolBar &self, int a0, int a1) {
    return self.hit(std::move(a0), std::move(a1));
}
