cmake_minimum_required(VERSION 3.22)
project(R2RAutoPunchCompressor VERSION 1.2.0)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
# JUCE 7.0.12 compatibility build for older VST3 hosts such as FL Studio 21.x.
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7.0.12
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(R2RAutoPunchCompressor
    COMPANY_NAME "R2R Audio"
    BUNDLE_ID "com.r2raudio.autopunchcompressor"
    PLUGIN_MANUFACTURER_CODE R2RA
    PLUGIN_CODE RAPC
    FORMATS VST3 Standalone
    PRODUCT_NAME "R2R Auto Punch Compressor"
    VST3_CATEGORIES Fx Dynamics
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(R2RAutoPunchCompressor)
target_sources(R2RAutoPunchCompressor PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)
target_compile_definitions(R2RAutoPunchCompressor PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
target_link_libraries(R2RAutoPunchCompressor PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_extra
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
