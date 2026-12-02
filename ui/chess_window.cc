/*
 * chess_window.cc Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

#include "chess_window.h"
#include "dialogs.h"

#include "chessengine.h"

ChessWindow::ChessWindow(BaseObjectType* cobject, const Glib::RefPtr<Gtk::Builder>& builder) : Gtk::ApplicationWindow(cobject)
{
    set_title( "GTKmm Chess");

    engine = std::make_unique<ChessEngine>();

    mnuGame    = builder->get_widget<Gtk::PopoverMenuBar>( "mnuGame" );
    mnuArrange = builder->get_widget<Gtk::PopoverMenuBar>( "mnuArrange" );
    mnuStop    = builder->get_widget<Gtk::PopoverMenuBar>( "mnuStop" );
    board_view = Gtk::Builder::get_widget_derived<BoardView>( builder, "canvas" );
    status_bar = builder->get_widget<Gtk::Label>( "widStatusBar" );

    signal_realize().connect( [this]() {init_board_data(); } );

    signal_realize().connect( [this]() {init_file_dialog(); } );
    signal_realize().connect( [this, builder]() {init_action_newgame( builder ); } );
    signal_realize().connect( [this, builder]() {init_action_piecevalues( builder ); } );
    signal_realize().connect( [this, builder]() {init_action_colours( builder ); } );
    signal_realize().connect( [this, builder]() {init_action_level( builder ); } );
    signal_realize().connect( [this]() { init_action_simple(); } );
    signal_realize().connect( [this]() { init_action_quit(); } );
    signal_realize().connect( [this, builder]() { init_action_about( builder ); } );
    signal_realize().connect( [this]() { init_action_arrange_turn(); } );

    signal_realize().connect( [this]() { init_mouse_events(); } );
};

void ChessWindow::init_board_data()
{
    // fill_positions
    std::string positions = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR";

    unsigned int rank = 7;
    unsigned int file = 0;

    for( uint16_t square = 0; square < 64; ++square )
        board_view->set_piece_code_at( square, ' ' );

    for( char& code : positions ) {

        if( (code > '0') && (code < '9') ) {       // Character can either be a number (squares to skip)
        file += (code - '0' );
        } else if( code == '/' ) {                      // ... or an end of rank indicator
            --rank;
            file = 0;
        } else {								  // or an piece designator
            board_view->set_piece_code_at( rank * 8 + file, code );
            ++file;
        }
    }

    board_view->set_colours( {
        "rgb(78,154,6)",
        "rgb(0,0,0)",
        "rgb(238,238,236)",
        "rgb(85,87,83)",
    } );

    board_view->set_turn( true );
    board_view->set_white_move( "e2-e4" );
    board_view->set_black_move( "e7-e5" );
    board_view->set_time( "now" );
    board_view->set_level( "Easy" );
    board_view->set_value( 0 );
    board_view->set_nodes( 1000000 );
    board_view->set_node_speed( 1000 );
    board_view->set_depth( 3 );
    board_view->set_bestline( "unknown" );

    // board_view->floating_pos = {10.0, 10.0};
    // board_view->floating_piece = 'q';
    // board_view->hightlist_square = 5;
    // board_view->is_editing = false;
    // board_view->show_bestline = true;
    // board_view->reversed = false;
}

void ChessWindow::init_file_dialog( )
{
    auto dlg = Gtk::FileDialog::create();

    auto filter_list = Gio::ListStore<Gtk::FileFilter>::create();
    auto pgn_filter = Gtk::FileFilter::create();

    pgn_filter->set_name("PGN Files");
    pgn_filter->add_pattern("*.pgn");
    pgn_filter->add_pattern("*.PGN");

    filter_list->append( pgn_filter );
    dlg->set_filters( filter_list );
    dlg->set_modal( true );

    auto open_fun = [this,dlg]( const Glib::RefPtr<Gio::AsyncResult>& async_result )
    {
        try {
            auto file = dlg->open_finish( async_result );

            if( !engine->load_game( file->get_path() ) ) {
                Gtk::AlertDialog::create( "Error opening chess file." )->show(*this);
                return;
            }

            board_view->queue_draw();

            status_bar->set_text( "Opened " + file->get_path() );
        }
        catch(...) {
            status_bar->set_text( "No file opened" );
        }
    };

    auto save_fun = [this,dlg]( const Glib::RefPtr<Gio::AsyncResult>& async_result )
    {
        try {
            auto file = dlg->save_finish( async_result );

            if( !engine->save_game( file->get_path() ) ) {
                Gtk::AlertDialog::create( "Error saving chess file." )->show(*this);
                return;
            }

            status_bar->set_text( "Saved " + file->get_path() );
        }
        catch (...) {
            status_bar->set_text( "File not saved" );
        }
    };

    get_application()->add_action("open", [this, dlg, open_fun]()
	{
		dlg->set_title( "Open Chess File" );
		dlg->open( *this, open_fun );
	});

    get_application()->add_action("saveas", [this, dlg, save_fun]()
	{
		dlg->set_title( "Save Chess File" );
		dlg->save( *this, save_fun );
	});

    get_application()->add_action("save", [this, dlg, save_fun]()
    {
        if( engine->save_game( "" ) )
            status_bar->set_text( "Saved game" );
        else {
            dlg->set_title( "Save Chess File" );
            dlg->save( *this, save_fun );
        }
    });
}

void ChessWindow::init_action_newgame( const Glib::RefPtr<Gtk::Builder>& builder )
{
	auto dlgNewGame = Gtk::Builder::get_widget_derived<chess_gui::DialogNewGame>( builder, "dlgNewGame" );

    auto new_func = [this, dlgNewGame]()
    {
		engine->new_game( dlgNewGame->get_choice() );

		board_view->set_piece_positions( engine->get_piece_positions() );
		board_view->set_info( engine->get_info() );
		board_view->queue_draw();

		status_bar->set_text( std::string("New game") + std::to_string(dlgNewGame->get_choice()) );
    };

    dlgNewGame->signal_hide().connect( new_func );

    get_application()->add_action( "new", [this, dlgNewGame]() { dlgNewGame->set_visible( true ); } );
}

void ChessWindow::init_action_quit( )
{
	auto quit_dlg = Gtk::AlertDialog::create( "You really want to quit?" );

	quit_dlg->set_buttons( {"Ok", "Cancel"} );
	quit_dlg->set_modal();

	auto response_handler = [this, quit_dlg]( Glib::RefPtr<Gio::AsyncResult>& result )
	{
		try {
			if( quit_dlg->choose_finish( result) == 0 )
				get_application()->quit();
		}
		catch( const Glib::Error& ex ) { /* user dismissed the dialog, do not shutdown */ }
	};

    get_application()->add_action("quit", [this, quit_dlg, response_handler](){ quit_dlg->choose( *this, response_handler ); } );
}


