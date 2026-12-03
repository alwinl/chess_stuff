/*
 * new_board.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

#include "board_view.h"

constexpr int SQUARE_SIZE = 36;
constexpr int INFO_WIDTH = 240;
constexpr int MAX_HEIGHT = 1024;
constexpr int REVERSE_RANK_MASK = 0b00111000;

namespace {

	constexpr Point drag_offset { .5 * SQUARE_SIZE, .5 * SQUARE_SIZE };

	Point operator-( const Point& lhs, const Point& rhs )
	{
		auto [lhs_x, lhs_y] = lhs;
		auto [rhs_x, rhs_y] = rhs;

		return Point( lhs_x - rhs_x, lhs_y - rhs_y );
	}

	Point operator+( const Point& lhs, const Point& rhs )
	{
		auto [lhs_x, lhs_y] = lhs;
		auto [rhs_x, rhs_y] = rhs;

		return Point( lhs_x + rhs_x, lhs_y + rhs_y );
	}

	Point operator/( const Point& lhs, int denominator )
	{
		auto [lhs_x, lhs_y] = lhs;
		return Point( lhs_x / denominator, lhs_y / denominator );
	}

	Point operator*( const Point& lhs, int multiplier )
	{
		auto [lhs_x, lhs_y] = lhs;
		return Point( lhs_x * multiplier, lhs_y * multiplier );
	}

}	// namespace


BoardView::BoardView(BaseObjectType* cobject, const Glib::RefPtr<Gtk::Builder>& builder) : Gtk::DrawingArea( cobject )
{
	auto pieces_pixbuf = Gdk::Pixbuf::create_from_resource("/net/dnatechnologies/chess/pieces.png");

	assets_image = Cairo::ImageSurface::create( Cairo::Surface::Format::ARGB32, 6*SQUARE_SIZE, 2*SQUARE_SIZE );
	auto context = Cairo::Context::create( assets_image );
	Gdk::Cairo::set_source_pixbuf( context, pieces_pixbuf, 0.0, 0.0 );
	context->rectangle( 0, 0, 6 * SQUARE_SIZE, 2 * SQUARE_SIZE );
	context->fill();

	set_draw_func( [this]( const Cairo::RefPtr<Cairo::Context> &cr, int width, int height ){ draw( cr, width, height); } );
}

void BoardView::draw( const Cairo::RefPtr<Cairo::Context> &cr, int width, int height )
{
	calculate_outlines( width, height );

	paint_background( cr );
	paint_board( cr );
	paint_pieces( cr );

    is_editing ? paint_editwindow( cr ) : paint_infowindow( cr );

	paint_floating( cr );
	paint_highlight( cr );
}

void BoardView::calculate_outlines( int width, int height )
{
	/* the left side of the board is midway of our allocated width minus half the board */
	/* the top side of the board is midway of the height minus half the board height */
	board_outline = Gdk::Rectangle(
            (width - INFO_WIDTH)/2 - 4 * SQUARE_SIZE,
            height/2 - 4 * SQUARE_SIZE,
            8 * SQUARE_SIZE + 2,
            8 * SQUARE_SIZE + 2
    );

	/* the info widow is placed on the right side of the window */
	info_outline = Gdk::Rectangle(
			width - INFO_WIDTH,
			0,
			INFO_WIDTH,
			height
	);

	/* the edit window is halfway of the info width minus the width of half the pieces bitmap */
	edit_outline = Gdk::Rectangle(
			width - INFO_WIDTH/2 - 3 * SQUARE_SIZE,
			height/2 - 1 * SQUARE_SIZE,
			6 * SQUARE_SIZE + 2,
			2 * SQUARE_SIZE + 2
	);
}

void BoardView::paint_background( const Cairo::RefPtr<Cairo::Context>& cr ) const
{
	cr->set_source_rgb( colours.at(BACKGROUND).get_red(), colours.at(BACKGROUND).get_green(), colours.at(BACKGROUND).get_blue() );
 	cr->paint();
}

void BoardView::paint_board( const Cairo::RefPtr<Cairo::Context> &cr ) const
{
	cr->rectangle( board_outline.get_x(), board_outline.get_y(), board_outline.get_width(), board_outline.get_height() );

	cr->set_source_rgb( colours.at(BLACK).get_red(), colours.at(BLACK).get_green(), colours.at(BLACK).get_blue() );
	cr->fill_preserve();

	cr->set_source_rgb( 0, 0, 0);
	cr->stroke();

	/* Paint each alternate square in the white colour */
	cr->set_source_rgb( colours.at(WHITE).get_red(), colours.at(WHITE).get_green(), colours.at(WHITE).get_blue() );

	for( int cell=0; cell<64; cell++ ) {
		if( !( (cell + (cell/8)) % 2 ) ) {
			cr->rectangle( board_outline.get_x() + (cell%8) * SQUARE_SIZE + 1, board_outline.get_y() + (cell/8) * SQUARE_SIZE + 1, SQUARE_SIZE, SQUARE_SIZE );
			cr->fill();
		}
	}
}

