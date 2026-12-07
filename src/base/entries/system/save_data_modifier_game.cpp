#include <base/entries.hpp>

#include <base/menu.hpp>
#include <base/pointers.hpp>
#include <base/utils.hpp>

#include <base/game/system/flag.hpp>

#include <base/services/message_service.hpp>

#include <System/GameSetting.hpp>
#include <System/RootSystem.hpp>
#include <System/SystemSaveData.hpp>

#include <magic_enum/magic_enum_all.hpp>

#include <format>
#include <map>
#include <set>

struct entry_t
{
    u32 id;
    std::string name;

    bool operator<(entry_t const &other) const { return name < other.name; }
};

using entry_set_t = std::set<entry_t>;
using entry_map_t = std::map<entry_t, entry_set_t>;

namespace base
{
    std::string record_name(RaceSys::EGrandPrixRecord);
    entry_map_t load_map();

    void entries::system::save_data_modifier_game(CTRPluginFramework::MenuEntry *entry)
    {
        if (g_pointers->m_system_save_data == nullptr)
        {
            CTRPluginFramework::MessageBox(entry->Name(), "Save data not found.")();
            return;
        }

        auto keyboard = CTRPluginFramework::Keyboard();
        keyboard.DisplayTopScreen = true;
        keyboard.IsHexadecimal(false);

        auto &player_flag_save_data = g_pointers->m_system_save_data->m_data.m_player_flag_save_data;
        auto &grand_prix_data = g_pointers->m_system_save_data->m_data.m_grand_prix_data;
        auto const game_setting = System::g_root_system->get_game_setting();

        auto main_choice = int{ -1 };

        while (true)
        {
        _main:
            keyboard.GetMessage() = entry->Name() + "\n";
            keyboard.Populate(std::vector<std::string>
            {
                std::format("{} ({})", g_message_service->get(LMS_MessageID::VR), player_flag_save_data.m_flag_data.profile_data.get_vr()),
                std::format("{} ({})", g_message_service->get(LMS_MessageID::Wins), player_flag_save_data.m_flag_data.wins),
                std::format("{} ({})", g_message_service->get(LMS_MessageID::Losses), player_flag_save_data.m_flag_data.losses),
                std::format("{} ({})", g_message_service->get(LMS_MessageID::CoinsCollected), player_flag_save_data.m_flag_data.coins),
                std::format("{} ({})", g_message_service->get(LMS_MessageID::StreetPassTags), player_flag_save_data.m_flag_data.streetpass_tags),
                std::format("Title ({})", utils::title_name(player_flag_save_data.m_flag_data.profile_data.get_title())),
                std::format("{} Unlocks", g_message_service->get(LMS_MessageID::GrandPrix_2)),
                std::format("{} Ratings", g_message_service->get(LMS_MessageID::GrandPrix_2)),
                std::format("Gyro Usages ({})", std::ranges::fold_left(player_flag_save_data.m_flag_data.gyro_usages, 0, std::plus<>{})),
                std::format("{}", g_message_service->get(LMS_MessageID::MarioKartChannel)),
                std::format("{} ({}, {})", g_message_service->get(LMS_MessageID::Region), game_setting->m_country_id, (game_setting->m_simple_address.id & 0xFF0000) >> 16),
                std::format("Globe ({}, {})", game_setting->m_simple_address.latitude, game_setting->m_simple_address.longitude),
            });
            keyboard.ChangeSelectedEntry(main_choice);

            auto const choice = keyboard.Open();
            if (choice < 0)
                break;

            main_choice = choice;

            switch (choice)
            {
                case 0:
                {
                    keyboard.GetMessage() += g_message_service->get(LMS_MessageID::VR);
                    auto vr = player_flag_save_data.m_flag_data.profile_data.get_vr();
                    if (keyboard.Open(vr, vr) == 0)
                        player_flag_save_data.m_flag_data.profile_data.set_vr(vr);
                    break;
                }
                case 1:
                {
                    keyboard.GetMessage() += g_message_service->get(LMS_MessageID::Wins);
                    keyboard.Open(player_flag_save_data.m_flag_data.wins, player_flag_save_data.m_flag_data.wins);
                    break;
                }
                case 2:
                {
                    keyboard.GetMessage() += g_message_service->get(LMS_MessageID::Losses);
                    keyboard.Open(player_flag_save_data.m_flag_data.losses, player_flag_save_data.m_flag_data.losses);
                    break;
                }
                case 3:
                {
                    keyboard.GetMessage() += g_message_service->get(LMS_MessageID::CoinsCollected);
                    keyboard.Open(player_flag_save_data.m_flag_data.coins, player_flag_save_data.m_flag_data.coins);
                    break;
                }
                case 4:
                {
                    keyboard.GetMessage() += g_message_service->get(LMS_MessageID::StreetPassTags);
                    keyboard.Open(player_flag_save_data.m_flag_data.streetpass_tags, player_flag_save_data.m_flag_data.streetpass_tags);
                    break;
                }
                case 5:
                {
                    keyboard.GetMessage() += "Title";

                    auto options = std::vector<std::string>();
                    magic_enum::enum_for_each<RaceSys::ETitleType>([&](auto const id)
                    {
                        if (id != RaceSys::ETitleType::DEFAULT && id != RaceSys::ETitleType::MAX)
                            options.push_back(std::format("{}", utils::title_name(id())));
                    });
                    keyboard.Populate(options);

                    auto const choice = keyboard.Open();
                    if (choice < 0)
                        break;

                    player_flag_save_data.m_flag_data.profile_data.set_title(magic_enum::enum_value<RaceSys::ETitleType>(choice + 1));
                    break;
                }
                case 6:
                {
                    keyboard.GetMessage() += g_message_service->get(LMS_MessageID::GrandPrix_2) + " Unlocks";

                    while (true)
                    {
                        auto options = std::vector<std::string>();
                        magic_enum::enum_for_each<RaceSys::EGrandPrixID>([&](auto const id)
                        {
                            if (id != RaceSys::EGrandPrixID::MAX && id != RaceSys::EGrandPrixID::INVALID)
                                options.push_back(std::format("{} ({})", g_message_service->get(std::to_underlying(LMS_MessageID::Cups_begin) + std::to_underlying(id())), menu::toggle_name(game::system::flag::get(id))));
                        });
                        keyboard.Populate(options);

                        auto const choice = keyboard.Open();
                        if (choice < 0)
                            break;

                        auto const id = magic_enum::enum_value<RaceSys::EGrandPrixID>(choice);
                        game::system::flag::toggle(id);
                    }

                    break;
                }
                case 7:
                {
                    while (true)
                    {
                        keyboard.GetMessage() = entry->Name() + "\n" + g_message_service->get(LMS_MessageID::GrandPrix_2) + " Ratings";

                        auto options_engine = std::vector<std::string>
                        {
                            g_message_service->get(LMS_MessageID::Engine_50cc),
                            g_message_service->get(LMS_MessageID::Engine_100cc),
                            g_message_service->get(LMS_MessageID::Engine_150cc),
                            g_message_service->get(LMS_MessageID::Engine_Mirror),
                        };
                        keyboard.Populate(options_engine);

                        auto const choice_engine = keyboard.Open();
                        if (choice_engine < 0)
                            break;

                        while (true)
                        {
                            keyboard.GetMessage() = entry->Name() + "\n" + g_message_service->get(LMS_MessageID::GrandPrix_2) + " Ratings\n" + options_engine.at(choice_engine);

                            auto options_cup = std::vector<std::string>();
                            magic_enum::enum_for_each<RaceSys::EGrandPrixID>([&](auto const id)
                            {
                                if (id != RaceSys::EGrandPrixID::MAX && id != RaceSys::EGrandPrixID::INVALID)
                                    options_cup.push_back(std::format("{}", magic_enum::enum_name(id())));
                            });
                            keyboard.Populate(options_cup);

                            auto const choice_cup = keyboard.Open();
                            if (choice_cup < 0)
                                break;

                            auto &data = grand_prix_data.m_grand_prix_cup_data[choice_cup].m_grand_prix_one_data[choice_engine];

                            while (true)
                            {
                                keyboard.GetMessage() = entry->Name() + "\n" + g_message_service->get(LMS_MessageID::GrandPrix_2) + " Ratings\n" + options_engine.at(choice_engine) + "\n" + options_cup.at(choice_cup);

                                keyboard.Populate(std::vector<std::string>
                                {
                                    std::format("Completed ({})", menu::toggle_name(data.completed)),
                                    std::format("Record ({})", record_name(static_cast<RaceSys::EGrandPrixRecord>(data.record))),
                                    std::format("Trophy ({})", magic_enum::enum_name(static_cast<RaceSys::EGrandPrixTrophy>(data.trophy))),
                                });

                                auto const choice = keyboard.Open();
                                if (choice < 0)
                                    break;

                                switch (choice)
                                {
                                    case 0: data.completed ^= true; break;
                                    case 1:
                                    {
                                        auto options = std::vector<std::string>();
                                        magic_enum::enum_for_each<RaceSys::EGrandPrixRecord>([&](auto const id)
                                        {
                                            options.push_back(record_name(id()));
                                        });
                                        keyboard.Populate(options);

                                        auto const choice = keyboard.Open();
                                        if (choice < 0)
                                            break;

                                        data.record = choice;
                                        break;
                                    }
                                    case 2:
                                    {
                                        auto options = std::vector<std::string>();
                                        magic_enum::enum_for_each<RaceSys::EGrandPrixTrophy>([&](auto const id)
                                        {
                                            options.push_back(std::string(magic_enum::enum_name(id())));
                                        });
                                        keyboard.Populate(options);

                                        auto const choice = keyboard.Open();
                                        if (choice < 0)
                                            break;

                                        data.trophy = choice;
                                        break;
                                    }
                                }
                            }
                        }
                    }

                    break;
                }
                case 8:
                {
                    keyboard.GetMessage() += "Gyro Usages";

                    auto &gyro_usages = player_flag_save_data.m_flag_data.gyro_usages;

                    while (true)
                    {
                        auto options = std::vector<std::string>{ "[All]" };
                        std::for_each(std::begin(gyro_usages), std::end(gyro_usages), [&](auto const &u) { options.push_back(std::format("{}", u)); });
                        keyboard.Populate(options);

                        auto const choice = keyboard.Open();
                        if (choice < 0)
                            break;

                        switch (choice)
                        {
                            case 0:
                            {
                                auto value = std::remove_cvref_t<decltype(*gyro_usages)>{};
                                if (keyboard.Open(value, value) == 0)
                                    std::fill(std::begin(gyro_usages), std::end(gyro_usages), value);
                                break;
                            }
                            default:
                            {
                                auto &usage = gyro_usages[choice - 1];
                                keyboard.Open(usage, usage);
                                break;
                            }
                        }
                    }

                    break;
                }
                case 9:
                {
                    keyboard.GetMessage() += g_message_service->get(LMS_MessageID::MarioKartChannel);

                    while (true)
                    {
                        keyboard.Populate(std::vector<std::string>
                        {
                            std::format("{} ({})", g_message_service->get(LMS_MessageID::Region), menu::toggle_name(player_flag_save_data.m_flag_data.menu_setting_data.region)),
                            std::format("{} ({})", g_message_service->get(LMS_MessageID::OnlineStatus), menu::toggle_name(player_flag_save_data.m_flag_data.menu_setting_data.online_status)),
                            std::format("{} ({})", g_message_service->get(LMS_MessageID::GyroSensor), menu::toggle_name(player_flag_save_data.m_flag_data.menu_setting_data.gyro_sensor)),
                        });

                        auto const choice = keyboard.Open();
                        if (choice < 0)
                            break;

                        switch (choice)
                        {
                            case 0: player_flag_save_data.m_flag_data.menu_setting_data.region ^= true; break;
                            case 1: player_flag_save_data.m_flag_data.menu_setting_data.online_status ^= true; break;
                            case 2: player_flag_save_data.m_flag_data.menu_setting_data.gyro_sensor ^= true; break;
                        }
                    }

                    break;
                }
                case 10:
                {
                    keyboard.GetMessage() += g_message_service->get(LMS_MessageID::Region);

                    auto const map = load_map();

                    while (true)
                    {
                        auto options = std::vector<std::string>();
                        std::for_each(map.begin(), map.end(), [&](auto const &c) { options.push_back(c.first.name); });
                        keyboard.Populate(options);

                        auto const choice = keyboard.Open();
                        if (choice < 0)
                            break;

                        auto const &country = std::next(map.begin(), choice);
                        
                        while (true)
                        {
                            auto options = std::vector<std::string>();
                            std::for_each(country->second.begin(), country->second.end(), [&](auto const &o) { options.push_back(o.name); });
                            keyboard.Populate(options);

                            auto const choice = keyboard.Open();
                            if (choice < 0)
                                break;

                            auto const &other = std::next(country->second.begin(), choice);

                            game_setting->m_country_id = country->first.id;
                            game_setting->m_simple_address.id = (game_setting->m_simple_address.id & 0xFF00FFFF) | ((other->id << 16) & 0xFF0000);
                            goto _main;
                        }
                    }

                    break;
                }
                case 11:
                {
                    keyboard.GetMessage() += "Globe";

                    while (true)
                    {
                        keyboard.Populate(std::vector<std::string>
                        {
                            std::format("X ({})", game_setting->m_simple_address.latitude),
                            std::format("Y ({})", game_setting->m_simple_address.longitude),
                        });

                        auto const choice = keyboard.Open();
                        if (choice < 0)
                            break;

                        switch (choice)
                        {
                            case 0: keyboard.Open(game_setting->m_simple_address.latitude, game_setting->m_simple_address.latitude); break;
                            case 1: keyboard.Open(game_setting->m_simple_address.longitude, game_setting->m_simple_address.longitude); break;
                        }
                    }
                    
                    break;
                }
            }
        }
    }

