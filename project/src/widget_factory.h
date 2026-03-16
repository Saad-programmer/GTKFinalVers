#ifndef WIDGET_FACTORY_H
#define WIDGET_FACTORY_H

#include "types.h"
#include "globals.h"

/* Create window widget */
void create_window(Window *win_info);

/* Create header bar widget */
void create_header_bar(HeaderBar *hb_info);

/* Create button widget */
void create_button(Button *btn_info);

/* Create label widget */
void create_label(Label *label_info);

/* Create image widget */
void create_image(Image *img_info);

/* Create radio button widget */
void create_radio_button(RadioButton *rb_info, GSList *group);

/* Create check button widget */
void create_check_button(CheckButton *cb_info);

/* Create toggle button widget */
void create_toggle_button(ToggleButton *tb_info);

/* Create link button widget */
void create_link_button(LinkButton *lb_info);

/* Create menu button widget */
void create_menu_button(MenuButton *mb_info);

/* Create menu bar from menu items */
GtkWidget* create_menu_bar(MenuItem *items, GtkWidget *menu_bar);

/* Create menu widget */
void create_menu(Menu *menu_info);

/* Create toolbar widget */
void create_toolbar(Toolbar *tb_info);

/* Create combo box widget */
GtkWidget* create_combo_box(ComboBox *combo_info);

/* Create entry widget */
void create_entry(Entry *entry_info);

/* Create search bar widget */
void create_search_bar(SearchBar *sb_info);

/* Create box widget */
void create_box(Box *box_info);

/* Create grid widget */
void create_grid(Grid *grid_info);

#endif /* WIDGET_FACTORY_H */