#pragma once

#include <vector>
#include <iostream>

#include "types.h"
#include "handle.h"

namespace btm::platform {
    constexpr _UINT32 INDEX_BITS = 20;
    constexpr _UINT32 GEN_BITS = 12;

    constexpr _UINT32 INDEX_MASK = (1u << INDEX_BITS) - 1u;
    constexpr _UINT32 GEN_MASK = (1u << GEN_BITS) - 1u;

    inline _UINT32 makeHandle(_UINT32 index, _UINT32 generation) {
        return (generation << INDEX_BITS) | index;
    }

    inline _UINT32 handleIndex(_UINT32 h) {
        return h & INDEX_MASK;
    }

    inline _UINT32 handleGeneration(_UINT32 h) {
        return (h >> INDEX_BITS) & GEN_MASK;
    }

    template<typename T>
    struct Slot {
        T resource;
        bool alive = false;
        _UINT32 generation = 0;
        std::string debugName;
    };

    template<typename T>
    class HandleManager {
    public:
        using Handle = _UINT32;

        HandleManager() {

        }
        ~HandleManager() {
            cleanup();
            leakReport();
        }

        void cleanup()
        {
            for (auto& slot : slots)
                if (slot.alive) {
                    slot.resource.destroy(); // GPU free
                    slot.alive = false;
                }
        }

        GenericHandle create(auto&&... args)
        {
            _UINT32 index = findFreeSlot();
            Slot<T>& slot = slots[index];

            slot.resource = T(std::forward<decltype(args)>(args)...);
            slot.resource.create(); // GPU allocation
            slot.alive = true;
            slot.generation++;

            GenericHandle gh;
            return GenericHandle(makeHandle(index, slot.generation));
        }

        T* get(GenericHandle gh)
        {
            _UINT32 index = handleIndex(gh);
            _UINT32 gen = handleGeneration(gh);

            if (index >= slots.size()) return nullptr;

            Slot<T>& slot = slots[index];
            if (!slot.alive || slot.generation != gen)
                return nullptr;

            return &slot.resource;
        }

        void destroy(GenericHandle gh)
        {
            _UINT32 index = handleIndex(gh);
            _UINT32 gen = handleGeneration(gh);

            if (index >= slots.size()) return;

            Slot<T>& slot = slots[index];
            if (slot.alive && slot.generation == gen) {
                slot.resource.destroy(); // GPU free
                slot.alive = false;
            }
        }

        void leakReport() const
        {
            for (size_t i = 0; i < slots.size(); ++i)
                if (slots[i].alive)
                    std::cout << "LEAK: slot " << i << " (" << slots[i].debugName << ")\n";
        }

    private:
        std::vector<Slot<T>> slots;

        _UINT32 findFreeSlot()
        {
            _UINT32 slotCount = static_cast<_UINT32>(slots.size());
            for (_UINT32 i = 0; i < slotCount; ++i)
                if (!slots[i].alive)
                    return i;

            slots.emplace_back(); // Add a new slot
            return slots.size() - 1;
        }
    };
} // namespace btm
    