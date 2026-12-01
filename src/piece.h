/*
 * Copyright 2023 Alwin Leerling <dna.leerling@gmail.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston,
 * MA 02110-1301, USA.
 */

#pragma once

#include <cstdint>

enum class eColor { white, black };

eColor operator!( eColor old_color );

class Piece
{
public:
	enum eType { none, pawn, knight, bishop, rook, queen, king };

	Piece( eType type = eType::none, eColor color = eColor::white );
	Piece( char code );
	Piece make_promo_piece( Piece::eType new_type ) const;

	eColor get_color() const { return (color == 0) ? eColor::white : eColor::black; }
	eType get_type() const { return eType( type ); }

	bool is_sliding() const { return (type == eType::bishop) || (type == eType::rook) || (type == eType::queen); }
	char get_code() const;
	unsigned int get_score( uint16_t square ) const;
	unsigned int ray_directions() const;
	unsigned int get_ray_offset( unsigned int ray ) const;

	bool operator<( const Piece rhs ) const { return piece < rhs.piece; }
	bool operator!=( const Piece rhs ) const { return piece != rhs.piece; }

	static void set_value( eType type, unsigned int new_value );
	static unsigned int get_value( eType type );

protected:
	union {
		uint8_t piece;
		struct {
			uint8_t color : 1;
			uint8_t type : 3;
			uint8_t reserved : 4;
		};
	};

	void set_color( eColor colour ) { color = (colour == eColor::white) ? 0 : 1; }
};
