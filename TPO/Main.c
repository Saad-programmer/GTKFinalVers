#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Include all header files
#include "functions.h"
#include "fenetre.h"
#include "box.h"
#include "button.h"
#include "checkbutton.h"
#include "combobox.h"
#include "entry.h"
#include "grid.h"
#include "headerbar.h"
#include "image.h"
#include "label.h"
#include "linkbutton.h"
#include "menu.h"
#include "radiobutton.h"
#include "searchbar.h"
#include "togglebutton.h"
#include "toolbar.h"

// Callback functions for menu items
static void on_file_new(GtkWidget* widget, gpointer data)
{
    g_print("File -> New selected\n");
}

static void on_file_open(GtkWidget* widget, gpointer data)
{
    g_print("File -> Open selected\n");
}

static void on_file_save(GtkWidget* widget, gpointer data)
{
    g_print("File -> Save selected\n");
}

static void on_file_quit(GtkWidget* widget, gpointer data)
{
    g_print("Quit selected\n");
    gtk_main_quit();
}

static void on_edit_cut(GtkWidget* widget, gpointer data)
{
    g_print("Edit -> Cut selected\n");
}

static void on_edit_copy(GtkWidget* widget, gpointer data)
{
    g_print("Edit -> Copy selected\n");
}

static void on_edit_paste(GtkWidget* widget, gpointer data)
{
    g_print("Edit -> Paste selected\n");
}

static void on_view_statusbar(GtkWidget* widget, gpointer data)
{
    gboolean active = gtk_check_menu_item_get_active(GTK_CHECK_MENU_ITEM(widget));
    g_print("View -> Statusbar %s\n", active ? "enabled" : "disabled");
}

static void on_view_toolbar(GtkWidget* widget, gpointer data)
{
    gboolean active = gtk_check_menu_item_get_active(GTK_CHECK_MENU_ITEM(widget));
    g_print("View -> Toolbar %s\n", active ? "enabled" : "disabled");
}

static void on_zoom_in(GtkWidget* widget, gpointer data)
{
    g_print("View -> Zoom In selected\n");
}

static void on_zoom_out(GtkWidget* widget, gpointer data)
{
    g_print("View -> Zoom Out selected\n");
}

static void on_radio_option(GtkWidget* widget, gpointer data)
{
    const gchar* option = (const gchar*)data;
    gboolean active = gtk_check_menu_item_get_active(GTK_CHECK_MENU_ITEM(widget));
    if (active)
    {
        g_print("Radio option '%s' selected\n", option);
    }
}

void print_hello(GtkWidget* widget, gpointer data)
{
    g_print("Hello World\n");
}

