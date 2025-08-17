#include "foxclip/plugin_api.h"
#include "foxclip/log.h"

/* vtable の実体（1か所だけ定義） */
const fc_api_t* g_fc = NULL;

#if defined(_WIN32)
  #define FC_PLUGIN_API __declspec(dllexport)
#else
  #define FC_PLUGIN_API
#endif

FC_EXTERN FC_PLUGIN_API bool FC_CALL foxclip_plugin_init(const fc_api_t* api)
{
    if (!api || api->abi != FC_API_ABI) return false;
    g_fc = api;

    fc_log_set_min_level(FC_LOG_DEBUG);
    fc_log(FC_LOG_INFO, "foxclip-plugin", "foxclip-plugin initialized!");
    return true;
}

FC_EXTERN FC_PLUGIN_API void FC_CALL foxclip_plugin_deinit(void)
{
    fc_log(FC_LOG_INFO, "foxclip-plugin", "foxclip-plugin deinit");
    g_fc = NULL;
}
