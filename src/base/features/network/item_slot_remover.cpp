#include <base/features.hpp>

#include <base/menu.hpp>
#include <base/settings.hpp>
#include <base/utils.hpp>

#include <base/game/item/kart_item.hpp>

#include <Item/ItemDirector.hpp>
#include <Net/NetworkEngine.hpp>
#include <Net/NetworkItemSlotMgr.hpp>

namespace base
{
    void features::network::item_slot_remover(Item::ItemDirector *_this)
    {
        if (g_menu->m_item_slot_remover_entry->IsActivated())
        {
            for (auto const &pair : (*g_pointers->m_network_engine)->m_network_item_slot_mgr->m_buffer.m_node_id_pair_list)
            {
                if (pair.id >= _this->m_kart_items.size())
                    continue;

                auto *kart_item = static_cast<game::item::kart_item *>(_this->m_kart_items.at(pair.id));

                if (pair.node->hasObtainedItem() && g_settings.m_options.network.item_slot_remover.items.contains(pair.node->m_stock_item))
                {
                    if (!kart_item->m_item_slot_remover.sent && (++kart_item->m_item_slot_remover.count > g_settings.m_options.network.item_slot_remover.delay))
                    {
                        auto buffer = Net::NetworkItemEventDataMgr::SSelfMove{};
                        buffer.player_id = pair.id;
                        utils::send_item_event(Item::eItemType::Tail, Net::NetworkItemEventDataMgr::EEventType::SelfMove, &buffer, sizeof(buffer), 0);
                        
                        kart_item->m_item_slot_remover.count = 0;
                        kart_item->m_item_slot_remover.sent = true;
                    }
                }
                else
                {
                    kart_item->m_item_slot_remover.count = 0;
                    kart_item->m_item_slot_remover.sent = false;
                }
            }
        }
    }
}