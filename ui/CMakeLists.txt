#
# CMakeLists.txt Copyright 2024 Alwin Leerling dna.leerling@gmail.com
#
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 2 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; if not, write to the Free Software
# Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston,
# MA 02110-1301, USA.
#

include(${PROJECT_SOURCE_DIR}/cmake/blueprint.cmake)
include(${PROJECT_SOURCE_DIR}/cmake/gtkmm.cmake)

make_gtkmm_target( gtk_setup )

compile_blueprint(chess chess_resources
    RESOURCE_DIR resources
    RESOURCES
        chess.ico
        pieces.png
        chess.png
)

compile_blueprint(square_convertor sc_resources
    RESOURCE_DIR resources
)

add_executable(
	pgn_parser

	pgn_parser.cc
)

add_executable(
	dialog_tester

	dialog_tester.cc
	dialogs.cc
)

add_executable(
	chess

	chesscontroller.cc
	chessboard.cc
	dialogs.cc

    # ${GRESOURCE_C}
)


add_executable(
	chess2

	new_chess.cc
	chess_window.cc
	board_view.cc
	dialogs.cc

    # ${GRESOURCE_C}
)

add_executable(
	clic

	chessgame.cc
	display.cc
)

add_executable(
	square_convertor

	square_convertor.cc
)

# add_dependencies( chess chess_resources )
# add_dependencies( chess2 chess_resources )

target_link_libraries( pgn_parser gtk_setup pgn_parser_logic )
target_link_libraries( clic PUBLIC chess_logic )
target_link_libraries( chess PRIVATE gtk_setup chess_logic chess_resources )
target_link_libraries( dialog_tester PRIVATE gtk_setup )
target_link_libraries( chess2 PRIVATE gtk_setup chess_logic chess_resources )
target_link_libraries( square_convertor PRIVATE gtk_setup square_convertor_logic sc_resources )

file(COPY ${PROJECT_SOURCE_DIR}/documentation/OWLChess_Original/OPENING.LIB DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(RENAME ${CMAKE_CURRENT_BINARY_DIR}/OPENING.LIB ${CMAKE_CURRENT_BINARY_DIR}/opening.lib)

add_executable(
	openinglib_test

	opening_lib_test.cc
)