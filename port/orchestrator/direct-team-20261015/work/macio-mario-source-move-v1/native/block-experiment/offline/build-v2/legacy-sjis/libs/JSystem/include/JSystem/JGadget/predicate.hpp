#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/JGadget/predicate.hpp"
#pragma once

#include <revolution/types.h>

namespace JGadget {

    namespace {

        template < typename T >
        class TPRIsEnd_value_ {
        public:
            TPRIsEnd_value_(T _end) : end(_end) {
            }

            template < typename U >
            inline bool operator()(U const other) {
                return other == end;
            }

        private:
            T end;
        };

        template < typename T >
        class TPRIsEqual_pointer_ {
        public:
            TPRIsEqual_pointer_(const T* _ptr) : ptr(_ptr) {
            }

            bool operator()(const T& other) {
                return &other == ptr;
            }

        private:
            const T* ptr;
        };

    }  // namespace

}  // namespace JGadget
