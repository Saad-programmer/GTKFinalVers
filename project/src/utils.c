#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "globals.h"




/* Create and initialize Info structure */
Info* info_create(void) {
    Info *info = (Info*)malloc(sizeof(Info));
    if (!info) {
        printf("Error allocating Info structure\n");
        exit(-1);
    }
    info->value = NULL;
    info->id = -1;
    return info;
}

/* Fill Info structure with data */
void info_fill(Info *info, const gchar *data) {
    if (info->value)
        g_free(info->value);
    info->value = g_strdup(data);
    info->id = 5;
}

/* Free Info structure */
void info_free(Info *info) {
    if (info) {
        if (info->value)
            g_free(info->value);
        free(info);
    }
}

/* Create and initialize Attribute structure */
Attribute* attribute_create(void) {
    Attribute *attr = (Attribute*)malloc(sizeof(Attribute));
    if (!attr) {
        printf("Error allocating Attribute structure\n");
        exit(-1);
    }
    attr->name = info_create();
    attr->value = info_create();
    attr->next = NULL;
    return attr;
}

/* Insert attribute into list */
Attribute* attribute_insert(const gchar *name, const gchar *value, Attribute *list) {
    Attribute *new_attr = attribute_create();
    info_fill(new_attr->name, name);
    info_fill(new_attr->value, value);
    
    new_attr->next = list;
    return new_attr;
}

/* Free attribute list */
void attribute_list_free(Attribute *list) {
    Attribute *current = list;
    while (current) {
        Attribute *next = current->next;
        info_free(current->name);
        info_free(current->value);
        free(current);
        current = next;
    }
}

/* Window functions */
Window* window_create(void) {
    Window *win = (Window*)malloc(sizeof(Window));
    if (!win) {
        printf("Error allocating Window structure\n");
        exit(-1);
    }
    
    win->title = info_create();
    info_fill(win->title, "default");
    win->icon = info_create();
    win->background = info_create();
    
    win->resizable = TRUE;
    win->modal = FALSE;
    win->type = GTK_WINDOW_TOPLEVEL;
    win->default_size[0] = 100;
    win->default_size[1] = 100;
    win->request_size[0] = -1;
    win->request_size[1] = -1;
    
    win->opacity = 1.0;
    win->fullscreen = FALSE;
    win->keep_below = FALSE;
    win->widget = NULL;
    
    return win;
}

void window_free(Window *win) {
    if (win) {
        info_free(win->title);
        info_free(win->icon);
        info_free(win->background);
        free(win);
    }
}

/* HeaderBar functions */
HeaderBar* header_bar_create(void) {
    HeaderBar *hb = (HeaderBar*)malloc(sizeof(HeaderBar));
    if (!hb) {
        printf("Error allocating HeaderBar structure\n");
        exit(-1);
    }
    
    hb->title = info_create();
    info_fill(hb->title, "default");
    hb->subtitle = info_create();
    info_fill(hb->subtitle, "default");
    hb->decoration_layout = info_create();
    info_fill(hb->decoration_layout, "menu:minimize,maximize,close");
    hb->show_close_button = TRUE;
    hb->widget = NULL;
    
    return hb;
}

void header_bar_free(HeaderBar *hb) {
    if (hb) {
        info_free(hb->title);
        info_free(hb->subtitle);
        info_free(hb->decoration_layout);
        free(hb);
    }
}

/* Button functions */
Button* button_create(void) {
    Button *btn = (Button*)malloc(sizeof(Button));
    if (!btn) {
        printf("Error allocating Button structure\n");
        exit(-1);
    }
    
    btn->label = info_create();
    info_fill(btn->label, "default");
    btn->background = info_create();
    btn->signal = info_create();
    btn->mnemonic = info_create();
    btn->icon_name = info_create();
    
    btn->icon_size = GTK_ICON_SIZE_MENU;
    btn->relief = GTK_RELIEF_NORMAL;
    btn->use_underline = FALSE;
    btn->image_position = GTK_POS_LEFT;
    btn->widget = NULL;
    
    return btn;
}

