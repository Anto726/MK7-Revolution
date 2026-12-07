#include <base/hooking.hpp>
#include <base/features.hpp>

namespace base
{
    s32 hooks::nn_fs_MountSaveData(char const *path)
    {
        auto result = g_hooking->m_nn_fs_MountSaveData_hook.call_original<s32>(path);

        features::system::kiosk_save_data_fix(result);

        return result;
    }
}