// SPDX-License-Identifier: GPL-3.0-or-later
#include <infiltratr/gadtools/menus.hpp>

namespace {
int32_t measure(void *,const char *label,int32_t size) {return IntuiTextLength(label,size);}
void print(void *context,IfMenuRectV1 r,const char *label,int32_t size,uint32_t colour,int32_t align) {
    PrintIText(*static_cast<Canvas *>(context),{r.x,r.y,r.w,r.h},label,colour,size,align-1);
}
unsigned menuKey(unsigned key) {
    using namespace desktop;
    switch(key) {
        case escape:return IF_MENU_ESCAPE;
        case enter:return IF_MENU_ENTER;
        case up:return IF_MENU_UP;
        case down:return IF_MENU_DOWN;
        case left:return IF_MENU_LEFT;
        case right:return IF_MENU_RIGHT;
        case home:return IF_MENU_HOME;
        case end:return IF_MENU_END;
        case f1:return IF_MENU_F1;
        case f9+1:return IF_MENU_F10;
        case f11:return IF_MENU_F11;
        case del:return IF_MENU_DELETE;
        case prior:return IF_MENU_PAGE_UP;
        case next:return IF_MENU_PAGE_DOWN;
        default:return key;
    }
}
}

// Own all strings and arrays borrowed by the C interfaces for the lifetime of the strip.
struct MenuStrip::Data {
    std::vector<MenuGroup> definitions;
    std::vector<IfMenuGroupV1> groups;
    std::vector<std::vector<IfMenuItemV1>> rows;
    IfMenuLayoutV1 layout{};
    IfMenuStateV1 state{};
    int index(const Text &name) const {
        for(size_t i=0;i<definitions.size();++i) if(definitions[i].name==name) return int(i);
        return -1;
    }
};
MenuStrip::MenuStrip()=default;
MenuStrip::~MenuStrip()=default;
bool CreateMenusA(MenuStrip &strip,std::vector<MenuGroup> definitions,int titles,int width,int height,int popupWidth) {
    if(definitions.empty() || definitions.size()>IF_MENU_LIMIT) return false;
    auto owned=std::make_unique<MenuStrip::Data>();
    auto &d=*owned;
    d.definitions=std::move(definitions);
    d.groups.resize(d.definitions.size());
    d.rows.resize(d.groups.size());
    for(size_t i=0;i<d.groups.size();++i) {
        auto &group=d.definitions[i];
        if(group.name.empty() || group.entries.empty() || group.entries.size()>IF_MENU_ITEM_LIMIT) return false;
        auto &items=d.rows[i];
        items.reserve(group.entries.size());
        for(auto &entry:group.entries) {
            IfMenuItemV1 item{};
            if(entry.id=="-") item.flags=IF_MENU_SEPARATOR;
            else {
                if(auto standard=infiltratr_gadtools_v1()->command(entry.id.c_str())) {
                    if(entry.label.empty()) {
                        entry.label=standard->label;
                        item.mnemonic=standard->mnemonic;
                    }
                    if(entry.shortcut.empty() && standard->shortcut) entry.shortcut=standard->shortcut;
                    if(standard->shortcut && entry.shortcut==standard->shortcut) {
                        item.key=standard->key;item.modifiers=standard->modifiers;
                    }
                }
                if(!entry.literal) {
                    if(auto mnemonic=shortcut(entry.label)) item.mnemonic=uint8_t(mnemonic);
                    entry.label=withoutKey(entry.label);
                }
                item.command=entry.id.c_str();
                item.label=entry.label.c_str();
                item.shortcut=entry.shortcut.c_str();
                if(!entry.child.empty()) {
                    item.flags=IF_MENU_BRANCH;
                    item.child=d.index(entry.child);
                }
            }
            items.push_back(item);
        }
        d.groups[i]={group.name.c_str(),uint8_t(group.name[0]),items.data(),int(items.size())};
    }
    if(!LayoutMenusA(&d.layout,sizeof(d.layout),d.groups.data(),int(d.groups.size()),titles,
                     width,height,measure,nullptr)) return false;
    if(popupWidth>=64) for(int i=0;i<d.layout.count;++i)
        d.layout.metrics[i].width=std::min(width,popupWidth);
    if(!SetMenuStrip(&d.state,sizeof(d.state),&d.layout)) return false;
    strip.data=std::move(owned);
    return true;
}
bool MenuStrip::open() const {return data && data->state.depth>0;}
int MenuStrip::barHeight() const {return data?data->layout.bar_height:0;}
void MenuStrip::dismiss() {
    if(!data) return;
    const char *command=nullptr;
    IfMenuEventV1 e{};e.kind=IF_MENU_DISMISS;
    infiltratr_intuition_v1()->event(&data->state,&e,&command);
}
bool MenuStrip::popup(const Text &name,int x,int y) {
    if(!data) return false;
    int i=data->index(name);
    return i>=0 && infiltratr_intuition_v1()->popup(&data->state,i,x,y);
}
void MenuStrip::update(const std::function<bool(const Text &)> &enabled,
                       const std::function<bool(const Text &)> &checked) {
    if(!data) return;
    for(size_t i=0;i<data->rows.size();++i) {
        for(size_t j=0;j<data->rows[i].size();++j) {
            auto &item=data->rows[i][j];
            if(item.flags & (IF_MENU_SEPARATOR|IF_MENU_BRANCH)) continue;
            const auto &id=data->definitions[i].entries[j].id;
            if(enabled(id)) OnMenu(&item); else OffMenu(&item);
            if(checked(id)) item.flags|=IF_MENU_CHECKED; else item.flags&=~IF_MENU_CHECKED;
        }
    }
}
unsigned MenuStrip::handle(const desktop::Event &e,Text &command) {
    command.clear();
    if(!data) return IF_MENU_PASS;
    using desktop::Event;
    IfMenuEventV1 input{};
    input.x=e.x;input.y=e.y;
    if(e.kind==Event::motion) input.kind=IF_MENU_MOVE;
    else if(e.kind==Event::button && (e.code==4 || e.code==5)) {
        input.kind=IF_MENU_WHEEL;input.steps=e.code==4?-2:2;
    } else if(e.kind==Event::button && e.code==1) input.kind=IF_MENU_PRESS;
    else if(e.kind==Event::button && open()) {dismiss();return IF_MENU_CONSUMED|IF_MENU_REPAINT;}
    else if(e.kind==Event::key) {
        input.kind=IF_MENU_KEY;input.key=menuKey(e.code);
        if(e.has(desktop::alt)) input.modifiers|=IF_MENU_ALT;
        if(e.has(desktop::ctrl)) input.modifiers|=IF_MENU_CTRL;
        if(e.has(desktop::shift)) input.modifiers|=IF_MENU_SHIFT;
    } else return IF_MENU_PASS;
    const char *selected=nullptr;
    auto result=infiltratr_intuition_v1()->event(&data->state,&input,&selected);
    if(selected) command=selected;
    return result;
}
void MenuStrip::paint(Canvas &c) const {
    if(!data || c.w!=data->layout.width || c.h!=data->layout.height) return;
    IfMenuCanvasV1 target{sizeof(target),c.pixels.data(),c.pixels.size(),c.w,&c,print,measure};
    infiltratr_intuition_v1()->paint(&data->state,&target,nullptr);
}

void ToolBar::draw(Canvas &c,int y,const std::vector<ToolButton> &tools,const Text &hover,int alignRight) {
    buttons.clear();
    c.fill({0,y,c.w,42},raised);
    int x=8;
    for(size_t i=0;i<tools.size();++i) {
        auto &tool=tools[i];
        int remaining=int(tools.size()-i)-1;
        if(int(i)==alignRight) x=std::max(x,c.w-(remaining+1)*39-9);
        int w=tool.symbol?38:IntuiTextLength(tool.label,13)+22;
        if(x+w>c.w-(remaining?40:2)) {
            Box b{c.w-37,y+4,32,34};
            PrintIText(c,b,"…",ink,18,0);buttons.emplace_back(b,"overflow");break;
        }
        Box b{x,y+4,w,34};buttons.emplace_back(b,tool.id);
        Colour col=tool.enabled?ink:muted;
        if(tool.active || hover==tool.id) c.round(b,6,tool.active?selected:edge);
        if(tool.symbol) c.icon(b,tool.id,col);
        else PrintIText(c,b,tool.label,col,13,0);
        x+=w+1;
    }
}
Text ToolBar::hit(int x,int y) const {
    for(auto &button:buttons) if(button.first.contains(x,y)) return button.second;
    return {};
}