void button_free(Button *btn) {
    if (btn) {
        info_free(btn->label);
        info_free(btn->background);
        info_free(btn->signal);
        info_free(btn->mnemonic);
        info_free(btn->icon_name);
        free(btn);
    }
}

/* Label functions */
Label* label_create(void) {
    Label *label = (Label*)malloc(sizeof(Label));
    if (!label) {
        printf("Error allocating Label structure\n");
        exit(-1);
    }
    
    label->text = info_create();
    info_fill(label->text, "default");
    label->mnemonic = info_create();
    label->markup = info_create();
    label->markup_mnemonic = info_create();
    label->pattern = info_create();
    
    label->justify = GTK_JUSTIFY_LEFT;
    label->ellipsize = PANGO_ELLIPSIZE_NONE;
    label->selectable = FALSE;
    label->xalign = 0.5;
    label->yalign = 0.5;
    label->widget = NULL;
    
    return label;
}

void label_free(Label *label) {
    if (label) {
        info_free(label->text);
        info_free(label->mnemonic);
        info_free(label->markup);
        info_free(label->markup_mnemonic);
        info_free(label->pattern);
        free(label);
    }
}

/* Image functions */
Image* image_create(void) {
    Image *img = (Image*)malloc(sizeof(Image));
    if (!img) {
        printf("Error allocating Image structure\n");
        exit(-1);
    }
    
    img->request_size[0] = -1;
    img->request_size[1] = -1;
    img->filename = info_create();
    img->signal = info_create();
    info_fill(img->filename, "C:\\Users\\USER\\Desktop\\zzz.png");
    img->animation_file = info_create();
    img->icon_name = info_create();
    img->icon_size = GTK_ICON_SIZE_MENU;
    img->pixel_size = 100;
    img->widget = NULL;
    
    return img;
}

void image_free(Image *img) {
    if (img) {
        info_free(img->filename);
        info_free(img->signal);
        info_free(img->animation_file);
        info_free(img->icon_name);
        free(img);
    }
}

/* RadioButton functions */
RadioButton* radio_button_create(void) {
    RadioButton *rb = (RadioButton*)malloc(sizeof(RadioButton));
    if (!rb) {
        printf("Error allocating RadioButton structure\n");
        exit(-1);
    }
    
    rb->is_main = FALSE;
    rb->label = info_create();
    info_fill(rb->label, "default");
    rb->mnemonic = info_create();
    rb->mode = TRUE;
    rb->widget = NULL;
    
    return rb;
}

void radio_button_free(RadioButton *rb) {
    if (rb) {
        info_free(rb->label);
        info_free(rb->mnemonic);
        free(rb);
    }
}

/* CheckButton functions */
CheckButton* check_button_create(void) {
    CheckButton *cb = (CheckButton*)malloc(sizeof(CheckButton));
    if (!cb) {
        printf("Error allocating CheckButton structure\n");
        exit(-1);
    }
    
    cb->label = info_create();
    info_fill(cb->label, "default");
    cb->mnemonic = info_create();
    cb->mode = TRUE;
    cb->widget = NULL;
    
    return cb;
}

void check_button_free(CheckButton *cb) {
    if (cb) {
        info_free(cb->label);
        info_free(cb->mnemonic);
        free(cb);
    }
}

/* ToggleButton functions */
ToggleButton* toggle_button_create(void) {
    ToggleButton *tb = (ToggleButton*)malloc(sizeof(ToggleButton));
    if (!tb) {
        printf("Error allocating ToggleButton structure\n");
        exit(-1);
    }
    
    tb->label = info_create();
    info_fill(tb->label, "default");
    tb->mnemonic = info_create();
    tb->mode = FALSE;
    tb->inconsistent = FALSE;
    tb->widget = NULL;
    
    return tb;
}

void toggle_button_free(ToggleButton *tb) {
    if (tb) {
        info_free(tb->label);
        info_free(tb->mnemonic);
        free(tb);
    }
}

/* LinkButton functions */
LinkButton* link_button_create(void) {
    LinkButton *lb = (LinkButton*)malloc(sizeof(LinkButton));
    if (!lb) {
        printf("Error allocating LinkButton structure\n");
        exit(-1);
    }
    
    lb->label = info_create();
    info_fill(lb->label, "link");
    lb->url = info_create();
    info_fill(lb->url, "https://www.google.com/?hl=fr");
    lb->visited = FALSE;
    lb->widget = NULL;
    
    return lb;
}

