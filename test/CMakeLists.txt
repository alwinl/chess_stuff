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

include( GoogleTest )

file( COPY ${CMAKE_CURRENT_SOURCE_DIR}/resources/game.pgn DESTINATION ${CMAKE_CURRENT_BINARY_DIR} )

add_executable(
	chess_test

	gtest_attacktable.cc
	gtest_gameobject.cc
	gtest_objectsizes.cc
	gtest_board2.cc
	gtest_evaluation2.cc
)

add_executable(
	clic_test

	gtest_attacktable.cc
	gtest_gameobject.cc
	gtest_objectsizes.cc
	gtest_board.cc
	gtest_evaluation.cc
)

add_executable(
	pgn_parser_test

	gtest_parserengine.cc
)

add_executable(
	square_convertor_test

	gtest_square_convertor.cc
)

target_link_libraries( chess_test gtest gtest_main chess_logic )
target_link_libraries( clic_test gtest gtest_main clic_logic )
target_link_libraries( pgn_parser_test gtest gtest_main pgn_parser_logic )
target_link_libraries( square_convertor_test gtest gtest_main square_convertor_logic )

gtest_discover_tests( chess_test )
gtest_discover_tests( clic_test )
gtest_discover_tests( pgn_parser_test )
gtest_discover_tests( square_convertor_test )
