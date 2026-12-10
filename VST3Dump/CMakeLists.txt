cmake_minimum_required(VERSION 3.14.0)

# suzumushi
option(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES "Enable VST 3 Plug-in Examples" OFF)
option(SMTG_ENABLE_VST3_HOSTING_EXAMPLES "Enable VST 3 Hosting Examples" OFF)
option(SMTG_CREATE_PLUGIN_LINK "" OFF)
set(SMTG_CXX_STANDARD 20 CACHE STRING "")

set(CMAKE_OSX_DEPLOYMENT_TARGET 10.13 CACHE STRING "")

set(vst3sdk_SOURCE_DIR "C:/D/Repos/VST_SDK/vst3sdk")
if(NOT vst3sdk_SOURCE_DIR)
    message(FATAL_ERROR "Path to VST3 SDK is empty!")
endif()

project(VST3Dump
    # This is your plug-in version number. Change it here only.
    # Version number symbols usable in C++ can be found in
    # source/version.h and ${PROJECT_BINARY_DIR}/projectversion.h.
    VERSION 1.0.0.0 
    DESCRIPTION "VST3Dump VST 3 Plug-in"
)

set(SMTG_VSTGUI_ROOT "${vst3sdk_SOURCE_DIR}")

add_subdirectory(${vst3sdk_SOURCE_DIR} ${PROJECT_BINARY_DIR}/vst3sdk)
smtg_enable_vst3_sdk()

smtg_add_vst3plugin(VST3Dump
    source/version.h
    source/VDcids.h
    source/VDprocessor.h
    source/VDprocessor.cpp
    source/VDcontroller.h
    source/VDcontroller.cpp
    source/VDentry.cpp
)

#- VSTGUI Wanted ----
if(SMTG_ENABLE_VSTGUI_SUPPORT)
    target_sources(VST3Dump
        PRIVATE
            resource/VDeditor.uidesc
    )
    target_link_libraries(VST3Dump
        PRIVATE
            vstgui_support
    )
    smtg_target_add_plugin_resources(VST3Dump
        RESOURCES
            "resource/VDeditor.uidesc"
    )
endif(SMTG_ENABLE_VSTGUI_SUPPORT)
# -------------------

smtg_target_add_plugin_snapshots (VST3Dump
    RESOURCES
        resource/49C17E02030F5F49B2BF44037E01A9DB_snapshot.png
        resource/49C17E02030F5F49B2BF44037E01A9DB_snapshot_2.0x.png
)

target_link_libraries(VST3Dump
    PRIVATE
        sdk
)

smtg_target_configure_version_file(VST3Dump)

if(SMTG_MAC)
    smtg_target_set_bundle(VST3Dump
        BUNDLE_IDENTIFIER foo
        COMPANY_NAME "suzumushi"
    )
    smtg_target_set_debug_executable(VST3Dump
        "/Applications/VST3PluginTestHost.app"
        "--pluginfolder;$(BUILT_PRODUCTS_DIR)"
    )
elseif(SMTG_WIN)
    target_sources(VST3Dump PRIVATE 
        resource/win32resource.rc
    )
    if(MSVC)
        set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT VST3Dump)

        smtg_target_set_debug_executable(VST3Dump
            "$(ProgramW6432)/Steinberg/VST3PluginTestHost/VST3PluginTestHost.exe"
            "--pluginfolder \"$(OutDir)/\""
        )
    endif()
endif(SMTG_MAC)