void ChessWindow::init_action_piecevalues( const Glib::RefPtr<Gtk::Builder>& builder )
{
    auto dlgPieceValues = Gtk::Builder::get_widget_derived<chess_gui::DialogPieceValues>( builder, "dlgPieceValues" );

	dlgPieceValues->set_values( engine->get_piece_values() );

    auto func = [this, dlgPieceValues]()
    {
		if( ! engine->set_piece_values( dlgPieceValues->get_values() ) ) {
			Gtk::AlertDialog::create( "Error setting piece values." )->show( *this );
			return;
		}

		status_bar->set_text( std::string("Piece values changed") );
    };

    dlgPieceValues->signal_hide().connect( func );

    get_application()->add_action( "piecevalues", [this, dlgPieceValues]() { dlgPieceValues->set_visible( true ); } );
}

void ChessWindow::init_action_about( const Glib::RefPtr<Gtk::Builder>& builder )
{
    auto dlgAbout = builder->get_widget<Gtk::AboutDialog>( "dlgAbout" );

    dlgAbout->set_logo( Gdk::Texture::create_from_resource("/net/dnatechnologies/chess/chess.png") ) ;

	get_application()->add_action( "about", [dlgAbout](){ dlgAbout->set_visible(); } );
}

void ChessWindow::init_action_colours( const Glib::RefPtr<Gtk::Builder>& builder )
{
    auto dlgColours = Gtk::Builder::get_widget_derived<chess_gui::DialogColours>( builder, "dlgColours" );

    dlgColours->set_colours(
    {
        "rgb(78,154,6)",
        "rgb(0,0,0)",
        "rgb(238,238,236)",
        "rgb(85,87,83)",
    } );

    auto func = [this, dlgColours]()
    {
        board_view->set_colours( dlgColours->get_colours() );
		status_bar->set_text( std::string("Changed colours") );
    };

    dlgColours->signal_hide().connect( func );

    get_application()->add_action( "colours", [this, dlgColours]() { dlgColours->set_visible( true ); } );
}

