#include <base/hooking.hpp>
#include <base/features.hpp>

#include <Item/ItemDirector.hpp>

namespace base
{
    void hooks::Item_ItemDirector_calcBeforeStructure(Item::ItemDirector *_this)
    {
        features::network::item_slot_remover(_this);

        auto drive_during_sync = features::mode::drive_during_sync::before(_this->m_mode_manager);

        g_hooking->m_Item_ItemDirector_hook.get_original<decltype(&Item_ItemDirector_calcBeforeStructure)>(hooks::Director_calcBeforeStructure_index)(_this);

        features::mode::drive_during_sync::after(_this->m_mode_manager, drive_during_sync);
    }
}