cmake_minimum_required(VERSION 3.22)
project(Rekeyer VERSION 0.1.0)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
if(JUCE_DIR_LOCAL)
  add_subdirectory(${JUCE_DIR_LOCAL} JUCE)
else()
  include(FetchContent)
  FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE GIT_TAG 8.0.10 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(JUCE)
endif()
juce_add_plugin(Rekeyer
  PRODUCT_NAME "Rekeyer"
  PLUGIN_MANUFACTURER_CODE Rkyr
  PLUGIN_CODE Rky1
  FORMATS VST3
  VST3_CATEGORIES Fx Tools
  NEEDS_WEB_BROWSER TRUE
  NEEDS_WEBVIEW2 TRUE)
juce_add_binary_data(RekeyerUI SOURCES ui/index.html)
set_target_properties(RekeyerUI PROPERTIES POSITION_INDEPENDENT_CODE TRUE)
target_sources(Rekeyer PRIVATE Source/Plugin.cpp)
target_compile_definitions(Rekeyer PUBLIC
  JUCE_WEB_BROWSER=1 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0
  JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1)
target_link_libraries(Rekeyer PRIVATE RekeyerUI juce::juce_audio_utils juce::juce_gui_extra
  PUBLIC juce::juce_recommended_config_flags)
