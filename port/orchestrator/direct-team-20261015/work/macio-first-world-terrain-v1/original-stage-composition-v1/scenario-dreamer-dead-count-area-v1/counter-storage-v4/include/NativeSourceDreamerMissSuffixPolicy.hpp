#pragma once
namespace NativeSourceDreamerMissSuffixPolicy {
struct Fields { bool allowed; bool active; unsigned short counter; };
inline void reset(Fields& fields) {
    // Source59-flag initialize + table36 counter/default record28, independently pinned.
    fields.allowed=false; fields.active=false; fields.counter=0;
}
inline bool exportable(const Fields& fields) {
    return !fields.allowed && !fields.active && fields.counter==0;
}
inline void advance(Fields& fields) {
    if (!fields.allowed || fields.active) return;
    unsigned next=static_cast<unsigned>(fields.counter)+1u;
    if(next>65535u) next=65535u;
    if(next%6u==0) { fields.active=true; next=0; }
    fields.counter=static_cast<unsigned short>(next);
}
}
