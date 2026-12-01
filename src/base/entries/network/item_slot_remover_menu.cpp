#include <base/entries.hpp>

#include <base/menu.hpp>
#include <base/settings.hpp>
#include <base/utils.hpp>

#include <base/services/message_service.hpp>

#include <magic_enum/magic_enum_all.hpp>

#include <format>
#include <ranges>

namespace base
{
    void entries::network::item_slot_remover_menu(CTRPluginFramework::MenuEntry *entry)
    {
        auto keyboard = CTRPluginFramework::Keyboard();
		keyboard.DisplayTopScreen = true;
        keyboard.IsHexadecimal(false);

        auto &item_slot_remover = g_settings.m_options.network.item_slot_remover;

        auto const items = magic_enum::enum_values<Item::eItemSlot>() | std::views::filter([](auto const id) { return id >= Item::eItemSlot::Banana && id <= Item::eItemSlot::KouraR3 && id != Item::eItemSlot::Test3 && id != Item::eItemSlot::Test4; }) | std::ranges::to<std::vector>();

        while (true)
        {
            keyboard.GetMessage() = entry->Name();
            keyboard.Populate(std::vector<std::string>
            {
                std::format("Delay ({})", item_slot_remover.delay),
                std::format("{} ({})", g_message_service->get(LMS_MessageID::Items), item_slot_remover.items.size()),
            });

            auto const choice = keyboard.Open();
            if (choice < 0)
                break;

            switch (choice)
            {
                case 0:
                {
                    keyboard.GetMessage() = entry->Name() + "\nDelay";
                    keyboard.Open(item_slot_remover.delay, item_slot_remover.delay);
                    break;
                }
                case 1:
                {
                    keyboard.GetMessage() = entry->Name() + "\n" + g_message_service->get(LMS_MessageID::Items);

                    while (true)
                    {
                        auto const all = std::ranges::all_of(items, [&](auto const &item) { return item_slot_remover.items.contains(item); });

                        auto options = std::vector<std::string>{ std::format("[All] ({})", menu::toggle_name(all)) };
                        for (auto const &item : items)
                            options.push_back(std::format("{} ({})", utils::item_name(item), menu::toggle_name(item_slot_remover.items.contains(item))));
                        keyboard.Populate(options);

                        auto const choice = keyboard.Open();
                        if (choice < 0)
                            break;

                        switch (choice)
                        {
                            case 0:
                            {
                                if (all)
                                    item_slot_remover.items.clear();
                                else
                                    item_slot_remover.items.insert(items.begin(), items.end());
                                break;
                            }
                            default:
                            {
                                auto const item = items.at(choice - 1);
                                if (item_slot_remover.items.contains(item))
                                    item_slot_remover.items.erase(item);
                                else
                                    item_slot_remover.items.emplace(item);
                                break;
                            }
                        }
                    }

                    break;
                }
            }
        }
    }
}