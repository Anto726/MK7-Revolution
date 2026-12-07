#include <base/features.hpp>

#include <base/menu.hpp>
#include <base/logger.hpp>

// https://www.3dbrew.org/wiki/Error_codes
#include <3ds/result.h>

#define RD_FS_TITLE_OBJECT_NOT_FOUND 120
auto constexpr c_error = MAKERESULT(RL_STATUS, RS_NOTFOUND, RM_FS, RD_FS_TITLE_OBJECT_NOT_FOUND);
auto constexpr c_success = MAKERESULT(RL_SUCCESS, RS_SUCCESS, RM_COMMON, RD_SUCCESS);

namespace base
{
    void features::system::kiosk_save_data_fix(s32 &result)
    {
        if (g_menu->m_kiosk_save_data_fix_entry->IsActivated())
        {
            // Skip the fatal error in case there's no save data to load
            if (result == c_error)
            {
                result = c_success;
                g_logger.debug("Kiosk save data fix applied.");
            }
        }
    }
}