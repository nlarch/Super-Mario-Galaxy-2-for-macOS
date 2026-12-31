#pragma once
#include <cstdint>
#include <limits>
namespace SourceFollowPolicy {
enum class Phase : unsigned { Empty, Constructing, Cold, Activating, Active, Touching, Consumed, Retired };
enum class Tail : unsigned { None, Pending, Done };
struct Child { Phase phase=Phase::Empty; Tail tail=Tail::None; std::uint64_t activation=0; bool award=false; };
inline bool construct(Child& c) {if(c.phase!=Phase::Empty)return false;c.phase=Phase::Constructing;return true;}
inline bool cold(Child& c) {if(c.phase!=Phase::Constructing)return false;c.phase=Phase::Cold;return true;}
inline bool activate(Child& c,bool idle) {
 if(!idle||(c.phase!=Phase::Cold&&c.phase!=Phase::Active&&c.phase!=Phase::Consumed)||
    c.activation==std::numeric_limits<std::uint64_t>::max())return false;
 ++c.activation;c.award=false;c.phase=Phase::Activating;return true;
}
inline bool activated(Child& c){if(c.phase!=Phase::Activating)return false;c.phase=Phase::Active;return true;}
inline bool beginTail(Child& c) {
 if(c.tail!=Tail::None||c.phase==Phase::Empty||c.phase==Phase::Constructing||c.phase==Phase::Touching||c.phase==Phase::Retired)return false;
 c.tail=Tail::Pending;return true;
}
inline bool finishTail(Child& c){if(c.tail!=Tail::Pending)return false;c.tail=Tail::Done;return true;}
inline bool touch(Child& c,bool idle){if(!idle||c.phase!=Phase::Active||c.tail!=Tail::Done||!c.activation)return false;c.phase=Phase::Touching;c.award=false;return true;}
inline bool enterCounter(bool& entered){if(entered)return false;entered=true;return true;}
inline bool award(Child& c){if(c.phase!=Phase::Touching||c.award)return false;c.award=true;return true;}
inline bool touched(Child& c,bool got){if(c.phase!=Phase::Touching||c.award!=got)return false;c.phase=Phase::Consumed;return true;}
inline bool retire(Child& c){if(c.phase==Phase::Touching)return false;c.phase=Phase::Retired;return true;}
inline unsigned contribution(unsigned c){return c<999?c+1:999;}
inline unsigned total(unsigned generated,unsigned follow){const unsigned sum=generated+follow;return sum<999?sum:999;}
}
