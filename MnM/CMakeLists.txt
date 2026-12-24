cmake_minimum_required(VERSION 3.20)

project(MisakiMaxSongPack LANGUAGES C CXX)

set(EYE_IMPORT "${CMAKE_CURRENT_SOURCE_DIR}/../extern/GlitterEditorAFT")
set(ZLIB_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
add_subdirectory(../extern/zlib eye_zlib EXCLUDE_FROM_ALL)

set(DETOURS_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../extern/Detours" CACHE PATH "Path to a Microsoft Detours build containing include/detours.h and lib/detours.lib")
if(NOT EXISTS "${DETOURS_ROOT}/include/detours.h" OR
   NOT EXISTS "${DETOURS_ROOT}/lib/detours.lib")
    message(FATAL_ERROR
        "Set DETOURS_ROOT to a Microsoft Detours directory containing "
        "include/detours.h and lib/detours.lib")
endif()

file(GLOB FOG_SHADER_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/fog_shaders/*.cso")
if(NOT FOG_SHADER_FILES)
    message(FATAL_ERROR "No embedded fog shader resources were found")
endif()

set(FOG_SHADER_RC "${CMAKE_CURRENT_BINARY_DIR}/FogShaderOverrides.rc")
file(WRITE "${FOG_SHADER_RC}" "#include <windows.h>\n")
foreach(SHADER IN LISTS FOG_SHADER_FILES)
    get_filename_component(RESOURCE_NAME "${SHADER}" NAME_WE)
    file(TO_CMAKE_PATH "${SHADER}" RESOURCE_PATH)
    file(APPEND "${FOG_SHADER_RC}"
        "${RESOURCE_NAME} RCDATA \"${RESOURCE_PATH}\"\n")
endforeach()

set_property(SOURCE src/EyeHighlight/EyeHighlight.cpp tests/EyeHighlightGpuTests.cpp tests/EyeHighlightHookTests.cpp src/XHDRim/tests/Combined.cpp APPEND PROPERTY OBJECT_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/EyeHighlight/ShaderData.hpp")
set(RIM_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src/XHDRim")
file(GLOB RIM_FILES CONFIGURE_DEPENDS "${RIM_DIR}/generated/*.cso" "${RIM_DIR}/generated/*.bin" "${RIM_DIR}/resources/*.png")
# Runtime.inl is compiled into ScreenDistortionMM, including on localized MSVC/Ninja builds.
file(GLOB RIM_HEADERS CONFIGURE_DEPENDS "${RIM_DIR}/*.inl" "${RIM_DIR}/*.hpp")
set_property(SOURCE src/ScreenDistortionMM.cpp src/XHDRim/tests/Combined.cpp src/XHDRim/tests/Scope.cpp src/XHDRim/tests/BloomTest.cpp APPEND PROPERTY OBJECT_DEPENDS "${RIM_HEADERS}")
set_source_files_properties(src/XHDRim/generated/shaders.rc PROPERTIES OBJECT_DEPENDS "${RIM_FILES}")
add_library(MisakiMaxSongPack SHARED
    src/XHDRim/generated/shaders.rc
    src/EyeHighlight/EyeHighlight.cpp
    src/HrcUvAnimation/HrcUvAnimation.cpp
    src/EyeTextureSwap/EyeTextureSwap.cpp
    src/EyeTextureSwap/config.cpp
    "${EYE_IMPORT}/document.cpp"
    "${EYE_IMPORT}/texture_io.cpp"
    src/EffectScript.cpp
    src/PvDatabaseCache.cpp
    src/EffectScriptPlugin.cpp
    src/FogDepthHeightFixMM.cpp
    src/ScreenDistortionMM.cpp
    src/ScriptPvDscParser.cpp
    src/ScriptPvMegaMix.cpp
    src/SkinShineMM.cpp
    src/SubCamera/SubCameraPlugin.cpp
    src/SubCamera/OwnedEffectDscRuntime.cpp
    "${FOG_SHADER_RC}"
)

target_compile_features(MisakiMaxSongPack PRIVATE cxx_std_20)
set_property(TARGET MisakiMaxSongPack PROPERTY
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
target_compile_definitions(MisakiMaxSongPack PRIVATE MNM_RIM
    WIN32_LEAN_AND_MEAN NOMINMAX)
target_include_directories(MisakiMaxSongPack PRIVATE src/XHDRim/generated
    "${DETOURS_ROOT}/include" "${EYE_IMPORT}"
    "${CMAKE_CURRENT_SOURCE_DIR}/../extern"
    ../extern/zlib "${CMAKE_CURRENT_BINARY_DIR}/eye_zlib")
target_link_libraries(MisakiMaxSongPack PRIVATE
    "${DETOURS_ROOT}/lib/detours.lib"
    d2d1 dwrite d3d11 d3dcompiler ole32 windowscodecs bcrypt zlibstatic)
set_target_properties(MisakiMaxSongPack PROPERTIES
    OUTPUT_NAME "Misaki&MaxSongPack")



include(CTest)
if(BUILD_TESTING)
    add_executable(MenuLifecycleTests tests/MenuLifecycleTests.cpp
        src/EffectScript.cpp src/PvDatabaseCache.cpp)
    target_compile_features(MenuLifecycleTests PRIVATE cxx_std_20)
    target_include_directories(MenuLifecycleTests PRIVATE src)
    add_test(NAME MenuLifecycleTests COMMAND MenuLifecycleTests)
    add_executable(ScriptPvIntegratedParserTests
        src/ScriptPvDscParser.cpp
        tests/ScriptPvDscParserTests.cpp)
    target_compile_features(ScriptPvIntegratedParserTests PRIVATE cxx_std_20)
    target_include_directories(ScriptPvIntegratedParserTests PRIVATE src)
    add_test(NAME ScriptPvIntegratedParserTests
        COMMAND ScriptPvIntegratedParserTests)

    add_executable(EffectScriptExtensionTests
        src/EffectScript.cpp
        src/PvDatabaseCache.cpp
        tests/EffectScriptExtensionTests.cpp)
    target_compile_features(EffectScriptExtensionTests PRIVATE cxx_std_20)
    target_include_directories(EffectScriptExtensionTests PRIVATE src)
    add_test(NAME EffectScriptExtensionTests
        COMMAND EffectScriptExtensionTests)
endif()

if(BUILD_TESTING)
    add_executable(EyeTimelineTests tests/EyeTimelineTests.cpp)
    target_compile_features(EyeTimelineTests PRIVATE cxx_std_20)
    add_test(NAME EyeTimelineTests COMMAND EyeTimelineTests)
    add_executable(EyeScriptRoutingTests tests/EyeScriptRoutingTests.cpp src/ScriptPvDscParser.cpp)
    target_compile_features(EyeScriptRoutingTests PRIVATE cxx_std_20)
    add_test(NAME EyeScriptRoutingTests COMMAND EyeScriptRoutingTests)
    add_executable(EyeRulesTests tests/EyeRulesTests.cpp src/EyeTextureSwap/config.cpp
        "${EYE_IMPORT}/document.cpp" "${EYE_IMPORT}/texture_io.cpp")
    target_compile_features(EyeRulesTests PRIVATE cxx_std_17)
    target_include_directories(EyeRulesTests PRIVATE src/EyeTextureSwap "${EYE_IMPORT}"
        "${CMAKE_CURRENT_SOURCE_DIR}/../extern"
        ../extern/zlib "${CMAKE_CURRENT_BINARY_DIR}/eye_zlib")
    target_link_libraries(EyeRulesTests PRIVATE zlibstatic bcrypt windowscodecs ole32)
    add_test(NAME EyeRulesTests COMMAND EyeRulesTests)
endif()

if(BUILD_TESTING)
    add_executable(EyeRuntimeTests tests/EyeRuntimeTests.cpp src/EyeTextureSwap/config.cpp
        "${EYE_IMPORT}/document.cpp" "${EYE_IMPORT}/texture_io.cpp")
    target_compile_features(EyeRuntimeTests PRIVATE cxx_std_20)
    target_include_directories(EyeRuntimeTests PRIVATE src/EyeTextureSwap "${EYE_IMPORT}"
        "${DETOURS_ROOT}/include" "${CMAKE_CURRENT_SOURCE_DIR}/../extern"
        ../extern/zlib "${CMAKE_CURRENT_BINARY_DIR}/eye_zlib")
    target_link_libraries(EyeRuntimeTests PRIVATE "${DETOURS_ROOT}/lib/detours.lib"
        zlibstatic bcrypt windowscodecs ole32)
    add_test(NAME EyeRuntimeTests COMMAND EyeRuntimeTests)
endif()

if(BUILD_TESTING)
    foreach(t EyeRulesTests EyeRuntimeTests)
        target_compile_definitions(${t} PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
    endforeach()
endif()

if(BUILD_TESTING)
    add_executable(HrcUvContractTests tests/HrcUvContractTests.cpp)
    target_compile_features(HrcUvContractTests PRIVATE cxx_std_20)
    add_test(NAME HrcUvContractTests COMMAND HrcUvContractTests)
    add_executable(HrcUvRuntimeTests tests/HrcUvRuntimeTests.cpp src/EyeTextureSwap/config.cpp
        "${EYE_IMPORT}/document.cpp" "${EYE_IMPORT}/texture_io.cpp")
    target_compile_features(HrcUvRuntimeTests PRIVATE cxx_std_20)
    target_compile_definitions(HrcUvRuntimeTests PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
    target_include_directories(HrcUvRuntimeTests PRIVATE src/EyeTextureSwap "${EYE_IMPORT}"
        "${DETOURS_ROOT}/include" "${CMAKE_CURRENT_SOURCE_DIR}/../extern"
        ../extern/zlib "${CMAKE_CURRENT_BINARY_DIR}/eye_zlib")
    target_link_libraries(HrcUvRuntimeTests PRIVATE "${DETOURS_ROOT}/lib/detours.lib"
        zlibstatic bcrypt windowscodecs ole32)
    add_test(NAME HrcUvRuntimeTests COMMAND HrcUvRuntimeTests)
endif()

if(BUILD_TESTING)
  foreach(t EyeRuntimeTests HrcUvRuntimeTests)
    target_sources(${t} PRIVATE src/EyeHighlight/EyeHighlight.cpp)
  endforeach()
  # Explicit dependency also works when localized /showIncludes output is not parsed.
  set_source_files_properties(src/EyeHighlight/EyeHighlight.cpp
      tests/EyeHighlightGpuTests.cpp tests/EyeHighlightHookTests.cpp
      PROPERTIES OBJECT_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/EyeHighlight/ShaderData.hpp")
  add_executable(EyeHighlightTests tests/EyeHighlightTests.cpp src/ScriptPvDscParser.cpp)
  target_compile_features(EyeHighlightTests PRIVATE cxx_std_20)
  add_test(NAME EyeHighlightTests COMMAND EyeHighlightTests)
  add_executable(EyeHighlightGpuTests tests/EyeHighlightGpuTests.cpp)
  target_compile_features(EyeHighlightGpuTests PRIVATE cxx_std_20)
  target_compile_definitions(EyeHighlightGpuTests PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
  target_link_libraries(EyeHighlightGpuTests PRIVATE d3d11 d3dcompiler)
  add_test(NAME EyeHighlightGpuTests COMMAND EyeHighlightGpuTests)
endif()

if(BUILD_TESTING)
 add_executable(EyeHighlightHookTests tests/EyeHighlightHookTests.cpp)
 target_compile_features(EyeHighlightHookTests PRIVATE cxx_std_20)
 target_compile_definitions(EyeHighlightHookTests PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
 target_include_directories(EyeHighlightHookTests PRIVATE "${DETOURS_ROOT}/include")
 target_link_libraries(EyeHighlightHookTests PRIVATE d3d11 "${DETOURS_ROOT}/lib/detours.lib")
 add_test(NAME EyeHighlightHookTests COMMAND EyeHighlightHookTests)
endif()

if(BUILD_TESTING)
 foreach(t Scope BloomTest VerifyShaders Combined)
  add_executable(Rim${t} src/XHDRim/tests/${t}.cpp)
  target_compile_features(Rim${t} PRIVATE cxx_std_20)
  target_compile_definitions(Rim${t} PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
  target_include_directories(Rim${t} PRIVATE "${DETOURS_ROOT}/include")
  target_link_libraries(Rim${t} PRIVATE "${DETOURS_ROOT}/lib/detours.lib" d3d11 d3dcompiler windowscodecs ole32)
 endforeach()
 target_compile_definitions(RimCombined PRIVATE MNM_RIM)
 add_test(NAME RimCombined COMMAND RimCombined "$<TARGET_FILE:MisakiMaxSongPack>")
 add_test(NAME RimBloomTest COMMAND RimBloomTest WORKING_DIRECTORY "${RIM_DIR}")
 add_test(NAME RimVerifyShaders COMMAND RimVerifyShaders "$<TARGET_FILE:MisakiMaxSongPack>")
endif()

enable_language(ASM_MASM)
if(NOT TARGET minhook)
    add_subdirectory(../extern/MinHook minhook-build)
endif()
target_sources(MisakiMaxSongPack PRIVATE src/CameraDecoration/Decoration.cpp src/CameraDecoration/cam_deco_bridge.asm)
target_link_libraries(MisakiMaxSongPack PRIVATE minhook)

set(REF_DIR src/FullReflection)
target_sources(MisakiMaxSongPack PRIVATE
    ${REF_DIR}/MaterialReflection.cpp ${REF_DIR}/ReceiverMaterial.cpp
    ${REF_DIR}/StageScope.cpp ${REF_DIR}/ReflectionMipFilter.cpp
    ${REF_DIR}/EnvironmentPrefilter.cpp)
if(BUILD_TESTING)
    add_executable(ReflectionDemandValidation ${REF_DIR}/ReflectionDemandValidation.cpp)
    target_compile_features(ReflectionDemandValidation PRIVATE cxx_std_20)
    add_test(NAME ReflectionDemandValidation COMMAND ReflectionDemandValidation)
    foreach(test FilterValidation StageScopeValidation PipelineValidation)
        add_executable(${test} ${REF_DIR}/${test}.cpp ${REF_DIR}/ReflectionMipFilter.cpp ${REF_DIR}/EnvironmentPrefilter.cpp)
        target_compile_features(${test} PRIVATE cxx_std_20)
        target_compile_definitions(${test} PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
        target_include_directories(${test} PRIVATE "${DETOURS_ROOT}/include" "${DETOURS_ROOT}/..")
        target_link_libraries(${test} PRIVATE "${DETOURS_ROOT}/lib/detours.lib" d3d11 d3dcompiler)
    endforeach()
    target_sources(StageScopeValidation PRIVATE ${REF_DIR}/StageScope.cpp)
    add_test(NAME FilterValidation COMMAND FilterValidation)
endif()
if(BUILD_TESTING)
    add_executable(Root1Binding tests/Root1Binding.cpp)
    target_compile_features(Root1Binding PRIVATE cxx_std_20)
    add_test(NAME Root1Binding COMMAND Root1Binding)
endif()