static void on_help_about(GtkWidget* widget, gpointer data)
{
    g_print("Help -> About\n");
    
    // Create a simple about dialog
    GtkWidget* dialog = gtk_message_dialog_new(
        GTK_WINDOW(data),
        GTK_DIALOG_DESTROY_WITH_PARENT,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "GTK Application\nVersion 1.0\nCreated with custom widgets"
    );
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

// Function to create a menu bar with submenus, radio and check items
GtkWidget* create_main_menu(GtkWidget* window)
{
    // Create the menu bar
    GtkWidget* menu_bar = gtk_menu_bar_new();
    
    // ==================== File Menu ====================
    GtkWidget* file_menu = gtk_menu_new();
    GtkWidget* file_menu_item = gtk_menu_item_new_with_label("File");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(file_menu_item), file_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu_bar), file_menu_item);
    
    // File menu items
    GtkWidget* new_item = gtk_menu_item_new_with_label("New");
    g_signal_connect(new_item, "activate", G_CALLBACK(on_file_new), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), new_item);
    
    GtkWidget* open_item = gtk_menu_item_new_with_label("Open");
    g_signal_connect(open_item, "activate", G_CALLBACK(on_file_open), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), open_item);
    
    GtkWidget* save_item = gtk_menu_item_new_with_label("Save");
    g_signal_connect(save_item, "activate", G_CALLBACK(on_file_save), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), save_item);
    
    // Separator
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), gtk_separator_menu_item_new());
    
    GtkWidget* quit_item = gtk_menu_item_new_with_label("Quit");
    g_signal_connect(quit_item, "activate", G_CALLBACK(on_file_quit), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), quit_item);
    
    // ==================== Edit Menu ====================
    GtkWidget* edit_menu = gtk_menu_new();
    GtkWidget* edit_menu_item = gtk_menu_item_new_with_label("Edit");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(edit_menu_item), edit_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu_bar), edit_menu_item);
    
    // Edit menu items
    GtkWidget* cut_item = gtk_menu_item_new_with_label("Cut");
    g_signal_connect(cut_item, "activate", G_CALLBACK(on_edit_cut), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(edit_menu), cut_item);
    
    GtkWidget* copy_item = gtk_menu_item_new_with_label("Copy");
    g_signal_connect(copy_item, "activate", G_CALLBACK(on_edit_copy), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(edit_menu), copy_item);
    
    GtkWidget* paste_item = gtk_menu_item_new_with_label("Paste");
    g_signal_connect(paste_item, "activate", G_CALLBACK(on_edit_paste), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(edit_menu), paste_item);
    
    // ==================== View Menu ====================
    GtkWidget* view_menu = gtk_menu_new();
    GtkWidget* view_menu_item = gtk_menu_item_new_with_label("View");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(view_menu_item), view_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu_bar), view_menu_item);
    
    // Check menu items (View menu)
    GtkWidget* statusbar_item = gtk_check_menu_item_new_with_label("Statusbar");
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(statusbar_item), TRUE);
    g_signal_connect(statusbar_item, "toggled", G_CALLBACK(on_view_statusbar), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(view_menu), statusbar_item);
    
    GtkWidget* toolbar_item = gtk_check_menu_item_new_with_label("Toolbar");
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(toolbar_item), TRUE);
    g_signal_connect(toolbar_item, "toggled", G_CALLBACK(on_view_toolbar), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(view_menu), toolbar_item);
    
    // Separator
    gtk_menu_shell_append(GTK_MENU_SHELL(view_menu), gtk_separator_menu_item_new());
    
    // Zoom submenu
    GtkWidget* zoom_menu = gtk_menu_new();
    GtkWidget* zoom_menu_item = gtk_menu_item_new_with_label("Zoom");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(zoom_menu_item), zoom_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(view_menu), zoom_menu_item);
    
    GtkWidget* zoom_in_item = gtk_menu_item_new_with_label("Zoom In");
    g_signal_connect(zoom_in_item, "activate", G_CALLBACK(on_zoom_in), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(zoom_menu), zoom_in_item);
    
    GtkWidget* zoom_out_item = gtk_menu_item_new_with_label("Zoom Out");
    g_signal_connect(zoom_out_item, "activate", G_CALLBACK(on_zoom_out), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(zoom_menu), zoom_out_item);
    
    // ==================== Options Menu with Radio Buttons ====================
    GtkWidget* options_menu = gtk_menu_new();
    GtkWidget* options_menu_item = gtk_menu_item_new_with_label("Options");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(options_menu_item), options_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu_bar), options_menu_item);
    
    // Radio menu items group
    GSList *radio_group = NULL;
    
    GtkWidget* option1_item = gtk_radio_menu_item_new_with_label(radio_group, "Option 1");
    radio_group = gtk_radio_menu_item_get_group(GTK_RADIO_MENU_ITEM(option1_item));
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(option1_item), TRUE);
    g_signal_connect(option1_item, "toggled", G_CALLBACK(on_radio_option), "Option 1");
    gtk_menu_shell_append(GTK_MENU_SHELL(options_menu), option1_item);
    
    GtkWidget* option2_item = gtk_radio_menu_item_new_with_label(radio_group, "Option 2");
    radio_group = gtk_radio_menu_item_get_group(GTK_RADIO_MENU_ITEM(option2_item));
    g_signal_connect(option2_item, "toggled", G_CALLBACK(on_radio_option), "Option 2");
    gtk_menu_shell_append(GTK_MENU_SHELL(options_menu), option2_item);
    
    GtkWidget* option3_item = gtk_radio_menu_item_new_with_label(radio_group, "Option 3");
    radio_group = gtk_radio_menu_item_get_group(GTK_RADIO_MENU_ITEM(option3_item));
    g_signal_connect(option3_item, "toggled", G_CALLBACK(on_radio_option), "Option 3");
    gtk_menu_shell_append(GTK_MENU_SHELL(options_menu), option3_item);
    
    // Separator
    gtk_menu_shell_append(GTK_MENU_SHELL(options_menu), gtk_separator_menu_item_new());
    
    // Additional check items in Options menu
    GtkWidget* advanced_option = gtk_check_menu_item_new_with_label("Advanced Mode");
    g_signal_connect(advanced_option, "toggled", G_CALLBACK(on_view_statusbar), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(options_menu), advanced_option);
    
    GtkWidget* debug_option = gtk_check_menu_item_new_with_label("Debug Mode");
    g_signal_connect(debug_option, "toggled", G_CALLBACK(on_view_toolbar), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(options_menu), debug_option);
    
    // ==================== Help Menu ====================
    GtkWidget* help_menu = gtk_menu_new();
    GtkWidget* help_menu_item = gtk_menu_item_new_with_label("Help");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(help_menu_item), help_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu_bar), help_menu_item);
    
    GtkWidget* about_item = gtk_menu_item_new_with_label("About");
    g_signal_connect(about_item, "activate", G_CALLBACK(on_help_about), window);
    gtk_menu_shell_append(GTK_MENU_SHELL(help_menu), about_item);
    
    return menu_bar;
}

