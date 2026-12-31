#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/nw4r/include/nw4r/ut/inlines.h"
#pragma once

namespace nw4r {
    namespace ut {
        class NonCopyable {
        protected:
            inline NonCopyable() {
            }
            inline ~NonCopyable() {
            }

        private:
            NonCopyable(const NonCopyable&);
            const NonCopyable& operator=(const NonCopyable&);
        };

        template < typename T >
        inline T BitExtract(T bits, int pos, int len = 1) {
            const T mask = static_cast< T >((1UL << len) - 1);
            return static_cast< T >((bits >> pos) & mask);
        }

        namespace {
            template < typename T >
            inline T Min(T a, T b) {
                return (a > b) ? b : a;
            }

            template < typename T >
            inline T Max(T a, T b) {
                return (a < b) ? b : a;
            }
        };  // namespace
    };  // namespace ut
};  // namespace nw4r