void BoardView::paint_pieces( const Cairo::RefPtr<Cairo::Context> &cr ) const
{
	static std::string piece_chars = "KQRBNPkqrbnp";

	for( int square = 0; square < 64; ++square ) {

		char piece_code = piece_positions[square];

		if( piece_code == ' ' )
			continue;

		unsigned int index = piece_chars.find( piece_code );

		if( reversed )
			square ^= REVERSE_RANK_MASK;

		double dest_x   =      (square % 8)  * SQUARE_SIZE + board_outline.get_x();
		double dest_y   = (7 - (square / 8)) * SQUARE_SIZE + board_outline.get_y();

		double source_x = dest_x - (index % 6) * SQUARE_SIZE;
		double source_y = dest_y - (index / 6) * SQUARE_SIZE;

		cr->set_source( assets_image, source_x, source_y );
		cr->rectangle( dest_x, dest_y, SQUARE_SIZE, SQUARE_SIZE );
		cr->fill();
	}
}

void BoardView::paint_editwindow( const Cairo::RefPtr<Cairo::Context> &cr ) const
{
	cr->rectangle( edit_outline.get_x(), edit_outline.get_y(), 6 * SQUARE_SIZE + 2, 2 * SQUARE_SIZE + 2 );
	cr->set_source_rgb( 0, 0, 0);
	cr->stroke();

	cr->rectangle( edit_outline.get_x() + 1, edit_outline.get_y() + 1, 6 * SQUARE_SIZE, 2 * SQUARE_SIZE );
	cr->set_source( assets_image, edit_outline.get_x(), edit_outline.get_y());
	cr->fill();
}

void BoardView::paint_infowindow( const Cairo::RefPtr<Cairo::Context> &cr ) const
{
	static std::array<std::string, 10> labels =
		{ "Turn", "White", "Black", "Time", "Level", "Value", "Nodes", "N/Sec", "Depth", "Bestline" };

    Cairo::TextExtents extents;

    cr->set_font_size( 12 );
    cr->get_text_extents( "Bestline", extents ); // Need it for the height of the frame

 	// Paint a frame
    int height = (show_bestline ? 12 : 11 ) * (extents.height + 5);

    cr->set_source_rgb(  colours.at(FOREGROUND).get_red(), colours.at(FOREGROUND).get_green(), colours.at(FOREGROUND).get_blue() );
	cr->rectangle( info_outline.get_x() + 5, info_outline.get_y() + 10, INFO_WIDTH - 10, height );
	cr->stroke();

	// Blank the frame portion behind the word "Information"
    cr->get_text_extents( "Information", extents );

	cr->rectangle( info_outline.get_x() + 10, info_outline.get_y() + 5, extents.width + 10, extents.height );
    cr->set_source_rgb(  colours.at(BACKGROUND).get_red(), colours.at(BACKGROUND).get_green(), colours.at(BACKGROUND).get_blue() );
	cr->fill();

	// Paint the word "Information"
    cr->set_source_rgb(  colours.at(FOREGROUND).get_red(), colours.at(FOREGROUND).get_green(), colours.at(FOREGROUND).get_blue() );
    cr->move_to( info_outline.get_x() + 15, info_outline.get_y() + extents.height + 5 );
    cr->show_text( "Information" );

	// Paint the actual information
    double offset_y = info_outline.get_y() + extents.height + 25;
    double label_offset_x = info_outline.get_x() + 10;
    double info_offset_x = info_outline.get_x() + 10 + extents.width + 10;

	auto end_it = std_info.end();
	if( ! show_bestline )
		--end_it;

	int label_idx = 0;

	for( auto it = std_info.begin(); it != end_it; ++it ) {

		cr->move_to( label_offset_x, offset_y );
		cr->show_text( labels[label_idx] );
		cr->move_to( info_offset_x, offset_y );
		cr->show_text( *it );

		offset_y += extents.height + 5;
		++label_idx;
	}
}

void BoardView::paint_floating( const Cairo::RefPtr<Cairo::Context> &cr ) const
{
	static std::string piece_chars = "KQRBNPkqrbnp";

	if( floating_piece == ' ' )
		return;

	auto [dest_x, dest_y] = floating_pos;

	unsigned int index = piece_chars.find( floating_piece );

	double source_x = dest_x - (index % 6) * SQUARE_SIZE;
	double source_y = dest_y - (index / 6) * SQUARE_SIZE;

	cr->set_source( assets_image, source_x, source_y );
	cr->rectangle( dest_x, dest_y, SQUARE_SIZE, SQUARE_SIZE );
	cr->fill();
}

void BoardView::paint_highlight( const Cairo::RefPtr<Cairo::Context> &cr ) const
{
	uint16_t square = highlight_square;

	if( square == (uint16_t)-1 )
		return;

	if( reversed )
		square ^= REVERSE_RANK_MASK;

	double pos_x = 	(square % 8) * SQUARE_SIZE + board_outline.get_x();
	double pos_y = 	(7 - (square / 8)) * SQUARE_SIZE + board_outline.get_y();

	cr->rectangle( pos_x, pos_y, SQUARE_SIZE, SQUARE_SIZE );
	cr->set_source_rgb(  colours.at(FOREGROUND).get_red(), colours.at(FOREGROUND).get_green(), colours.at(FOREGROUND).get_blue() );
	cr->set_line_width( 4.0 );
	cr->stroke();
}

