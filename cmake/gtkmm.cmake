
find_package(PkgConfig REQUIRED)
pkg_check_modules( GTKMM REQUIRED gtkmm-4.0)

function( make_gtkmm_target TARGET_NAME )

	# define a setup with all the crud that needs to be added to the gcc call
	add_library( ${TARGET_NAME} INTERFACE )
	target_include_directories( ${TARGET_NAME} INTERFACE ${GTKMM_INCLUDE_DIRS} )
	target_compile_options( ${TARGET_NAME} INTERFACE ${GTKMM_CFLAGS_OTHER} )
	target_link_directories( ${TARGET_NAME} INTERFACE ${GTKMM_LIBRARY_DIRS} )
	target_link_libraries( ${TARGET_NAME}  INTERFACE ${GTKMM_LIBRARIES} )

endfunction()