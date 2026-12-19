cmake_minimum_required(VERSION 3.22)
project(SpongeVox VERSION 0.1.0)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Place JUCE in a sibling folder named JUCE, or set JUCE_DIR to your JUCE CMake folder.
add_subdirectory(JUCE)

juce_add_plugin(SpongeVox
    COMPANY_NAME "SpongeVox Audio"
    BUNDLE_ID "audio.spongevox.plugin"
    PLUGIN_MANUFACTURER_CODE Spvx
    PLUGIN_CODE Spx1
    FORMATS VST3
    PRODUCT_NAME "SPONGE VOX"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)
juce_generate_juce_header(SpongeVox)
target_sources(SpongeVox PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)
target_compile_definitions(SpongeVox PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0
)
target_link_libraries(SpongeVox PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags
)