// Function to create a toolbar with various buttons
GtkWidget* create_toolbar()
{
    GtkWidget* toolbar = gtk_toolbar_new();
    gtk_toolbar_set_style(GTK_TOOLBAR(toolbar), GTK_TOOLBAR_BOTH);
    
    // New button
    GtkToolItem* new_tool = gtk_tool_button_new(NULL, "New");
    gtk_tool_button_set_icon_name(GTK_TOOL_BUTTON(new_tool), "document-new");
    g_signal_connect(new_tool, "clicked", G_CALLBACK(on_file_new), NULL);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), new_tool, -1);
    
    // Open button
    GtkToolItem* open_tool = gtk_tool_button_new(NULL, "Open");
    gtk_tool_button_set_icon_name(GTK_TOOL_BUTTON(open_tool), "document-open");
    g_signal_connect(open_tool, "clicked", G_CALLBACK(on_file_open), NULL);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), open_tool, -1);
    
    // Save button
    GtkToolItem* save_tool = gtk_tool_button_new(NULL, "Save");
    gtk_tool_button_set_icon_name(GTK_TOOL_BUTTON(save_tool), "document-save");
    g_signal_connect(save_tool, "clicked", G_CALLBACK(on_file_save), NULL);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), save_tool, -1);
    
    // Separator
    GtkToolItem* sep = gtk_separator_tool_item_new();
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), sep, -1);
    
    // Cut button
    GtkToolItem* cut_tool = gtk_tool_button_new(NULL, "Cut");
    gtk_tool_button_set_icon_name(GTK_TOOL_BUTTON(cut_tool), "edit-cut");
    g_signal_connect(cut_tool, "clicked", G_CALLBACK(on_edit_cut), NULL);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), cut_tool, -1);
    
    // Copy button
    GtkToolItem* copy_tool = gtk_tool_button_new(NULL, "Copy");
    gtk_tool_button_set_icon_name(GTK_TOOL_BUTTON(copy_tool), "edit-copy");
    g_signal_connect(copy_tool, "clicked", G_CALLBACK(on_edit_copy), NULL);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), copy_tool, -1);
    
    // Paste button
    GtkToolItem* paste_tool = gtk_tool_button_new(NULL, "Paste");
    gtk_tool_button_set_icon_name(GTK_TOOL_BUTTON(paste_tool), "edit-paste");
    g_signal_connect(paste_tool, "clicked", G_CALLBACK(on_edit_paste), NULL);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), paste_tool, -1);
    
    return toolbar;
}

