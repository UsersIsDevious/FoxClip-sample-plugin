cmake_minimum_required(VERSION 3.28)
project(foxclip-plugin LANGUAGES C)

# --- Foxclip SDK を見つける（Config のあるフォルダを追加）---
list(APPEND CMAKE_PREFIX_PATH
  "../FoxClip/build_x64/foxclip-plugin-sdk/cmake/FoxclipPluginHeaders"
)
find_package(FoxclipPluginHeaders REQUIRED)

# --- プラグイン本体（OBS 非依存・ヘッダだけでOK）---
add_library(foxclip-plugin MODULE src/plugin-main.c)
target_link_libraries(foxclip-plugin PRIVATE Foxclip::plugin_headers)

# Windows でエクスポートを楽に（__declspec(dllexport) を自動付与）
set_target_properties(foxclip-plugin PROPERTIES
  OUTPUT_NAME "foxclip-plugin"
  WINDOWS_EXPORT_ALL_SYMBOLS ON
)
# --- プラグインのビルド設定 ---
if (MSVC)
  target_compile_options(foxclip-plugin PRIVATE /utf-8)
endif()