void ChessWindow::init_action_level( const Glib::RefPtr<Gtk::Builder>& builder )
{
    auto dlgLevel = Gtk::Builder::get_widget_derived<chess_gui::DialogLevel>( builder, "dlgLevel" );

    auto func = [this, dlgLevel]()
    {
		bool succeeded = false;

		switch( dlgLevel->get_level() ) {
		case chess_gui::DialogLevel::eLevels::EASY:
			succeeded = engine->set_level_easy();
			break;
		case chess_gui::DialogLevel::eLevels::TIMED:
			succeeded = engine->set_level_timed( dlgLevel->get_timeout() );
			break;
		case chess_gui::DialogLevel::eLevels::TOTALTIME:
			succeeded = engine->set_level_total_time(  dlgLevel->get_totaltime() );
			break;
		case chess_gui::DialogLevel::eLevels::INFINITE:
			succeeded = engine->set_level_infinite();
			break;
		case chess_gui::DialogLevel::eLevels::PLYSEARCH:
			succeeded = engine->set_level_ply_search();
			break;
		case chess_gui::DialogLevel::eLevels::MATESEARCH:
			succeeded = engine->set_level_mate_search();
			break;
		case chess_gui::DialogLevel::eLevels::MATCHING:
			succeeded = engine->set_level_matching();
			break;
		case chess_gui::DialogLevel::eLevels::NONE:
			succeeded = engine->set_level_easy();
			break;
		}
		if( !succeeded ) {
			Gtk::AlertDialog::create( "Error setting level." )->show( *this );
			return;
		}

		status_bar->set_text( std::string("Level: ") + engine->get_level_string() );
    };

    dlgLevel->signal_hide().connect( func );

    get_application()->add_action( "level", [this, dlgLevel]() { dlgLevel->set_visible( true ); } );
}

void ChessWindow::init_action_simple()
{
    get_application()->add_action("play",         [this](){ on_action_play();} );
    get_application()->add_action("hint",         [this](){ on_action_hint();} );
    get_application()->add_action("undo",         [this](){ on_action_undo();} );
    get_application()->add_action("redo",         [this](){ on_action_redo();} );
    get_application()->add_action("arrange",      [this](){ on_action_arrange();} );
    get_application()->add_action("reverse",      [this](){ board_view->toggle_reversed( ); } );
    get_application()->add_action("showbestline", [this](){ board_view->toggle_bestline();} );
    get_application()->add_action("demomode",     [this](){ on_action_demomode();} );

    get_application()->add_action("arrange_clear",   [this](){ on_action_arrange_clear(); } );
    get_application()->add_action("arrange_done",    [this](){ on_action_arrange_done(); } );
    get_application()->add_action("arrange_cancel",  [this](){ on_action_arrange_cancel(); } );
    get_application()->add_action("arrange_makeFEN", [this](){ on_action_arrange_make_fen(); } );
	get_application()->add_action("think_stop",      [this](){ on_action_thinking_stop(); } );
}

void ChessWindow::init_action_arrange_turn()
{
    auto action = Gio::SimpleAction::create( "arrange_turn", Glib::VariantType("s"), Glib::Variant<Glib::ustring>::create("white") );

    action->signal_activate().connect(
        [this, action](const Glib::VariantBase& value)
        {
            auto color = Glib::VariantBase::cast_dynamic<Glib::Variant<Glib::ustring>>(value).get();
            action->change_state(Glib::Variant<Glib::ustring>::create(color));

            if (color == "white")
                engine->arrange_set_turn(eColor::white);
            else
                engine->arrange_set_turn(eColor::black);
        });

    get_application()->add_action(action);
}


