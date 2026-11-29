#include <base/entries.hpp>

#include <base/settings.hpp>

#include <format>

namespace base
{
    void entries::item::emulate_item_delay_frame_menu(CTRPluginFramework::MenuEntry *entry)
    {
        auto keyboard = CTRPluginFramework::Keyboard(entry->Name());
		keyboard.DisplayTopScreen = true;
        keyboard.IsHexadecimal(false);

        auto &emulate_item_delay_frame = g_settings.m_options.item.emulate_item_delay_frame;

		while (true)
		{
            keyboard.Populate(std::vector<std::string>
            {
                std::format("Frame ({})", emulate_item_delay_frame.frame)
            });

			auto const choice = keyboard.Open();
            if (choice < 0)
                break;

            switch (choice)
            {
                case 0: keyboard.Open(emulate_item_delay_frame.frame, emulate_item_delay_frame.frame); break;
            }
        }
    }
}