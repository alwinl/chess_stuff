
include_guard(GLOBAL)

find_program( BLUEPRINT_COMPILER blueprint-compiler REQUIRED )
find_program( GLIB_COMPILE_RESOURCES glib-compile-resources REQUIRED )

find_package(PkgConfig REQUIRED)
pkg_check_modules( GTKMM REQUIRED gtkmm-4.0)


function( compile_blueprint RESOURCE_BASE TARGET_NAME )

    cmake_parse_arguments( PARSE_ARGV 2 ARG "" "RESOURCE_DIR" "RESOURCES" )

    # Default resource directory
    if(NOT ARG_RESOURCE_DIR)
        set(ARG_RESOURCE_DIR "resources")
    endif()

    # Resolve resource directory to an absolute path
    get_filename_component(_resource_dir "${ARG_RESOURCE_DIR}" ABSOLUTE BASE_DIR "${PROJECT_SOURCE_DIR}" )

    set( _blp_file "${_resource_dir}/${RESOURCE_BASE}.blp" )
    set( _ui_file "${CMAKE_CURRENT_BINARY_DIR}/${RESOURCE_BASE}.ui" )
    set( _gresource_xml "${_resource_dir}/${RESOURCE_BASE}.gresource.xml" )
    set( _gresource_c "${CMAKE_CURRENT_BINARY_DIR}/${RESOURCE_BASE}.gresource.c" )

    # Compile Blueprint
    add_custom_command(
        OUTPUT "${_ui_file}"
        COMMAND "${BLUEPRINT_COMPILER}" compile
                --output "${_ui_file}"
                "${_blp_file}"
        DEPENDS "${_blp_file}"
        COMMENT "Compiling ${RESOURCE_BASE} UI"
        VERBATIM
    )

    # Resource dependencies
    set( _resource_dependencies "${_ui_file}" )

    foreach(_resource IN LISTS ARG_RESOURCES)
        if( IS_ABSOLUTE "${_resource}" )
            list(APPEND _resource_dependencies "${_resource}")
        else()
            list(APPEND _resource_dependencies "${_resource_dir}/${_resource}" )
        endif()
    endforeach()

    # Compile GResource
    add_custom_command(
        OUTPUT "${_gresource_c}"
        WORKING_DIRECTORY "${_resource_dir}"
        COMMAND "${GLIB_COMPILE_RESOURCES}"
                "--target=${_gresource_c}"
                --generate-source
                "--sourcedir=${_resource_dir}"
                "--sourcedir=${CMAKE_CURRENT_BINARY_DIR}"
                "${_gresource_xml}"
        MAIN_DEPENDENCY "${_gresource_xml}"
        DEPENDS ${_resource_dependencies}
        COMMENT "Compiling ${RESOURCE_BASE} resources"
        VERBATIM
    )

    # Create an object library from the generated source
    add_library( "${TARGET_NAME}" OBJECT "${_gresource_c}" )
	target_include_directories( "${TARGET_NAME}" PRIVATE ${GTKMM_INCLUDE_DIRS} )

endfunction()