// Function to create a statusbar
GtkWidget* create_statusbar()
{
    GtkWidget* statusbar = gtk_statusbar_new();
    gtk_statusbar_push(GTK_STATUSBAR(statusbar), 
                       gtk_statusbar_get_context_id(GTK_STATUSBAR(statusbar), "ready"), 
                       "Ready");
    return statusbar;
}

static void activate(GtkApplication* app, gpointer user_data)
{
    // Create the main window using our custom structure
    window* main_win = creer_initialiser_win();
    main_win->title = "GTK Application with Full Menu";
    main_win->def_size[0] = 800;
    main_win->def_size[1] = 600;
    main_win->resize = TRUE;
    
    // Create the window
    make_window(main_win);
    
    // Create a vertical box to hold everything
    GtkWidget* vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(main_win->win), vbox);
    
    // Add menu bar
    GtkWidget* menu_bar = create_main_menu(main_win->win);
    gtk_box_pack_start(GTK_BOX(vbox), menu_bar, FALSE, FALSE, 0);
    
    // Add toolbar
    GtkWidget* toolbar = create_toolbar();
    gtk_box_pack_start(GTK_BOX(vbox), toolbar, FALSE, FALSE, 0);
    
    // Create a horizontal box for the main content area
    GtkWidget* hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(vbox), hbox, TRUE, TRUE, 10);
    
    // Left panel - Control panel with various buttons
    GtkWidget* left_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_box_pack_start(GTK_BOX(hbox), left_panel, FALSE, TRUE, 0);
    
    // Add a frame for radio buttons
    GtkWidget* radio_frame = gtk_frame_new("Radio Buttons");
    gtk_box_pack_start(GTK_BOX(left_panel), radio_frame, FALSE, FALSE, 5);
    
    GtkWidget* radio_vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(radio_frame), radio_vbox);
    
    // Create radio buttons using our custom structure
    GSList *radio_group = NULL;
    
    // Radio button 1 (using custom structure)
    radio_button* rb1 = creer_initialiser_radio_button();
    rb1->label = "Option A";
    rb1->typelabel = 0;
    rb1->main_rdb = TRUE;
    rb1->mode = TRUE;
    make_radio_button(rb1, &radio_group);
    gtk_box_pack_start(GTK_BOX(radio_vbox), rb1->radio_btn, FALSE, FALSE, 0);
    
    // Radio button 2
    radio_button* rb2 = creer_initialiser_radio_button();
    rb2->label = "Option B";
    rb2->typelabel = 0;
    rb2->mode = TRUE;
    make_radio_button(rb2, &radio_group);
    gtk_box_pack_start(GTK_BOX(radio_vbox), rb2->radio_btn, FALSE, FALSE, 0);
    
    // Radio button 3
    radio_button* rb3 = creer_initialiser_radio_button();
    rb3->label = "Option C";
    rb3->typelabel = 0;
    rb3->mode = TRUE;
    make_radio_button(rb3, &radio_group);
    gtk_box_pack_start(GTK_BOX(radio_vbox), rb3->radio_btn, FALSE, FALSE, 0);
    
    // Add a frame for check buttons
    GtkWidget* check_frame = gtk_frame_new("Check Buttons");
    gtk_box_pack_start(GTK_BOX(left_panel), check_frame, FALSE, FALSE, 5);
    
    GtkWidget* check_vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(check_frame), check_vbox);
    
    // Create check buttons using our custom structure
    check_button* cb1 = creer_initialiser_check_button();
    cb1->title = "Enable Feature 1";
    cb1->typetitle = 0;
    cb1->mode = TRUE;
    make_check_button(cb1);
    gtk_box_pack_start(GTK_BOX(check_vbox), cb1->checkbtn, FALSE, FALSE, 0);
    
    check_button* cb2 = creer_initialiser_check_button();
    cb2->title = "Enable Feature 2";
    cb2->typetitle = 0;
    cb2->mode = TRUE;
    make_check_button(cb2);
    gtk_box_pack_start(GTK_BOX(check_vbox), cb2->checkbtn, FALSE, FALSE, 0);
    
    check_button* cb3 = creer_initialiser_check_button();
    cb3->title = "Enable Feature 3";
    cb3->typetitle = 0;
    cb3->mode = TRUE;
    make_check_button(cb3);
    gtk_box_pack_start(GTK_BOX(check_vbox), cb3->checkbtn, FALSE, FALSE, 0);
    
    // Add a frame for toggle buttons
    GtkWidget* toggle_frame = gtk_frame_new("Toggle Buttons");
    gtk_box_pack_start(GTK_BOX(left_panel), toggle_frame, FALSE, FALSE, 5);
    
    GtkWidget* toggle_vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(toggle_frame), toggle_vbox);
    
    // Create toggle buttons using our custom structure
    toggle_button* tb1 = creer_initialiser_toggle_button();
    tb1->title = "Toggle 1";
    tb1->typetitle = 0;
    tb1->mode = TRUE;
    tb1->inconsistent = FALSE;
    make_toggle_button(tb1);
    gtk_box_pack_start(GTK_BOX(toggle_vbox), tb1->toggle_btn, FALSE, FALSE, 0);
    
    toggle_button* tb2 = creer_initialiser_toggle_button();
    tb2->title = "Toggle 2";
    tb2->typetitle = 0;
    tb2->mode = TRUE;
    tb2->inconsistent = FALSE;
    make_toggle_button(tb2);
    gtk_box_pack_start(GTK_BOX(toggle_vbox), tb2->toggle_btn, FALSE, FALSE, 0);
    
    // Right panel - Main content area with a grid of buttons
    GtkWidget* right_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_box_pack_start(GTK_BOX(hbox), right_panel, TRUE, TRUE, 0);
    
    // Create a grid using our custom structure
    grid* main_grid = creer_initialiser_grid();
    main_grid->rowspacing = 10;
    main_grid->columnspacing = 10;
    main_grid->row_baseline = 0;
    make_grid(main_grid);
    gtk_box_pack_start(GTK_BOX(right_panel), main_grid->grid, TRUE, TRUE, 0);
    
    // Create some buttons using our custom structure
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            button* btn = creer_initialiser_button();
            char title[50];
            sprintf(title, "Button %d-%d", i+1, j+1);
            btn->title = strdup(title);
            btn->typetitle = 0;
            btn->relief_type = GTK_RELIEF_NORMAL;
            make_button(btn);
            
            // Attach to grid
            gtk_grid_attach(GTK_GRID(main_grid->grid), btn->button, j, i, 1, 1);
            
            // Connect click signal
            g_signal_connect(btn->button, "clicked", G_CALLBACK(print_hello), NULL);
        }
    }
    
    // Add a search bar at the bottom
    GtkWidget* bottom_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(vbox), bottom_box, FALSE, FALSE, 5);
    
    // Create search bar using our custom structure
    search_bar* sbar = creer_initialiser_search_bar();
    sbar->search_mode = TRUE;
    sbar->show_close_button = TRUE;
    make_search_bar(sbar);
    gtk_box_pack_start(GTK_BOX(bottom_box), sbar->search_bar, TRUE, TRUE, 5);
    
    // Create an entry for search
    entry* search_entry = creer_initialiser_entry();
    search_entry->placeholder = "Search...";
    search_entry->max_entry = 50;
    search_entry->frame = TRUE;
    make_entry(search_entry);
    gtk_container_add(GTK_CONTAINER(sbar->search_bar), search_entry->entry);
    
    // Add statusbar
    GtkWidget* statusbar = create_statusbar();
    gtk_box_pack_start(GTK_BOX(vbox), statusbar, FALSE, FALSE, 0);
    
    // Show all widgets
    gtk_widget_show_all(main_win->win);
}

int main(int argc, char** argv)
{
    GtkApplication* app;
    int status;

    app = gtk_application_new("org.gtk.example", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}