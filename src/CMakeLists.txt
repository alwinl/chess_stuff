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

add_library(
	chess_logic

	chessengine.cc
	chessgame.cc
	board.cc
	# board2.cc
	piece.cc
	piece_square_tables.cc
	ply.cc
)

add_library(
	clic_logic

	chessgame.cc
	board.cc
	piece.cc
	piece_square_tables.cc
	ply.cc
)

add_library(
    pgn_parser_logic

    pgn_parser_engine.cc
)

add_library(
	square_convertor_logic

	square_convertor_utils.cc
)

target_include_directories( chess_logic PUBLIC ./ )
target_include_directories( clic_logic PUBLIC ./ )
target_include_directories( pgn_parser_logic INTERFACE ./ )
target_include_directories( square_convertor_logic PUBLIC ./ )