/**-----------------------------------------------------------------------------
 * The following set of functions are utility functions
 */

#define REVERSE_RANK_MASK 0b00111000

uint16_t BoardView::boardpoint_to_chesssquare( Point point )
{
	if( ! board_outline.intersects( {(int)point.first, (int)point.second, 1, 1} ) )
		return (uint16_t)-1;

	point = ( point - Point( board_outline.get_x(), board_outline.get_y() ) );
	point = point / SQUARE_SIZE;

	uint16_t square = (int)point.first + 8 * (7 - (int)(point.second));

	if( reversed )
		square ^= REVERSE_RANK_MASK;

	return square;
}

Point BoardView::chesssquare_to_boardpoint( uint16_t square )
{
	if( reversed )
		square ^= REVERSE_RANK_MASK;

	Point point( (square % 8), (7 - (square / 8)) );

	point = point * SQUARE_SIZE;
	point = point + Point( board_outline.get_x(), board_outline.get_y() );

	return point;
}

char BoardView::editpoint_to_piececode( Point point )
{
	static std::string piece_chars = "KQRBNPkqrbnp";

	if( !is_editing || !edit_outline.intersects( {(int)point.first, (int)point.second, 1, 1} ) )
		return ' ';

	point = point - Point( edit_outline.get_x(), edit_outline.get_y() );
	point = point - Point( 1, 1 );

	point = point / SQUARE_SIZE;

	return piece_chars[ (int)point.first + 6 * (int)point.second ];
}

//The bitmap is organised as:
//         KQRBNP
//         kqrbnp
Point BoardView::piececode_to_editpoint( char piece_code )
{
	static std::string piece_chars = "KQRBNPkqrbnp";

	unsigned int index = piece_chars.find( piece_code );

	Point point {(index % 6), (index / 6)};

	point = point * SQUARE_SIZE;
	point = point + Point( 1, 1 );

	return point;
}

void BoardView::drag_start( double mouse_x, double mouse_y )
{
	if( is_dragging )
		return;

	drag_info.start_square = boardpoint_to_chesssquare( {mouse_x, mouse_y} );

	if( drag_info.start_square != (uint16_t)-1 )
		drag_info.piece_code = piece_positions[drag_info.start_square];
	else
		drag_info.piece_code = editpoint_to_piececode( {mouse_x, mouse_y} );		// the mouse might have been clicked on the edit window;

	if( drag_info.piece_code == ' ' )
		return;

	if( drag_info.start_square != (uint16_t)-1 )
		piece_positions[drag_info.start_square] = ' ';

	is_dragging = true;

	floating_piece = drag_info.piece_code;
	floating_pos = Point{mouse_x, mouse_y} - drag_offset;
	queue_draw();
}

void BoardView::drag_move( double mouse_x, double mouse_y )
{
	if( !is_dragging )
		return;

	floating_pos = Point{mouse_x, mouse_y} - drag_offset;
	queue_draw();
}

DragInfo BoardView::drag_end( double mouse_x, double mouse_y )
{
	if( !is_dragging )
		return { (uint16_t)-1, (uint16_t)-1, ' ' };

	drag_info.end_square = boardpoint_to_chesssquare( {mouse_x, mouse_y} );

	if( drag_info.start_square != (uint16_t)-1 )
		piece_positions[drag_info.start_square] = drag_info.piece_code;

	is_dragging = false;

	floating_piece = ' ';
	queue_draw();

	return { drag_info.start_square, drag_info.end_square, drag_info.piece_code };
}

void BoardView::animate( uint16_t start_square, uint16_t end_square, char piece_code )
{
	animation.start_time = get_frame_clock()->get_frame_time();
	animation.from = chesssquare_to_boardpoint( start_square );
	animation.to = chesssquare_to_boardpoint( end_square );
	animation.end_square = end_square;

	piece_positions[end_square] = ' ';

	floating_piece = piece_code;
	floating_pos = animation.from;
	queue_draw();

	add_tick_callback( sigc::mem_fun(*this, &BoardView::on_tick) );
}

bool BoardView::on_tick( const Glib::RefPtr<Gdk::FrameClock>& clock )
{
    constexpr gint64 duration = 1'000'000; // 1 s

    const gint64 elapsed = clock->get_frame_time() - animation.start_time;

    auto progress = std::clamp( static_cast<double>(elapsed) / duration, 0.0, 1.0 );

	const double t = progress * progress * (3.0 - 2.0 * progress);	// easing formula instead of straight lerp

	auto [from_x, from_y] = animation.from;
	auto [to_x, to_y] = animation.to;

	const double x = from_x + t * (to_x - from_x);
    const double y = from_y + t * (to_y - from_y);

	floating_pos = {x, y};

	piece_positions[animation.end_square] = ' ';

    if( progress < 1.0 ) {
		// keep going
		queue_draw();
		return true;
	}

	// end of animation
	piece_positions[animation.end_square] = floating_piece;
	floating_piece = ' ';
	queue_draw();
	return false;
}