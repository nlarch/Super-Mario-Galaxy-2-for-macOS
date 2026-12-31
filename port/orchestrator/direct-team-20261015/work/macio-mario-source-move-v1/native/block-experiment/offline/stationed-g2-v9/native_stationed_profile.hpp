#pragma once
#include <revolution/dvd.h>
namespace NativeStationedG2 {
inline bool active() {
    const DVDDiskID* d = DVDGetCurrentDiskID();
    return d && d->gameName[0]=='S' && d->gameName[1]=='B' && d->gameName[2]=='4' && d->gameName[3]=='E' && d->company[0]=='0' && d->company[1]=='1';
}
inline bool common(u32 tag) { return tag==0 || tag==1 || tag==5 || tag==7; }
inline bool others(u32 tag) { return tag==2 || tag==6 || tag==8; }
inline bool player(u32 tag, bool mario) { return tag==(mario ? 3u : 4u); }
inline bool mount(u32 tag) { return tag>=1 && tag<=8; }
inline bool resource(u32 tag) { return tag>=3 && tag<=6; }
inline bool layout(u32 tag) { return tag==7 || tag==8; }
}
