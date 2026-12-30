cmake_minimum_required(VERSION 3.22)
project(GuitarInterfacePro VERSION 0.1.0)

# JUCE is downloaded automatically at configure time. No full Visual Studio IDE is required,
# but a Windows C++ build toolchain and CMake are still needed to compile the VST3.
include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(GuitarInterfacePro
    COMPANY_NAME "Guitar Interface"
    BUNDLE_ID "com.guitarinterface.pro"
    PLUGIN_MANUFACTURER_CODE GIfx
    PLUGIN_CODE GIP1
    FORMATS VST3 Standalone
    PRODUCT_NAME "Guitar Interface Pro"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(GuitarInterfacePro PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)
target_compile_features(GuitarInterfacePro PRIVATE cxx_std_17)
target_compile_definitions(GuitarInterfacePro PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
target_link_libraries(GuitarInterfacePro PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags
)
