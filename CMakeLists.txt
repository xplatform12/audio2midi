cmake_minimum_required(VERSION 3.25)

project(audo2midi VERSION 0.1.0 LANGUAGES CXX)

if(NOT DEFINED JUCE_ROOT OR JUCE_ROOT STREQUAL "")
    message(FATAL_ERROR "Set JUCE_ROOT to a local JUCE checkout before configuring this project.")
endif()

if(NOT EXISTS "${JUCE_ROOT}/CMakeLists.txt")
    message(FATAL_ERROR "JUCE_ROOT does not point to a JUCE source tree: ${JUCE_ROOT}")
endif()

add_subdirectory("${JUCE_ROOT}" "${CMAKE_BINARY_DIR}/juce")

juce_add_plugin(audo2midi
    COMPANY_NAME "Xplatform12"
    BUNDLE_ID "com.xplatform12.audo2midi"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Xp12
    PLUGIN_CODE Au2M
    FORMATS VST3
    PRODUCT_NAME "Audo2Midi")

target_sources(audo2midi
    PRIVATE
        src/BeatTriggerEngine.cpp
        src/BeatTriggerEngine.h
        src/PluginEditor.cpp
        src/PluginEditor.h
        src/PluginProcessor.cpp
        src/PluginProcessor.h)

target_compile_features(audo2midi PRIVATE cxx_std_20)

target_link_libraries(audo2midi
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

target_compile_definitions(audo2midi
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0)