void link_button_free(LinkButton *lb) {
    if (lb) {
        info_free(lb->label);
        info_free(lb->url);
        free(lb);
    }
}

/* MenuButton functions */
MenuButton* menu_button_create(void) {
    MenuButton *mb = (MenuButton*)malloc(sizeof(MenuButton));
    if (!mb) {
        printf("Error allocating MenuButton structure\n");
        exit(-1);
    }
    
    mb->direction = GTK_ARROW_DOWN;
    mb->widget = NULL;
    
    return mb;
}

void menu_button_free(MenuButton *mb) {
    if (mb) {
        free(mb);
    }
}

/* MenuItem functions */
MenuItem* menu_item_create(void) {
    MenuItem *item = (MenuItem*)malloc(sizeof(MenuItem));
    if (!item) {
        printf("Error allocating MenuItem structure\n");
        exit(-1);
    }
    
    item->label = info_create();
    item->icon = info_create();
    item->shortcut = info_create();
    info_fill(item->label, "default");
    item->mnemonic = info_create();
    item->count = 0;
    item->submenu = NULL;
    item->next = NULL;
    item->parent = NULL;
    
    return item;
}

void menu_item_free(MenuItem *item) {
    if (item) {
        info_free(item->label);
        info_free(item->icon);
        info_free(item->shortcut);
        info_free(item->mnemonic);
        
        if (item->submenu)
            menu_item_free(item->submenu);
        if (item->next)
            menu_item_free(item->next);
        
        free(item);
    }
}

/* Menu functions */
Menu* menu_create(void) {
    Menu *menu = (Menu*)malloc(sizeof(Menu));
    if (!menu) {
        printf("Error allocating Menu structure\n");
        exit(-1);
    }
    
    menu->direction = GTK_PACK_DIRECTION_LTR;
    menu->items = NULL;
    menu->widget = NULL;
    
    return menu;
}

void menu_free(Menu *menu) {
    if (menu) {
        if (menu->items)
            menu_item_free(menu->items);
        free(menu);
    }
}

/* ToolItem functions */
ToolItem* tool_item_create(void) {
    ToolItem *item = (ToolItem*)malloc(sizeof(ToolItem));
    if (!item) {
        printf("Error allocating ToolItem structure\n");
        exit(-1);
    }
    
    item->label = info_create();
    info_fill(item->label, "default");
    item->icon_name = info_create();
    info_fill(item->icon_name, "document-open");
    item->tooltip_markup = info_create();
    item->tooltip_text = info_create();
    item->use_underline = FALSE;
    item->next = NULL;
    
    return item;
}

void tool_item_free(ToolItem *item) {
    if (item) {
        info_free(item->label);
        info_free(item->icon_name);
        info_free(item->tooltip_markup);
        info_free(item->tooltip_text);
        
        if (item->next)
            tool_item_free(item->next);
        
        free(item);
    }
}

/* Toolbar functions */
Toolbar* toolbar_create(void) {
    Toolbar *tb = (Toolbar*)malloc(sizeof(Toolbar));
    if (!tb) {
        printf("Error allocating Toolbar structure\n");
        exit(-1);
    }
    
    tb->show_arrow = TRUE;
    tb->icon_size = GTK_ICON_SIZE_MENU;
    tb->style = GTK_TOOLBAR_TEXT;
    tb->items = NULL;
    tb->widget = NULL;
    
    return tb;
}

void toolbar_free(Toolbar *tb) {
    if (tb) {
        if (tb->items)
            tool_item_free(tb->items);
        free(tb);
    }
}

/* ComboBox functions */
ComboBox* combo_box_create(void) {
    ComboBox *cb = (ComboBox*)malloc(sizeof(ComboBox));
    if (!cb) {
        printf("Error allocating ComboBox structure\n");
        exit(-1);
    }
    
    cb->text = info_create();
    cb->visible = info_create();
    cb->next = NULL;
    
    return cb;
}

