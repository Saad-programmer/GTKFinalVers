#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include "types.h"

/* Skip whitespace in file */
void skip_whitespace(FILE *file);

/* Parse attribute list from file */
Attribute* parse_attributes(FILE *file);

/* Convert string with format "val1|val2" to integers */
void parse_dimensions(Info *info, int *val1, int *val2);

/* Parse window attributes */
Window* parse_window(FILE *file);

/* Parse header bar attributes */
HeaderBar* parse_header_bar(FILE *file);

/* Parse button attributes */
Button* parse_button(FILE *file);

/* Parse label attributes */
Label* parse_label(FILE *file);

/* Parse image attributes */
Image* parse_image(FILE *file);

/* Parse radio button attributes */
RadioButton* parse_radio_button(FILE *file);

/* Parse check button attributes */
CheckButton* parse_check_button(FILE *file);

/* Parse toggle button attributes */
ToggleButton* parse_toggle_button(FILE *file);

/* Parse link button attributes */
LinkButton* parse_link_button(FILE *file);

/* Parse menu button attributes */
MenuButton* parse_menu_button(FILE *file);

/* Parse menu items */
MenuItem* parse_menu_item(FILE *file);

/* Parse menu attributes */
Menu* parse_menu(FILE *file);

/* Parse toolbar attributes */
ToolItem* parse_tool_item(FILE *file);
ToolItem* parse_tool_item_list(FILE *file);
Toolbar* parse_toolbar(FILE *file);

/* Parse combo box list */
ComboBox* parse_combo_list(FILE *file);

/* Parse entry attributes */
Entry* parse_entry(FILE *file);

/* Parse search bar attributes */
SearchBar* parse_search_bar(FILE *file);

/* Parse box attributes */
Box* parse_box(FILE *file);

/* Parse grid attributes */
Grid* parse_grid(FILE *file);

#endif /* PARSER_H */