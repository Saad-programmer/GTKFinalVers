#ifndef UTILS_H
#define UTILS_H

#include "types.h"
#include "globals.h"
#include <gtk/gtk.h>

/* Info functions */
Info* info_create(void);
void info_fill(Info *info, const gchar *data);
void info_free(Info *info);

/* Attribute functions */
Attribute* attribute_create(void);
Attribute* attribute_insert(const gchar *name, const gchar *value, Attribute *list);
void attribute_list_free(Attribute *list);

/* Window functions */
Window* window_create(void);
void window_free(Window *win);

/* HeaderBar functions */
HeaderBar* header_bar_create(void);
void header_bar_free(HeaderBar *hb);

/* Button functions */
Button* button_create(void);
void button_free(Button *btn);

/* Label functions */
Label* label_create(void);
void label_free(Label *label);

/* Image functions */
Image* image_create(void);
void image_free(Image *img);

/* RadioButton functions */
RadioButton* radio_button_create(void);
void radio_button_free(RadioButton *rb);

/* CheckButton functions */
CheckButton* check_button_create(void);
void check_button_free(CheckButton *cb);

/* ToggleButton functions */
ToggleButton* toggle_button_create(void);
void toggle_button_free(ToggleButton *tb);

/* LinkButton functions */
LinkButton* link_button_create(void);
void link_button_free(LinkButton *lb);

/* MenuButton functions */
MenuButton* menu_button_create(void);
void menu_button_free(MenuButton *mb);

/* MenuItem functions */
MenuItem* menu_item_create(void);
void menu_item_free(MenuItem *item);

/* Menu functions */
Menu* menu_create(void);
void menu_free(Menu *menu);

/* ToolItem functions */
ToolItem* tool_item_create(void);
void tool_item_free(ToolItem *item);

/* Toolbar functions */
Toolbar* toolbar_create(void);
void toolbar_free(Toolbar *tb);

/* ComboBox functions */
ComboBox* combo_box_create(void);
void combo_box_free(ComboBox *cb);
void combo_list_free(ComboBox *list);

/* Entry functions */
Entry* entry_create(void);
void entry_free(Entry *entry);

/* SearchBar functions */
SearchBar* search_bar_create(void);
void search_bar_free(SearchBar *sb);

/* Box functions */
Box* box_create(void);
void box_free(Box *box);

/* Grid functions */
Grid* grid_create(void);
void grid_free(Grid *grid);

/* Signal handler functions */
void on_button_clicked(void);
void on_button_hide(GtkWidget *button, gpointer data);

/* Group list management */
GroupNode* group_node_create(GSList *group);
GroupList* group_list_create(void);
int group_list_insert(GroupList *list, GSList *group);
void group_list_free(GroupList *list);

#endif /* UTILS_H */