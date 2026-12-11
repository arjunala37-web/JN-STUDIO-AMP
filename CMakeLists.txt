cmake_minimum_required(VERSION 3.22)

set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "Minimum macOS version")
project(JNStudioAmp VERSION 1.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE: pakai folder lokal jika -DJUCE_DIR=... diberikan, kalau tidak unduh otomatis
if(DEFINED JUCE_DIR)
    add_subdirectory(${JUCE_DIR} JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.4
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

if(APPLE)
    set(JN_FORMATS VST3 AU Standalone)
else()
    set(JN_FORMATS VST3 Standalone)
endif()

juce_add_plugin(JNStudioAmp
    COMPANY_NAME "JN STUDIO"
    PRODUCT_NAME "JN STUDIO AMP"
    BUNDLE_ID com.jnstudio.amp
    PLUGIN_MANUFACTURER_CODE Jnst
    PLUGIN_CODE Jnam
    FORMATS ${JN_FORMATS}
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE   # Program Change / CC untuk ganti preset
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx Distortion
    AU_MAIN_TYPE kAudioUnitType_MusicEffect)   # efek yang menerima MIDI

target_sources(JNStudioAmp PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/DSP/AmpChain.cpp
    Source/UI/JNLookAndFeel.cpp
    Source/UI/Widgets.cpp)

target_compile_definitions(JNStudioAmp PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(JNStudioAmp
    PRIVATE
        juce::juce_audio_utils
        juce::juce_gui_extra
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

# Uji offline (opsional): cmake -DJN_BUILD_TESTS=ON
option(JN_BUILD_TESTS "Build offline render/audio test" OFF)
if(JN_BUILD_TESTS)
    juce_add_console_app(JNStudioAmpTest PRODUCT_NAME "JNStudioAmpTest")
    target_sources(JNStudioAmpTest PRIVATE Tests/RenderAndAudioTest.cpp
        Source/PluginProcessor.cpp Source/PluginEditor.cpp Source/DSP/AmpChain.cpp
        Source/UI/JNLookAndFeel.cpp Source/UI/Widgets.cpp)
    target_compile_definitions(JNStudioAmpTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0
        JucePlugin_Name="JN STUDIO AMP" JucePlugin_VersionString="1.0.0" JUCE_STANDALONE_APPLICATION=1)
    target_link_libraries(JNStudioAmpTest PRIVATE juce::juce_audio_utils juce::juce_gui_extra juce::juce_dsp
        PUBLIC juce::juce_recommended_config_flags)

    juce_add_console_app(JNRenderDI PRODUCT_NAME "JNRenderDI")
    target_sources(JNRenderDI PRIVATE Tests/RenderDI.cpp
        Source/PluginProcessor.cpp Source/PluginEditor.cpp Source/DSP/AmpChain.cpp
        Source/UI/JNLookAndFeel.cpp Source/UI/Widgets.cpp)
    target_compile_definitions(JNRenderDI PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0
        JucePlugin_Name="JN STUDIO AMP" JucePlugin_VersionString="1.0.0" JUCE_STANDALONE_APPLICATION=1)
    target_link_libraries(JNRenderDI PRIVATE juce::juce_audio_utils juce::juce_gui_extra juce::juce_dsp
        PUBLIC juce::juce_recommended_config_flags)
    juce_add_console_app(JNMakePresets PRODUCT_NAME "JNMakePresets")
    target_sources(JNMakePresets PRIVATE Tests/MakePresets.cpp
        Source/PluginProcessor.cpp Source/PluginEditor.cpp Source/DSP/AmpChain.cpp
        Source/UI/JNLookAndFeel.cpp Source/UI/Widgets.cpp)
    target_compile_definitions(JNMakePresets PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0
        JucePlugin_Name="JN STUDIO AMP" JucePlugin_VersionString="1.0.0" JUCE_STANDALONE_APPLICATION=1)
    target_link_libraries(JNMakePresets PRIVATE juce::juce_audio_utils juce::juce_gui_extra juce::juce_dsp
        PUBLIC juce::juce_recommended_config_flags)
endif()