void ChessWindow::on_action_play()
{
	Gtk::AlertDialog::create( "To be implemented." )->show( *this );
}

void ChessWindow::on_action_hint()
{
	board_view->set_highlight( 4 );
}

void ChessWindow::on_action_undo()
{
	engine->undo();

	/// @TODO should animate the undo
	board_view->set_piece_positions( engine->get_piece_positions() );
	board_view->set_info( engine->get_info() );

	status_bar->set_text( std::string("Undone") );
}

void ChessWindow::on_action_redo()
{
	engine->redo();

	/// @TODO should animate the undo
	board_view->set_piece_positions( engine->get_piece_positions() );
	board_view->set_info( engine->get_info() );

	status_bar->set_text( std::string("Redone") );
}

void ChessWindow::on_action_arrange()
{
	mnuGame->hide();
	mnuArrange->show();

	board_view->set_editing( true );
}

void ChessWindow::on_action_demomode()
{
	Gtk::AlertDialog::create( "To be implemented." )->show( *this );
}

void ChessWindow::init_mouse_events()
{
	auto mouse_event = Gtk::GestureClick::create();
	auto motion_controller = Gtk::EventControllerMotion::create();

	board_view->add_controller( mouse_event );
	board_view->add_controller( motion_controller );

	mouse_event->signal_pressed().connect( [this]( int n_press, double mouse_x, double mouse_y ){ board_view->drag_start( mouse_x, mouse_y ); });
	mouse_event->signal_released().connect( [this]( int n_press, double mouse_x, double mouse_y ){ on_drag_done( n_press, mouse_x, mouse_y ); });

	motion_controller->signal_motion().connect( [this]( double mouse_x, double mouse_y ){ board_view->drag_move( mouse_x, mouse_y ); });
}

void ChessWindow::on_drag_done( int n_press, double mouse_x, double mouse_y )
{
	auto [start_square, end_square, piece_code] = board_view->drag_end( mouse_x, mouse_y );

	if( engine->in_edit_mode() ) {	// Arranging?

		if( start_square != (uint16_t)-1 )
			engine->arrange_remove_piece( start_square );

		if( end_square != (uint16_t)-1 )
			engine->arrange_add_piece( end_square, piece_code );

		board_view->set_piece_positions( engine->get_piece_positions() );

	} else {

		if( (start_square != (uint16_t)-1 ) && ( end_square != (uint16_t)-1 ) )		// some basic sanity checking
			if( engine->human_move( start_square, end_square ) )
				board_view->animate( start_square, end_square, piece_code );

		board_view->set_piece_positions( engine->get_piece_positions() );
	}
}


void ChessWindow::on_action_arrange_clear()
{
	// engine->arranging_start();

	// board->set_piece_positions( engine->get_piece_positions() );
}

void ChessWindow::on_action_arrange_done()
{
	// if( ! engine->arranging_end( false ) ) {
	// 	Gtk::AlertDialog::create( "This is not a valid board. Please fix." )->show( *view );
	// 	return;
	// }

	// board->set_piece_positions( engine->get_piece_positions() );

	mnuArrange->hide();
	mnuGame->show();

	board_view->set_editing( false );
}

void ChessWindow::on_action_arrange_cancel()
{
	// engine->arranging_end( true );

	// board->set_piece_positions( engine->get_piece_positions() );

    mnuArrange->hide();
	mnuGame->show();

	board_view->set_editing( false );
}

void ChessWindow::on_action_arrange_make_fen()
{
	Gtk::AlertDialog::create( "To be implemented." )->show( *this );
}

void ChessWindow::on_action_thinking_stop()
{
	Gtk::AlertDialog::create( "To be implemented." )->show( *this );
}

int main(int argc, char** argv)
{
	Glib::set_init_to_users_preferred_locale(false);

	auto app = Gtk::Application::create("net.dnatechnologies.chess");

    app->signal_activate().connect( [app]()
    {
        auto builder = Gtk::Builder::create_from_resource( "/net/dnatechnologies/chess/chess.ui" );
        auto window = Gtk::Builder::get_widget_derived<ChessWindow>(builder, "main_view");

        app->add_window(*window);
        window->present();
    } );

	return app->run(argc, argv);
}
