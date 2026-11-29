#include <base/features.hpp>

#include <base/menu.hpp>
#include <base/pointers.hpp>
#include <base/settings.hpp>

#include <Item/ItemObj/ItemObjBase.hpp>

namespace base
{
    bool features::item::emulate_item_delay_frame::calc(Item::ItemObjBase *_this)
    {
        if (g_menu->m_emulate_item_delay_frame_entry->IsActivated())
        {
            // Run the original calls without the net checks
            g_pointers->m_Item_ItemObjBase_calcImpl(_this);
            g_pointers->m_Item_ItemObjBase_calcRecovery(_this);

            return true;
        }

        return false;
    }

    void features::item::emulate_item_delay_frame::move(Item::ItemObjBase *_this)
    {
        if (g_menu->m_emulate_item_delay_frame_entry->IsActivated())
            _this->m_delay_frame = g_settings.m_options.item.emulate_item_delay_frame.frame;
    }
}