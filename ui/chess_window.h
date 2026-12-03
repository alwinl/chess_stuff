/*
 * chess_window.h Copyright 2025 Alwin Leerling dna.leerling@gmail.com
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

#include "board_view.h"

class ChessEngine;

class ChessWindow : public Gtk::ApplicationWindow
{
public:
	ChessWindow(BaseObjectType* cobject, const Glib::RefPtr<Gtk::Builder>& builder);

private:
    Gtk::PopoverMenuBar * mnuGame;
    Gtk::PopoverMenuBar * mnuArrange;
    Gtk::PopoverMenuBar * mnuStop;
    BoardView * board_view;
    Gtk::Label * status_bar;

    std::unique_ptr<ChessEngine> engine;

    void init_board_data();

    void init_file_dialog( );
	void init_newgame_dialog( const Glib::RefPtr<Gtk::Builder>& builder );
    void init_piecevalues_dialog( const Glib::RefPtr<Gtk::Builder>& builder );
    void init_colours_dialog( const Glib::RefPtr<Gtk::Builder>& builder );
    void init_level_dialog( const Glib::RefPtr<Gtk::Builder>& builder );
	void init_about_dialog( const Glib::RefPtr<Gtk::Builder>& builder );

    void init_simple_actions();
	void init_arrange_actions();
	void init_quit_action();
    void init_drag_events();

    void on_action_play();
    void on_action_hint();
    void on_action_undo();
    void on_action_redo();
    void on_action_demomode();
    void on_action_thinking_stop();
};
