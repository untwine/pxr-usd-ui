add_library(pyUsdUI SHARED
    module.cpp
    wrapAccessibilityAPI.cpp
    wrapAttributeHints.cpp
    wrapBackdrop.cpp
    wrapNodeGraphNodeAPI.cpp
    wrapObjectHints.cpp
    wrapPrimHints.cpp
    wrapPropertyHints.cpp
    wrapSceneGraphPrimAPI.cpp
    wrapTokens.cpp
)

set_target_properties(pyUsdUI
    PROPERTIES
        PREFIX ""
        OUTPUT_NAME _usdUI
        RUNTIME_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdUI"
        LIBRARY_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdUI"
        ARCHIVE_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdUI"
        POSITION_INDEPENDENT_CODE ON
)

target_include_directories(pyUsdUI
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(pyUsdUI
    PUBLIC
        usdUI
        pxr::boost-python
)

if(NOT WIN32)
    set(_rpath_prefix "$ORIGIN")
    if(APPLE)
        set(_rpath_prefix "@loader_path")
    endif()

    if(SKBUILD)
        set(_pyUsdUI_rpath "${_rpath_prefix}/../.libs")
    else()
        file(RELATIVE_PATH _pyUsdUI_libdir_rel
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdUI"
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}"
        )
        set(_pyUsdUI_rpath "${_rpath_prefix}/${_pyUsdUI_libdir_rel}")
    endif()

    set_target_properties(pyUsdUI PROPERTIES INSTALL_RPATH "${_pyUsdUI_rpath}")
    if(NOT SKBUILD)
        set_target_properties(pyUsdUI PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

if(WIN32)
    set_target_properties(pyUsdUI PROPERTIES SUFFIX ".pyd")
elseif(APPLE)
    set_target_properties(pyUsdUI PROPERTIES SUFFIX ".so")
endif()

if(MSVC)
    target_compile_options(pyUsdUI PRIVATE /bigobj)
endif()

target_compile_definitions(
    pyUsdUI
    PRIVATE
        BOOST_BIND_GLOBAL_PLACEHOLDERS
        BOOST_PYTHON_NO_PY_SIGNATURES
        MFB_PACKAGE_MODULE=UsdUI
        MFB_PACKAGE_NAME=usdUI
        MFB_ALT_PACKAGE_NAME=usdUI
)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:pyUsdUI>/__init__.py"
    INPUT "__init__.py"
)

install(
    TARGETS pyUsdUI EXPORT ${PROJECT_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdUI
    RUNTIME DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdUI
)
install(
    FILES __init__.py
    DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdUI
)
