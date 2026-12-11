cmake_minimum_required(VERSION 3.22)
project(LibertyMagnetoLegends VERSION 0.3.4 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC)
  add_compile_options($<$<COMPILE_LANGUAGE:CXX>:/utf-8>)
endif()
include(CTest)
option(MAGNETO_BUILD_PLUGIN "Build the JUCE plugin" ON)
if(BUILD_TESTING)
  add_executable(magneto_core_tests Tests/CoreTests.cpp)
  target_include_directories(magneto_core_tests PRIVATE Source)
  add_test(NAME magneto_core_tests COMMAND magneto_core_tests)
  foreach(suite meter host integrated master artwork magnetic history spectrum advisor modulation presets machine-dsp aligned-rack bias head-bump hysteresis-loops hysteresis oversampling-cpu oversampling profiled-rack stereo-tape tape-chain tape-eq-hf tape-formulations tape-noise tape-rack-memory wow-flutter aligned-wow model-transition mechanical-personality realtime-fastpaths fir-packed fir-simd transition-budget fir-folded prepared-stage)
    add_executable(magneto_${suite}_tests Tests/QA-${suite}/main.cpp)
    target_include_directories(magneto_${suite}_tests PRIVATE Source)
    add_test(NAME magneto_${suite}_tests COMMAND magneto_${suite}_tests)
  endforeach()
endif()
if(MAGNETO_BUILD_PLUGIN)
  include(FetchContent)
  FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.6 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(JUCE)
  set(plugin_formats VST3 Standalone)
  if(APPLE)
    list(APPEND plugin_formats AU)
  endif()
  juce_add_plugin(MagnetoLegends
    COMPANY_NAME "Liberty Music Software"
    BUNDLE_ID com.libertymusicsoftware.magnetolegends
    PLUGIN_MANUFACTURER_CODE Lbms
    PLUGIN_CODE MgLg
    PRODUCT_NAME "MAGNETO LEGENDS"
    FORMATS ${plugin_formats}
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)
  juce_generate_juce_header(MagnetoLegends)
  target_sources(MagnetoLegends PRIVATE Source/PluginProcessor.cpp Source/PluginProcessor.h Source/PluginEditor.cpp Source/PluginEditor.h Source/GainMath.h)
  target_compile_definitions(MagnetoLegends PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
  target_link_libraries(MagnetoLegends PRIVATE juce::juce_audio_utils PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
  option(MAGNETO_QA_CAPTURE "Build native editor capture utility" OFF)
  if(MAGNETO_QA_CAPTURE)
    add_executable(magneto_capture Tests/NativeCapture.cpp)
    target_include_directories(magneto_capture PRIVATE Source "$<TARGET_PROPERTY:MagnetoLegends,INCLUDE_DIRECTORIES>")
    target_compile_definitions(magneto_capture PRIVATE "$<TARGET_PROPERTY:MagnetoLegends,COMPILE_DEFINITIONS>")
    target_link_libraries(magneto_capture PRIVATE MagnetoLegends juce::juce_audio_utils)
  endif()
endif()
