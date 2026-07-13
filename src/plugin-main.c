// src/plugin-main.c
// vtable を使う宣言より前に有効化
#define FOXCLIP_USE_VTABLE 1

#include "foxclip/plugin_api.h"
#include "foxclip/log/log.h"

/* vtable の実体（この翻訳単位で1回だけ定義） */
const FoxclipApi* foxclipApi = NULL;

#if defined(_WIN32)
  #define FOXCLIP_PLUGIN_API __declspec(dllexport)
#else
  #define FOXCLIP_PLUGIN_API __attribute__((visibility("default")))
#endif

/* 初期化フック（ホストが動的解決するシンボル名はそのまま） */
FOXCLIP_EXTERN FOXCLIP_PLUGIN_API bool FOXCLIP_CALL
foxclip_plugin_init(const FoxclipApi* api)
{
    if (!api || api->abi != FOXCLIP_API_ABI) return false;
    foxclipApi = api;

    foxclipLogSetMinLevel(kLogDebug);
    foxclipLog(kLogInfo, "foxclip-plugin", "foxclip-plugin initialized!");
    return true;
}

/* 終了フック */
FOXCLIP_EXTERN FOXCLIP_PLUGIN_API void FOXCLIP_CALL
foxclip_plugin_deinit(void)
{
    foxclipLog(kLogInfo, "foxclip-plugin", "foxclip-plugin deinit");
    foxclipApi = NULL;
}
