#pragma once
#include <cstdint>
#include <cstring>
namespace mario_keyboard_scene {
inline float bitsFloat(std::uint32_t bits){float value;std::memcpy(&value,&bits,4);return value;}
struct Triangle{float positions[3][3],normal[3];std::uint32_t prism_id;};
inline const Triangle triangles[22]={
{ {{bitsFloat(3292528640u),bitsFloat(0u),bitsFloat(3292528640u)},{bitsFloat(3292528640u),bitsFloat(0u),bitsFloat(1145044992u)},{bitsFloat(1145044994u),bitsFloat(0u),bitsFloat(1145044994u)}}, {bitsFloat(0u),bitsFloat(1065353216u),bitsFloat(0u)}, 1},
{ {{bitsFloat(3292528640u),bitsFloat(0u),bitsFloat(3292528640u)},{bitsFloat(1145044994u),bitsFloat(0u),bitsFloat(1145044994u)},{bitsFloat(1145044992u),bitsFloat(0u),bitsFloat(3292528640u)}}, {bitsFloat(0u),bitsFloat(1065353216u),bitsFloat(0u)}, 2},
{ {{bitsFloat(3267362816u),bitsFloat(0u),bitsFloat(3267362816u)},{bitsFloat(3267362816u),bitsFloat(0u),bitsFloat(1119879168u)},{bitsFloat(3267362816u),bitsFloat(1128267777u),bitsFloat(1119879170u)}}, {bitsFloat(3212836864u),bitsFloat(0u),bitsFloat(0u)}, 3},
{ {{bitsFloat(3267362816u),bitsFloat(0u),bitsFloat(3267362816u)},{bitsFloat(3267362816u),bitsFloat(1128267777u),bitsFloat(1119879170u)},{bitsFloat(3267362816u),bitsFloat(1128267776u),bitsFloat(3267362816u)}}, {bitsFloat(3212836864u),bitsFloat(0u),bitsFloat(0u)}, 4},
{ {{bitsFloat(1119879168u),bitsFloat(0u),bitsFloat(3267362816u)},{bitsFloat(1119879168u),bitsFloat(1128267777u),bitsFloat(1119879170u)},{bitsFloat(1119879168u),bitsFloat(0u),bitsFloat(1119879168u)}}, {bitsFloat(1065353216u),bitsFloat(0u),bitsFloat(0u)}, 5},
{ {{bitsFloat(1119879168u),bitsFloat(0u),bitsFloat(3267362816u)},{bitsFloat(1119879168u),bitsFloat(1128267776u),bitsFloat(3267362816u)},{bitsFloat(1119879168u),bitsFloat(1128267777u),bitsFloat(1119879170u)}}, {bitsFloat(1065353216u),bitsFloat(0u),bitsFloat(0u)}, 6},
{ {{bitsFloat(3267362816u),bitsFloat(0u),bitsFloat(3267362816u)},{bitsFloat(1119879170u),bitsFloat(0u),bitsFloat(1119879170u)},{bitsFloat(3267362816u),bitsFloat(0u),bitsFloat(1119879168u)}}, {bitsFloat(0u),bitsFloat(3212836864u),bitsFloat(0u)}, 7},
{ {{bitsFloat(3267362816u),bitsFloat(0u),bitsFloat(3267362816u)},{bitsFloat(1119879168u),bitsFloat(0u),bitsFloat(3267362816u)},{bitsFloat(1119879170u),bitsFloat(0u),bitsFloat(1119879170u)}}, {bitsFloat(0u),bitsFloat(3212836864u),bitsFloat(0u)}, 8},
{ {{bitsFloat(3267362816u),bitsFloat(1128267776u),bitsFloat(3267362816u)},{bitsFloat(3267362816u),bitsFloat(1128267776u),bitsFloat(1119879168u)},{bitsFloat(1119879170u),bitsFloat(1128267776u),bitsFloat(1119879170u)}}, {bitsFloat(0u),bitsFloat(1065353216u),bitsFloat(0u)}, 9},
{ {{bitsFloat(3267362816u),bitsFloat(1128267776u),bitsFloat(3267362816u)},{bitsFloat(1119879170u),bitsFloat(1128267776u),bitsFloat(1119879170u)},{bitsFloat(1119879168u),bitsFloat(1128267776u),bitsFloat(3267362816u)}}, {bitsFloat(0u),bitsFloat(1065353216u),bitsFloat(0u)}, 10},
{ {{bitsFloat(3267362816u),bitsFloat(0u),bitsFloat(3267362816u)},{bitsFloat(3267362816u),bitsFloat(1128267776u),bitsFloat(3267362816u)},{bitsFloat(1119879170u),bitsFloat(1128267777u),bitsFloat(3267362816u)}}, {bitsFloat(0u),bitsFloat(0u),bitsFloat(3212836864u)}, 11},
{ {{bitsFloat(3267362816u),bitsFloat(0u),bitsFloat(3267362816u)},{bitsFloat(1119879170u),bitsFloat(1128267777u),bitsFloat(3267362816u)},{bitsFloat(1119879168u),bitsFloat(0u),bitsFloat(3267362816u)}}, {bitsFloat(0u),bitsFloat(0u),bitsFloat(3212836864u)}, 12},
{ {{bitsFloat(3267362816u),bitsFloat(0u),bitsFloat(1119879168u)},{bitsFloat(1119879170u),bitsFloat(1128267777u),bitsFloat(1119879168u)},{bitsFloat(3267362816u),bitsFloat(1128267776u),bitsFloat(1119879168u)}}, {bitsFloat(0u),bitsFloat(0u),bitsFloat(1065353216u)}, 13},
{ {{bitsFloat(3267362816u),bitsFloat(0u),bitsFloat(1119879168u)},{bitsFloat(1119879168u),bitsFloat(0u),bitsFloat(1119879168u)},{bitsFloat(1119879170u),bitsFloat(1128267777u),bitsFloat(1119879168u)}}, {bitsFloat(0u),bitsFloat(0u),bitsFloat(1065353216u)}, 14},
{ {{bitsFloat(3292528640u),bitsFloat(0u),bitsFloat(3292528640u)},{bitsFloat(3292528640u),bitsFloat(1132462080u),bitsFloat(3292528640u)},{bitsFloat(3292528640u),bitsFloat(1132462080u),bitsFloat(1145044992u)}}, {bitsFloat(1065353216u),bitsFloat(0u),bitsFloat(0u)}, 15},
{ {{bitsFloat(3292528640u),bitsFloat(0u),bitsFloat(3292528640u)},{bitsFloat(3292528640u),bitsFloat(1132462080u),bitsFloat(1145044992u)},{bitsFloat(3292528640u),bitsFloat(0u),bitsFloat(1145044992u)}}, {bitsFloat(1065353216u),bitsFloat(0u),bitsFloat(0u)}, 16},
{ {{bitsFloat(1145044992u),bitsFloat(0u),bitsFloat(3292528640u)},{bitsFloat(1145044992u),bitsFloat(1132462080u),bitsFloat(1145044992u)},{bitsFloat(1145044992u),bitsFloat(1132462080u),bitsFloat(3292528640u)}}, {bitsFloat(3212836864u),bitsFloat(0u),bitsFloat(0u)}, 17},
{ {{bitsFloat(1145044992u),bitsFloat(0u),bitsFloat(3292528640u)},{bitsFloat(1145044992u),bitsFloat(0u),bitsFloat(1145044992u)},{bitsFloat(1145044992u),bitsFloat(1132462080u),bitsFloat(1145044992u)}}, {bitsFloat(3212836864u),bitsFloat(0u),bitsFloat(0u)}, 18},
{ {{bitsFloat(3292528640u),bitsFloat(0u),bitsFloat(3292528640u)},{bitsFloat(1145044992u),bitsFloat(1132462080u),bitsFloat(3292528640u)},{bitsFloat(3292528640u),bitsFloat(1132462080u),bitsFloat(3292528640u)}}, {bitsFloat(0u),bitsFloat(0u),bitsFloat(1065353216u)}, 19},
{ {{bitsFloat(3292528640u),bitsFloat(0u),bitsFloat(3292528640u)},{bitsFloat(1145044992u),bitsFloat(0u),bitsFloat(3292528640u)},{bitsFloat(1145044992u),bitsFloat(1132462080u),bitsFloat(3292528640u)}}, {bitsFloat(0u),bitsFloat(0u),bitsFloat(1065353216u)}, 20},
{ {{bitsFloat(3292528640u),bitsFloat(0u),bitsFloat(1145044992u)},{bitsFloat(3292528640u),bitsFloat(1132462080u),bitsFloat(1145044992u)},{bitsFloat(1145044992u),bitsFloat(1132462080u),bitsFloat(1145044992u)}}, {bitsFloat(0u),bitsFloat(0u),bitsFloat(3212836864u)}, 21},
{ {{bitsFloat(3292528640u),bitsFloat(0u),bitsFloat(1145044992u)},{bitsFloat(1145044992u),bitsFloat(1132462080u),bitsFloat(1145044992u)},{bitsFloat(1145044992u),bitsFloat(0u),bitsFloat(1145044992u)}}, {bitsFloat(0u),bitsFloat(0u),bitsFloat(3212836864u)}, 22},
};
}
