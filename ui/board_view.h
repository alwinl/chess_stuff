/*
 * new_board.h Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

#include <gtkmm.h>

#include <array>
#include <chrono>

using Point = std::pair<float,float>;

struct DragInfo
{
	uint16_t start_square;
	uint16_t end_square;
	char piece_code;
};

class BoardView : public Gtk::DrawingArea
{
public:
    BoardView(BaseObjectType* cobject, const Glib::RefPtr<Gtk::Builder>& builder);

    void toggle_bestline() { show_bestline = !show_bestline; queue_draw(); }
    void toggle_reversed() { reversed = ! reversed; queue_draw(); }
    void set_highlight( uint16_t square ) { highlight_square = square; queue_draw(); }
    void set_editing( bool on ) { is_editing = on; queue_draw(); }
    void set_piece_code_at( uint16_t square, char code ) { piece_positions[square] = code; queue_draw(); }

	void drag_start( double mouse_x, double mouse_y );
	void drag_move( double mouse_x, double mouse_y );
	DragInfo drag_end( double mouse_x, double mouse_y );

	void animate( uint16_t start_square, uint16_t end_square, char piece_code );

    void set_colours( std::array<std::string,4> new_colours ) { for( size_t i = 0; i < 4; ++i ) colours[i] = Gdk::RGBA(new_colours[i]); queue_draw(); }

    void set_piece_positions( std::array<char,64> new_pieces ) { piece_positions = new_pieces;  queue_draw(); }
	void set_info( std::array<std::pair<std::string,std::string>,10> info ) { for( size_t i = 0; i < 10; ++i ) std_info[i] = info[i].second;  queue_draw(); }

    void set_turn( bool is_white ) { std_info[0] = is_white ? "white": "black"; queue_draw(); }
    void set_white_move( std::string move ) { std_info[1] = move; queue_draw(); }
    void set_black_move( std::string move ) { std_info[2] = move; queue_draw(); }
    void set_time( std::string elapsed ) { std_info[3] = elapsed; queue_draw(); }
    void set_level( std::string level ) { std_info[4] = level; queue_draw(); }
    void set_value( int value ) { std_info[5] = std::to_string( value ); queue_draw(); }
    void set_nodes( int nodes ) { std_info[6] = std::to_string( nodes ); queue_draw(); }
    void set_node_speed( int speed ) { std_info[7] = std::to_string( speed ); queue_draw(); }
    void set_depth( int depth ) { std_info[8] = std::to_string( depth ); queue_draw(); }
    void set_bestline( std::string move ) { std_info[9] = move; queue_draw(); }

	uint16_t boardpoint_to_chesssquare( Point point );
	Point chesssquare_to_boardpoint( uint16_t square );
	char editpoint_to_piececode( Point point );
	Point piececode_to_editpoint( char piece_code );


private:
	enum eColourIdx { BACKGROUND, FOREGROUND, WHITE, BLACK };

	struct Animation {
		gint64 start_time;
		// guint tick_connection;
		Point from;
		Point to;
		uint16_t end_square;
	};

	Gdk::Rectangle board_outline;
	Gdk::Rectangle info_outline;
	Gdk::Rectangle edit_outline;

	Cairo::RefPtr<Cairo::ImageSurface> assets_image;

    std::array<std::string,10> std_info;
    std::array<Gdk::RGBA,4> colours;
    std::array<char, 64> piece_positions;
    std::pair<float,float> floating_pos;
    char floating_piece = ' ';
    uint16_t highlight_square = (uint16_t)-1;
    bool is_editing = false;
	bool is_dragging = false;
    bool show_bestline = true;
    bool reversed = false;
	DragInfo drag_info { (uint16_t)-1, (uint16_t)-1, ' ' };
	Animation animation;

    void calculate_outlines( int width, int height );
	bool on_tick( const Glib::RefPtr<Gdk::FrameClock>& clock );

    void draw( const Cairo::RefPtr<Cairo::Context>& cr, int width, int height );

    void paint_background( const Cairo::RefPtr<Cairo::Context>& cr ) const;
    void paint_board( const Cairo::RefPtr<Cairo::Context>& cr ) const;
    void paint_pieces( const Cairo::RefPtr<Cairo::Context> &cr ) const;
    void paint_editwindow( const Cairo::RefPtr<Cairo::Context> &cr ) const;
    void paint_infowindow( const Cairo::RefPtr<Cairo::Context> &cr ) const;
    void paint_floating( const Cairo::RefPtr<Cairo::Context> &cr ) const;
    void paint_highlight( const Cairo::RefPtr<Cairo::Context> &cr ) const;
};
