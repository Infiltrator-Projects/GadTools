// SPDX-License-Identifier: GPL-3.0-or-later
#include <infiltratr/visual.hpp>
#include "menu_defaults.hpp"
#include "menu_metrics.hpp"
#include <algorithm>

namespace gadtools {
namespace {
// Build composite controls in display order. Toggle groups and nested
// containers belong to this construction, never to a global window list.
void *build(const Renderer &r,const Gadget &node) {
    void *object=r.create(node);
    if(!object) return nullptr;
    if(node.result) *node.result=object;
    if(node.child) r.append(object,node.child,node.kind);
    if(node.kind==Kind::Toggle && node.group) r.group(object,node.group);
    void *first=nullptr;
    for(std::size_t i=0;i<node.count;++i) {
        const auto &child=node.children[i];
        void *part=build(r,child);
        if(!part) continue;
        if(child.kind==Kind::Toggle && !child.group) {
            if(first) r.group(part,first);
            else first=part;
        }
        r.append(object,part,node.kind);
    }
    return object;
}

bool valid(const Gadget &node,unsigned depth) {
    if(depth>=32 || (node.count && !node.children) || node.count>65536 ||
       node.spacing<0 || node.width< -1 || node.height< -1) return false;
    if(node.child && node.count) return false;
    if(node.count && node.kind!=Kind::Row && node.kind!=Kind::Column &&
       (node.count!=1 || (node.kind!=Kind::Scroller && node.kind!=Kind::Button &&
                          node.kind!=Kind::Toggle && node.kind!=Kind::Popup))) return false;
    for(std::size_t i=0;i<node.count;++i)
        if(!valid(node.children[i],depth+1)) return false;
    return true;
}

void *create(const Renderer &renderer,const Gadget &node) {
    if(!renderer.create || !renderer.group || !renderer.append || !valid(node,0)) return nullptr;
    return build(renderer,node);
}

bool enabled(Scope scope,std::size_t n) {
    switch(scope) {
    case Scope::Always: return true;
    case Scope::NoSelection: return !n;
    case Scope::SingleSelection: return n==1;
    case Scope::MultiSelection: return n>1;
    case Scope::AnySelection: return n!=0;
    }
    return false;
}

Gauge progress(const Progress &p) {
    const bool bytes=p.totalBytes!=0;
    const auto total=bytes?p.totalBytes:p.totalItems;
    const auto done=bytes?p.bytes:p.items;
    Gauge value{bytes?Gauge::Bytes:Gauge::Items,!total,
                total?std::min(1.0,double(done)/double(total)):0.0};
    if(p.cancelled) value.phase=Gauge::Cancelling;
    else if(!total) value.phase=Gauge::Preparing;
    else if(done>=total) value.phase=Gauge::Finishing;
    return value;
}

void sections(Section *items,std::size_t count) {
    if(!items) return;
    bool previous=false;
    for(std::size_t i=0;i<count;++i) {
        items[i].divider=previous && items[i].hasActions;
        previous=previous || items[i].hasActions;
    }
}

MenuSize popup(int width,int height,int screenW,int screenH) {
    // Leave space for panels, popup shadow and the native screen edge.
    const int maxH=std::max(menuMetrics.row,screenH>96?screenH-96:menuMetrics.row);
    const int maxW=std::max(1,screenW>32?screenW-32:1);
    const bool scroll=height>maxH;
    return {std::clamp(width,std::min(160,maxW),maxW),
            std::clamp(height,menuMetrics.row,maxH),scroll};
}

const char *caption(const char *id,const char *fallback) {
    const auto *item=menuDefaults::command(id);
    return item && item->label?item->label:fallback;
}
}

const VisualInfo *GetVisualInfoA(std::size_t size) {
    static const VisualInfo visual{sizeof(VisualInfo),menuMetrics,create,enabled,
                                   progress,sections,popup,caption};
    return size==sizeof(visual)?&visual:nullptr;
}
} // namespace gadtools