    std::string record_name(RaceSys::EGrandPrixRecord record)
    {
        switch (record)
        {
        case RaceSys::EGrandPrixRecord::NO_RECORD:
            return "None";
        case RaceSys::EGrandPrixRecord::RECORD_1:
            return "Unused 1";
        case RaceSys::EGrandPrixRecord::RECORD_2:
            return "Unused 2";
        case RaceSys::EGrandPrixRecord::RECORD_3:
            return "Unused 3";
        case RaceSys::EGrandPrixRecord::RECORD_1_STAR:
            return "1 Star";
        case RaceSys::EGrandPrixRecord::RECORD_2_STAR:
            return "2 Stars";
        case RaceSys::EGrandPrixRecord::RECORD_3_STAR:
            return "3 Stars";
        default:
            return "Unknown";
        }
    }

    entry_map_t load_map()
    {
        auto map = entry_map_t();

        auto constexpr country_offset = LMS_MessageID::Region_begin - LMS_MessageID::Region_region;
        auto constexpr other_offset = LMS_MessageID::Japan - LMS_MessageID::Region_begin;

        auto constexpr begin_index = other_offset;
        auto constexpr end_index = ((LMS_MessageID::VaticanCity - LMS_MessageID::Japan) / country_offset) + (LMS_MessageID::Region_end - LMS_MessageID::VaticanCity);

        auto const get_country_id = [](auto const index) { return static_cast<LMS_MessageID>(LMS_MessageID::Region_region + (index * country_offset) + other_offset); };
        auto const get_other_id = [](auto const country_id, auto const index) { return static_cast<LMS_MessageID>(country_id + index - other_offset); };

        auto const get_message = [](auto const id) { return g_message_service->get(static_cast<LMS_MessageID>(id)); };

        for (auto i = begin_index; i <= end_index; i += other_offset)
        {
            auto const country_id = get_country_id(i);
            auto const country = get_message(country_id);
            if (country.empty())
                continue;

            auto const country_entry = entry_t{ i, country };
            map.emplace(country_entry, entry_set_t{});
            map.at(country_entry).emplace(0, "(None)");

            for (auto j = begin_index + other_offset; j < country_offset; j += other_offset)
            {
                auto const other_id = get_other_id(country_id, j);
                auto const other = get_message(other_id);
                if (other.empty())
                    continue;

                auto const other_entry = entry_t{ j, other };
                map.at(country_entry).emplace(other_entry);
            }
        }

        return map;
    }
}