void combo_box_free(ComboBox *cb) {
    if (cb) {
        info_free(cb->text);
        info_free(cb->visible);
        
        if (cb->next)
            combo_box_free(cb->next);
        
        free(cb);
    }
}

void combo_list_free(ComboBox *list) {
    combo_box_free(list);
}

/* Entry functions */
Entry* entry_create(void) {
    Entry *entry = (Entry*)malloc(sizeof(Entry));
    if (!entry) {
        printf("Error allocating Entry structure\n");
        exit(-1);
    }
    
    entry->text = info_create();
    entry->placeholder = info_create();
    entry->icon_name = info_create();
    entry->icon_tooltip = info_create();
    
    entry->max_length = 80;
    entry->has_frame = TRUE;
    entry->alignment = 0;
    entry->overwrite_mode = TRUE;
    entry->purpose = GTK_INPUT_PURPOSE_EMAIL;
    entry->hints = GTK_INPUT_HINT_NONE;
    entry->widget = NULL;
    entry->icon_position = GTK_ENTRY_ICON_PRIMARY;
    entry->visible = TRUE;
    
    return entry;
}

void entry_free(Entry *entry) {
    if (entry) {
        info_free(entry->text);
        info_free(entry->placeholder);
        info_free(entry->icon_name);
        info_free(entry->icon_tooltip);
        free(entry);
    }
}

/* SearchBar functions */
SearchBar* search_bar_create(void) {
    SearchBar *sb = (SearchBar*)malloc(sizeof(SearchBar));
    if (!sb) {
        printf("Error allocating SearchBar structure\n");
        exit(-1);
    }
    
    sb->search_mode = TRUE;
    sb->show_close_button = TRUE;
    sb->widget = NULL;
    
    return sb;
}

void search_bar_free(SearchBar *sb) {
    if (sb) {
        free(sb);
    }
}

/* Box functions */
Box* box_create(void) {
    Box *box = (Box*)malloc(sizeof(Box));
    if (!box) {
        printf("Error allocating Box structure\n");
        exit(-1);
    }
    
    box->border = info_create();
    box->baseline = GTK_BASELINE_POSITION_TOP;
    box->spacing = 0;
    box->orientation = GTK_ORIENTATION_HORIZONTAL;
    box->homogeneous = FALSE;
    box->widget = NULL;
    
    return box;
}

void box_free(Box *box) {
    if (box) {
        info_free(box->border);
        free(box);
    }
}

/* Grid functions */
Grid* grid_create(void) {
    Grid *grid = (Grid*)malloc(sizeof(Grid));
    if (!grid) {
        printf("Error allocating Grid structure\n");
        exit(-1);
    }
    
    grid->row_spacing = 20;
    grid->column_spacing = 20;
    grid->baseline_row = 0;
    grid->widget = NULL;
    
    return grid;
}

void grid_free(Grid *grid) {
    if (grid) {
        free(grid);
    }
}

/* Signal handler functions */
void on_button_clicked(void) {
    g_print("button clicked\n");
}

void on_button_hide(GtkWidget *button, gpointer data) {
    if (global_image2)
        gtk_widget_hide(global_image2);
}

/* Group list management */
GroupNode* group_node_create(GSList *group) {
    GroupNode *node = (GroupNode*)malloc(sizeof(GroupNode));
    if (!node) {
        printf("Error allocating GroupNode structure\n");
        exit(-1);
    }
    node->group = group;
    node->next = NULL;
    return node;
}

GroupList* group_list_create(void) {
    GroupList *list = (GroupList*)malloc(sizeof(GroupList));
    if (!list) {
        printf("Error allocating GroupList structure\n");
        exit(-1);
    }
    list->groups = group_node_create(NULL);
    list->menu_button = NULL;
    return list;
}

int group_list_insert(GroupList *list, GSList *group) {
    if (!list) return 0;
    
    GroupNode *node = group_node_create(group);
    node->next = list->groups;
    list->groups = node;
    
    return 1;
}

void group_list_free(GroupList *list) {
    if (list) {
        GroupNode *current = list->groups;
        while (current) {
            GroupNode *next = current->next;
            free(current);
            current = next;
        }
        free(list);
    }
}