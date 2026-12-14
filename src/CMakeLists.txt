configure_file(
    pxr/usdUI/pxr.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdUI/pxr.h
    @ONLY
)

add_library(usdUI
    pxr/usdUI/accessibilityAPI.cpp
    pxr/usdUI/attributeHints.cpp
    pxr/usdUI/backdrop.cpp
    pxr/usdUI/nodeGraphNodeAPI.cpp
    pxr/usdUI/objectHints.cpp
    pxr/usdUI/primHints.cpp
    pxr/usdUI/propertyHints.cpp
    pxr/usdUI/sceneGraphPrimAPI.cpp
    pxr/usdUI/tokens.cpp
)

target_include_directories(usdUI
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Compile features can only raise the effective standard, so this can't be
# undercut by a toolchain file that pre-sets CMAKE_CXX_STANDARD lower.
target_compile_features(usdUI PUBLIC cxx_std_17)

target_link_libraries(usdUI
    PUBLIC
        pxr::tf
        pxr::vt
        pxr::sdf
        pxr::usd
)

if(SKBUILD AND APPLE)
    set_target_properties(usdUI PROPERTIES INSTALL_RPATH "@loader_path")
elseif(SKBUILD AND NOT WIN32)
    set_target_properties(usdUI PROPERTIES INSTALL_RPATH "$ORIGIN")
elseif(NOT WIN32)
    set_target_properties(usdUI PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
endif()

if(BUILD_PYTHON_BINDINGS)
    target_sources(usdUI
        PRIVATE
            pxr/usdUI/moduleDeps.cpp
    )

    target_link_libraries(usdUI
        PUBLIC
            pxr::boost-python
    )

    add_subdirectory(python)
endif()

if (ENABLE_PRECOMPILED_HEADERS)
    target_precompile_headers(usdUI
        PRIVATE
            pxr/usdUI/pch.h
    )
endif()

if(MSVC)
    target_compile_options(usdUI PRIVATE /bigobj)
endif()

set_target_properties(usdUI
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        OUTPUT_NAME "PxrUsdUI"
)

target_compile_definitions(usdUI
    PRIVATE
        USDUI_EXPORTS=1
        MFB_PACKAGE_MODULE=UsdUI
        MFB_PACKAGE_NAME=usdUI
        MFB_ALT_PACKAGE_NAME=usdUI
)

if(SKBUILD)
    set(_lib_prefix "../../.libs/")
    set(_build_dir "../pluginfo/usdUI/resources")
else()
    set(_lib_prefix "../../")
    set(_build_dir "usd/usdUI/resources")
endif()

set(PLUG_INFO_LIBRARY_PATH "${_lib_prefix}$<TARGET_FILE_NAME:usdUI>")
configure_file(pxr/usdUI/plugInfo.json plugInfo.json @ONLY)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:usdUI>/usd/usdUI/resources/plugInfo_$<CONFIG>.json"
    INPUT "${CMAKE_CURRENT_BINARY_DIR}/plugInfo.json"
)

# The schema registry reads generatedSchema.usda next to plugInfo.json.
add_custom_command(TARGET usdUI POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/pxr/usdUI/generatedSchema.usda"
        "$<TARGET_FILE_DIR:usdUI>/usd/usdUI/resources/generatedSchema.usda"
)

install(
    FILES "$<TARGET_FILE_DIR:usdUI>/usd/usdUI/resources/plugInfo_$<CONFIG>.json"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
    RENAME plugInfo.json
)

install(
    FILES pxr/usdUI/generatedSchema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
)

install(
    FILES pxr/usdUI/schema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}/usdUI"
)

target_sources(usdUI
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_BINARY_DIR}
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdUI/pxr.h
            pxr/usdUI/api.h
            pxr/usdUI/accessibilityAPI.h
            pxr/usdUI/attributeHints.h
            pxr/usdUI/backdrop.h
            pxr/usdUI/nodeGraphNodeAPI.h
            pxr/usdUI/objectHints.h
            pxr/usdUI/primHints.h
            pxr/usdUI/propertyHints.h
            pxr/usdUI/sceneGraphPrimAPI.h
            pxr/usdUI/tokens.h
)

install(
    TARGETS usdUI EXPORT ${PROJECT_NAME}
    FILE_SET public_headers
    RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(EXPORT ${PROJECT_NAME}
    FILE pxr-usd-ui-targets.cmake
    NAMESPACE pxr::
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/cmake/pxr-usd-ui
)
