#include "parser.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "utils.h"

/* Skip whitespace in file */
void skip_whitespace(FILE *file) {
    char c = fgetc(file);
    while (c == ' ' || c == '\t' || c == '\n') {
        c = fgetc(file);
    }
    ungetc(c, file);
}

/* Parse attribute list from file */
Attribute* parse_attributes(FILE *file) {
    char c;
    char name[50] = {0};
    char value[50] = {0};
    Attribute *list = NULL;
    
    c = fgetc(file);
    if (c == '>') {
        fscanf(file, "\n");
        skip_whitespace(file);
        return NULL;
    }
    
    do {
        ungetc(c, file);
        fscanf(file, "%50[^=]=%50[^,],", name, value);
        list = attribute_insert(name, value, list);
        c = fgetc(file);
    } while (c != '>');
    
    fscanf(file, "\n");
    skip_whitespace(file);
    
    return list;
}

/* Convert string with format "val1|val2" to integers */
void parse_dimensions(Info *info, int *val1, int *val2) {
    int i = 0;
    int val = 0, k;
    
    if (!info || !info->value) return;
    
    while (info->value[i] != '\0') {
        if (info->value[i] == '|') {
            *val1 = val;
            val = 0;
        } else {
            k = info->value[i] - '0';
            val = val * 10 + k;
        }
        i++;
    }
    *val2 = val;
}

/* Parse window attributes */
Window* parse_window(FILE *file) {
    float f;
    int val1, val2;
    Attribute *list = parse_attributes(file);
    Attribute *current;
    Window *win = window_create();
    
    if (!list) return win;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "typewin") == 0) {
            if (strcmp(current->value->value, "GTK_WINDOW_TOPLEVEL") == 0)
                win->type = GTK_WINDOW_TOPLEVEL;
            else if (strcmp(current->value->value, "GTK_WINDOW_POPUP") == 0)
                win->type = GTK_WINDOW_POPUP;
        }
        else if (strcmp(current->name->value, "title") == 0)
            info_fill(win->title, current->value->value);
        else if (strcmp(current->name->value, "resia") == 0) {
            win->resizable = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "modal") == 0) {
            win->modal = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "dfs") == 0) {
            parse_dimensions(current->value, &val1, &val2);
            win->default_size[0] = val1;
            win->default_size[1] = val2;
        }
        else if (strcmp(current->name->value, "rqs") == 0) {
            parse_dimensions(current->value, &val1, &val2);
            win->request_size[0] = val1;
            win->request_size[1] = val2;
            win->default_size[0] = -1;
            win->default_size[1] = -1;
        }
        else if (strcmp(current->name->value, "ico") == 0)
            info_fill(win->icon, current->value->value);
        else if (strcmp(current->name->value, "opa") == 0) {
            f = atof(current->value->value);
            win->opacity = f;
        }
        else if (strcmp(current->name->value, "fulls") == 0) {
            win->fullscreen = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "kepb") == 0) {
            win->keep_below = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "back") == 0)
            info_fill(win->background, current->value->value);
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return win;
}

/* Parse header bar attributes */
HeaderBar* parse_header_bar(FILE *file) {
    Attribute *list = parse_attributes(file);
    Attribute *current;
    HeaderBar *hb = header_bar_create();
    
    if (!list) return hb;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "title") == 0)
            info_fill(hb->title, current->value->value);
        else if (strcmp(current->name->value, "subt") == 0)
            info_fill(hb->subtitle, current->value->value);
        else if (strcmp(current->name->value, "clbsh") == 0) {
            hb->show_close_button = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "declay") == 0)
            info_fill(hb->decoration_layout, current->value->value);
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return hb;
}

/* Parse button attributes */
Button* parse_button(FILE *file) {
    Attribute *list = parse_attributes(file);
    Attribute *current;
    Button *btn = button_create();
    
    if (!list) return btn;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "lab") == 0)
            info_fill(btn->label, current->value->value);
        else if (strcmp(current->name->value, "mnemonic") == 0) {
            info_fill(btn->mnemonic, current->value->value);
            btn->label->id = -1;
        }
        else if (strcmp(current->name->value, "bticf") == 0) {
            info_fill(btn->icon_name, current->value->value);
            btn->label->id = -1;
        }
        else if (strcmp(current->name->value, "ics") == 0) {
            if (strcmp(current->value->value, "GTK_ICON_SIZE_INVALID") == 0)
                btn->icon_size = GTK_ICON_SIZE_INVALID;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_SMALL_TOOLBAR") == 0)
                btn->icon_size = GTK_ICON_SIZE_SMALL_TOOLBAR;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_LARGE_TOOLBAR") == 0)
                btn->icon_size = GTK_ICON_SIZE_LARGE_TOOLBAR;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_BUTTON") == 0)
                btn->icon_size = GTK_ICON_SIZE_BUTTON;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_DND") == 0)
                btn->icon_size = GTK_ICON_SIZE_DND;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_DIALOG") == 0)
                btn->icon_size = GTK_ICON_SIZE_DIALOG;
        }
        else if (strcmp(current->name->value, "rlt") == 0) {
            if (strcmp(current->value->value, "GTK_RELIEF_HALF") == 0)
                btn->relief = GTK_RELIEF_HALF;
            else if (strcmp(current->value->value, "GTK_RELIEF_NONE") == 0)
                btn->relief = GTK_RELIEF_NONE;
        }
        else if (strcmp(current->name->value, "usun") == 0) {
            btn->use_underline = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "impos") == 0) {
            if (strcmp(current->value->value, "GTK_POS_RIGHT") == 0)
                btn->image_position = GTK_POS_RIGHT;
            else if (strcmp(current->value->value, "GTK_POS_TOP") == 0)
                btn->image_position = GTK_POS_TOP;
            else if (strcmp(current->value->value, "GTK_POS_BOTTOM") == 0)
                btn->image_position = GTK_POS_BOTTOM;
        }
        else if (strcmp(current->name->value, "back") == 0)
            info_fill(btn->background, current->value->value);
        else if (strcmp(current->name->value, "signal") == 0)
            info_fill(btn->signal, current->value->value);
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return btn;
}

/* Parse label attributes */
Label* parse_label(FILE *file) {
    double f;
    Attribute *list = parse_attributes(file);
    Attribute *current;
    Label *label = label_create();
    
    if (!list) return label;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "labna") == 0)
            info_fill(label->text, current->value->value);
        else if (strcmp(current->name->value, "labmn") == 0) {
            info_fill(label->mnemonic, current->value->value);
            label->text->id = -1;
        }
        else if (strcmp(current->name->value, "labmar") == 0)
            info_fill(label->markup, current->value->value);
        else if (strcmp(current->name->value, "labmarm") == 0)
            info_fill(label->markup_mnemonic, current->value->value);
        else if (strcmp(current->name->value, "patt") == 0)
            info_fill(label->pattern, current->value->value);
        else if (strcmp(current->name->value, "just") == 0) {
            if (strcmp(current->value->value, "GTK_JUSTIFY_RIGHT") == 0)
                label->justify = GTK_JUSTIFY_RIGHT;
            else if (strcmp(current->value->value, "GTK_JUSTIFY_CENTER") == 0)
                label->justify = GTK_JUSTIFY_CENTER;
            else if (strcmp(current->value->value, "GTK_JUSTIFY_FILL") == 0)
                label->justify = GTK_JUSTIFY_FILL;
        }
        else if (strcmp(current->name->value, "xlig") == 0) {
            f = atof(current->value->value);
            label->xalign = f;
        }
        else if (strcmp(current->name->value, "ylig") == 0) {
            f = atof(current->value->value);
            label->yalign = f;
        }
        else if (strcmp(current->name->value, "ellip") == 0) {
            if (strcmp(current->value->value, "PANGO_ELLIPSIZE_START") == 0)
                label->ellipsize = PANGO_ELLIPSIZE_START;
            else if (strcmp(current->value->value, "PANGO_ELLIPSIZE_MIDDLE") == 0)
                label->ellipsize = PANGO_ELLIPSIZE_MIDDLE;
            else if (strcmp(current->value->value, "PANGO_ELLIPSIZE_END") == 0)
                label->ellipsize = PANGO_ELLIPSIZE_END;
        }
        else if (strcmp(current->name->value, "selec") == 0) {
            label->selectable = (strcmp(current->value->value, "TRUE") == 0);
        }
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return label;
}

/* Parse image attributes */
Image* parse_image(FILE *file) {
    int f;
    int val1, val2;
    Attribute *list = parse_attributes(file);
    Attribute *current;
    Image *img = image_create();
    
    if (!list) return img;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "nmfil") == 0) {
            info_fill(img->filename, current->value->value);
        }
        else if (strcmp(current->name->value, "anmf") == 0) {
            info_fill(img->animation_file, current->value->value);
            img->filename->id = -1;
        }
        else if (strcmp(current->name->value, "icona") == 0) {
            info_fill(img->icon_name, current->value->value);
            img->filename->id = -1;
        }
        else if (strcmp(current->name->value, "icons") == 0) {
            if (strcmp(current->value->value, "GTK_ICON_SIZE_BUTTON") == 0)
                img->icon_size = GTK_ICON_SIZE_BUTTON;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_DND") == 0)
                img->icon_size = GTK_ICON_SIZE_DND;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_DIALOG") == 0)
                img->icon_size = GTK_ICON_SIZE_DIALOG;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_SMALL_TOOLBAR") == 0)
                img->icon_size = GTK_ICON_SIZE_SMALL_TOOLBAR;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_LARGE_TOOLBAR") == 0)
                img->icon_size = GTK_ICON_SIZE_LARGE_TOOLBAR;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_MENU") == 0)
                img->icon_size = GTK_ICON_SIZE_MENU;
        }
        else if (strcmp(current->name->value, "pix") == 0) {
            f = atoi(current->value->value);
            img->pixel_size = f;
        }
        else if (strcmp(current->name->value, "rqs") == 0) {
            parse_dimensions(current->value, &val1, &val2);
            img->request_size[0] = val1;
            img->request_size[1] = val2;
        }
        else if (strcmp(current->name->value, "signal") == 0) {
            info_fill(img->signal, current->value->value);
        }
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return img;
}

/* Parse radio button attributes */
RadioButton* parse_radio_button(FILE *file) {
    Attribute *list = parse_attributes(file);
    Attribute *current;
    RadioButton *rb = radio_button_create();
    
    if (!list) return rb;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "label") == 0)
            info_fill(rb->label, current->value->value);
        else if (strcmp(current->name->value, "labmne") == 0) {
            info_fill(rb->mnemonic, current->value->value);
            rb->label->id = -1;
        }
        else if (strcmp(current->name->value, "mode") == 0) {
            rb->mode = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "mainrdb") == 0) {
            rb->is_main = (strcmp(current->value->value, "TRUE") == 0);
        }
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return rb;
}

/* Parse check button attributes */
CheckButton* parse_check_button(FILE *file) {
    Attribute *list = parse_attributes(file);
    Attribute *current;
    CheckButton *cb = check_button_create();
    
    if (!list) return cb;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "label") == 0)
            info_fill(cb->label, current->value->value);
        else if (strcmp(current->name->value, "labmne") == 0) {
            info_fill(cb->mnemonic, current->value->value);
            cb->label->id = -1;
        }
        else if (strcmp(current->name->value, "mode") == 0) {
            cb->mode = (strcmp(current->value->value, "TRUE") == 0);
        }
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return cb;
}

/* Parse toggle button attributes */
ToggleButton* parse_toggle_button(FILE *file) {
    Attribute *list = parse_attributes(file);
    Attribute *current;
    ToggleButton *tb = toggle_button_create();
    
    if (!list) return tb;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "label") == 0)
            info_fill(tb->label, current->value->value);
        else if (strcmp(current->name->value, "labmne") == 0) {
            info_fill(tb->mnemonic, current->value->value);
            tb->label->id = -1;
        }
        else if (strcmp(current->name->value, "mode") == 0) {
            tb->mode = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "incon") == 0) {
            tb->inconsistent = (strcmp(current->value->value, "TRUE") == 0);
        }
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return tb;
}

/* Parse link button attributes */
LinkButton* parse_link_button(FILE *file) {
    Attribute *list = parse_attributes(file);
    Attribute *current;
    LinkButton *lb = link_button_create();
    
    if (!list) return lb;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "label") == 0)
            info_fill(lb->label, current->value->value);
        else if (strcmp(current->name->value, "url") == 0)
            info_fill(lb->url, current->value->value);
        else if (strcmp(current->name->value, "vise") == 0) {
            lb->visited = (strcmp(current->value->value, "TRUE") == 0);
        }
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return lb;
}

/* Parse menu button attributes */
MenuButton* parse_menu_button(FILE *file) {
    Attribute *list = parse_attributes(file);
    MenuButton *mb = menu_button_create();
    
    if (!list) return mb;
    
    if (strcmp(list->value->value, "GTK_ARROW_UP") == 0)
        mb->direction = GTK_ARROW_UP;
    else if (strcmp(list->value->value, "GTK_ARROW_LEFT") == 0)
        mb->direction = GTK_ARROW_LEFT;
    else if (strcmp(list->value->value, "GTK_ARROW_RIGHT") == 0)
        mb->direction = GTK_ARROW_RIGHT;
    else if (strcmp(list->value->value, "GTK_ARROW_NONE") == 0)
        mb->direction = GTK_ARROW_NONE;
    
    attribute_list_free(list);
    return mb;
}

/* Parse menu items */
MenuItem* parse_menu_item(FILE *file) {
    char tag[30], c;
    int k = 1;
    MenuItem *in, *p, *ne;
    Attribute *list, *q;
    
    fscanf(file, "<%30[^ ] ", tag);
    list = parse_attributes(file);
    
    in = menu_item_create();
    
    q = list;
    while (q) {
        if (strcmp(q->name->value, "label") == 0)
            info_fill(in->label, q->value->value);
        else if (strcmp(q->name->value, "mnemo") == 0) {
            info_fill(in->mnemonic, q->value->value);
            in->label->id = -1;
        }
        else if (strcmp(q->name->value, "short") == 0)
            info_fill(in->shortcut, q->value->value);
        else if (strcmp(q->name->value, "icon") == 0)
            info_fill(in->icon, q->value->value);
        
        q = q->next;
    }
    
    attribute_list_free(list);
    p = in;
    
    do {
        fscanf(file, "<%30[^ ] ", tag);
        if (strcmp(tag, "item") == 0) {
            list = parse_attributes(file);
            ne = menu_item_create();
            
            q = list;
            while (q) {
                if (strcmp(q->name->value, "label") == 0)
                    info_fill(ne->label, q->value->value);
                else if (strcmp(q->name->value, "mnemo") == 0) {
                    info_fill(ne->mnemonic, q->value->value);
                    ne->label->id = -1;
                }
                else if (strcmp(q->name->value, "short") == 0)
                    info_fill(ne->shortcut, q->value->value);
                else if (strcmp(q->name->value, "icon") == 0)
                    info_fill(ne->icon, q->value->value);
                
                q = q->next;
            }
            
            attribute_list_free(list);
            
            if (k == 0) {
                p->submenu = ne;
                ne->parent = p;
                p = ne;
                k = 1;
            } else {
                p->next = ne;
                ne->parent = p;
                p = ne;
            }
        } else if (strcmp(tag, "/item") == 0) {
            fscanf(file, ">\n");
            skip_whitespace(file);
            while (p->count == 1) p = p->parent;
            p->count = 1;
            k = 0;
        }
    } while (strcmp(tag, "/menu") != 0);
    
    fscanf(file, ">\n");
    skip_whitespace(file);
    
    return in;
}

/* Parse menu attributes */
Menu* parse_menu(FILE *file) {
    Attribute *list = parse_attributes(file);
    Menu *menu = menu_create();
    
    if (!list) return menu;
    
    if (strcmp(list->value->value, "GTK_PACK_DIRECTION_RTL") == 0)
        menu->direction = GTK_PACK_DIRECTION_RTL;
    else if (strcmp(list->value->value, "GTK_PACK_DIRECTION_TTB") == 0)
        menu->direction = GTK_PACK_DIRECTION_TTB;
    else if (strcmp(list->value->value, "GTK_PACK_DIRECTION_BTT") == 0)
        menu->direction = GTK_PACK_DIRECTION_BTT;
    
    attribute_list_free(list);
    menu->items = parse_menu_item(file);
    
    return menu;
}

/* Parse toolbar attributes and items */
ToolItem* parse_tool_item(FILE *file) {
    Attribute *list = parse_attributes(file);
    Attribute *current;
    ToolItem *item = tool_item_create();
    
    if (!list) return item;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "label") == 0)
            info_fill(item->label, current->value->value);
        else if (strcmp(current->name->value, "icnam") == 0) {
            info_fill(item->icon_name, current->value->value);
            item->label->id = -1;
        }
        else if (strcmp(current->name->value, "tolmar") == 0)
            info_fill(item->tooltip_markup, current->value->value);
        else if (strcmp(current->name->value, "toltex") == 0)
            info_fill(item->tooltip_text, current->value->value);
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return item;
}

ToolItem* parse_tool_item_list(FILE *file) {
    char tag[30];
    ToolItem *list = NULL;
    ToolItem *new_item = NULL;
    
    fscanf(file, "<%35[^ ] ", tag);
    list = parse_tool_item(file);
    fscanf(file, "<%35[^>]>\n", tag);
    skip_whitespace(file);
    fscanf(file, "<%35[^ ] ", tag);
    
    while (strcmp(tag, "/toolbar") != 0) {
        new_item = parse_tool_item(file);
        new_item->next = list;
        list = new_item;
        
        fscanf(file, "<%35[^>]>\n", tag);
        skip_whitespace(file);
        fscanf(file, "<%35[^ ] ", tag);
    }
    
    fscanf(file, ">\n");
    skip_whitespace(file);
    
    return list;
}

Toolbar* parse_toolbar(FILE *file) {
    Attribute *list = parse_attributes(file);
    Attribute *current;
    Toolbar *tb = toolbar_create();
    
    if (!list) return tb;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "shoar") == 0) {
            tb->show_arrow = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "icsiz") == 0) {
            if (strcmp(current->value->value, "GTK_ICON_SIZE_INVALID") == 0)
                tb->icon_size = GTK_ICON_SIZE_INVALID;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_SMALL_TOOLBAR") == 0)
                tb->icon_size = GTK_ICON_SIZE_SMALL_TOOLBAR;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_LARGE_TOOLBAR") == 0)
                tb->icon_size = GTK_ICON_SIZE_LARGE_TOOLBAR;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_BUTTON") == 0)
                tb->icon_size = GTK_ICON_SIZE_BUTTON;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_DND") == 0)
                tb->icon_size = GTK_ICON_SIZE_DND;
            else if (strcmp(current->value->value, "GTK_ICON_SIZE_DIALOG") == 0)
                tb->icon_size = GTK_ICON_SIZE_DIALOG;
        }
        else if (strcmp(current->name->value, "styl") == 0) {
            if (strcmp(current->value->value, "GTK_TOOLBAR_ICONS") == 0)
                tb->style = GTK_TOOLBAR_ICONS;
            else if (strcmp(current->value->value, "GTK_TOOLBAR_BOTH") == 0)
                tb->style = GTK_TOOLBAR_BOTH;
            else if (strcmp(current->value->value, "GTK_TOOLBAR_BOTH_HORIZ") == 0)
                tb->style = GTK_TOOLBAR_BOTH_HORIZ;
        }
        
        current = current->next;
    }
    
    attribute_list_free(list);
    tb->items = parse_tool_item_list(file);
    
    return tb;
}

/* Parse combo box list */
ComboBox* parse_combo_list(FILE *file) {
    char tag[30];
    char text[30];
    Attribute *list, *current;
    ComboBox *head = NULL;
    ComboBox *new_item = NULL;
    
    fscanf(file, "%35[^ ] ", tag);
    list = parse_attributes(file);
    
    head = combo_box_create();
    current = list;
    while (current) {
        if (strcmp(current->name->value, "value") == 0)
            info_fill(head->text, current->value->value);
        else if (strcmp(current->name->value, "visib") == 0)
            info_fill(head->visible, current->value->value);
        
        current = current->next;
    }
    
    attribute_list_free(list);
    fscanf(file, "%35[^>]>\n", tag);
    skip_whitespace(file);
    fscanf(file, "<%35[^ ] ", tag);
    
    while (strcmp(tag, "/combotext") != 0) {
        list = parse_attributes(file);
        new_item = combo_box_create();
        
        current = list;
        while (current) {
            if (strcmp(current->name->value, "value") == 0)
                info_fill(new_item->text, current->value->value);
            else if (strcmp(current->name->value, "visib") == 0)
                info_fill(new_item->visible, current->value->value);
            
            current = current->next;
        }
        
        attribute_list_free(list);
        new_item->next = head;
        head = new_item;
        
        fscanf(file, "%35[^>]>\n", tag);
        skip_whitespace(file);
        fscanf(file, "<%35[^ ] ", tag);
    }
    
    fscanf(file, ">\n");
    skip_whitespace(file);
    
    return head;
}

/* Parse entry attributes */
Entry* parse_entry(FILE *file) {
    int val;
    Attribute *list = parse_attributes(file);
    Attribute *current;
    Entry *entry = entry_create();
    
    if (!list) return entry;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "text") == 0)
            info_fill(entry->text, current->value->value);
        else if (strcmp(current->name->value, "vis") == 0) {
            entry->visible = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "mxen") == 0)
            entry->max_length = atoi(current->value->value);
        else if (strcmp(current->name->value, "fram") == 0) {
            entry->has_frame = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "alig") == 0)
            entry->alignment = atof(current->value->value);
        else if (strcmp(current->name->value, "plah") == 0)
            info_fill(entry->placeholder, current->value->value);
        else if (strcmp(current->name->value, "ovew") == 0) {
            entry->overwrite_mode = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "icpos") == 0) {
            if (strcmp(current->value->value, "GTK_ENTRY_ICON_SECONDARY") == 0)
                entry->icon_position = GTK_ENTRY_ICON_SECONDARY;
            else
                entry->icon_position = GTK_ENTRY_ICON_PRIMARY;
        }
        else if (strcmp(current->name->value, "icnam") == 0)
            info_fill(entry->icon_name, current->value->value);
        else if (strcmp(current->name->value, "tooltex") == 0)
            info_fill(entry->icon_tooltip, current->value->value);
        else if (strcmp(current->name->value, "purp") == 0) {
            if (strcmp(current->value->value, "GTK_INPUT_PURPOSE_FREE_FORM") == 0)
                entry->purpose = GTK_INPUT_PURPOSE_FREE_FORM;
            else if (strcmp(current->value->value, "GTK_INPUT_PURPOSE_DIGITS") == 0)
                entry->purpose = GTK_INPUT_PURPOSE_DIGITS;
            else if (strcmp(current->value->value, "GTK_INPUT_PURPOSE_NUMBER") == 0)
                entry->purpose = GTK_INPUT_PURPOSE_NUMBER;
            else if (strcmp(current->value->value, "GTK_INPUT_PURPOSE_PHONE") == 0)
                entry->purpose = GTK_INPUT_PURPOSE_PHONE;
            else if (strcmp(current->value->value, "GTK_INPUT_PURPOSE_URL") == 0)
                entry->purpose = GTK_INPUT_PURPOSE_URL;
            else if (strcmp(current->value->value, "GTK_INPUT_PURPOSE_EMAIL") == 0)
                entry->purpose = GTK_INPUT_PURPOSE_EMAIL;
            else if (strcmp(current->value->value, "GTK_INPUT_PURPOSE_NAME") == 0)
                entry->purpose = GTK_INPUT_PURPOSE_NAME;
            else if (strcmp(current->value->value, "GTK_INPUT_PURPOSE_PASSWORD") == 0)
                entry->purpose = GTK_INPUT_PURPOSE_PASSWORD;
            else if (strcmp(current->value->value, "GTK_INPUT_PURPOSE_PIN") == 0)
                entry->purpose = GTK_INPUT_PURPOSE_PIN;
            else if (strcmp(current->value->value, "GTK_INPUT_PURPOSE_TERMINAL") == 0)
                entry->purpose = GTK_INPUT_PURPOSE_TERMINAL;
        }
        else if (strcmp(current->name->value, "hints") == 0) {
            if (strcmp(current->value->value, "GTK_INPUT_HINT_LOWERCASE") == 0)
                entry->hints = GTK_INPUT_HINT_LOWERCASE;
            else if (strcmp(current->value->value, "GTK_INPUT_HINT_UPPERCASE_CHARS") == 0)
                entry->hints = GTK_INPUT_HINT_UPPERCASE_CHARS;
            else if (strcmp(current->value->value, "GTK_INPUT_HINT_UPPERCASE_WORDS") == 0)
                entry->hints = GTK_INPUT_HINT_UPPERCASE_WORDS;
            else if (strcmp(current->value->value, "GTK_INPUT_HINT_UPPERCASE_SENTENCES") == 0)
                entry->hints = GTK_INPUT_HINT_UPPERCASE_SENTENCES;
            else if (strcmp(current->value->value, "GTK_INPUT_HINT_INHIBIT_OSK") == 0)
                entry->hints = GTK_INPUT_HINT_INHIBIT_OSK;
            else if (strcmp(current->value->value, "GTK_INPUT_HINT_SPELLCHECK") == 0)
                entry->hints = GTK_INPUT_HINT_SPELLCHECK;
            else if (strcmp(current->value->value, "GTK_INPUT_HINT_NO_EMOJI") == 0)
                entry->hints = GTK_INPUT_HINT_NO_EMOJI;
        }
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return entry;
}

/* Parse search bar attributes */
SearchBar* parse_search_bar(FILE *file) {
    Attribute *list = parse_attributes(file);
    Attribute *current;
    SearchBar *sb = search_bar_create();
    
    if (!list) return sb;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "seamod") == 0) {
            sb->search_mode = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "shclb") == 0) {
            sb->show_close_button = (strcmp(current->value->value, "TRUE") == 0);
        }
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return sb;
}

/* Parse box attributes */
Box* parse_box(FILE *file) {
    int val;
    Attribute *list = parse_attributes(file);
    Attribute *current;
    Box *box = box_create();
    
    if (!list) return box;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "hom") == 0) {
            box->homogeneous = (strcmp(current->value->value, "TRUE") == 0);
        }
        else if (strcmp(current->name->value, "orien") == 0) {
            if (strcmp(current->value->value, "GTK_ORIENTATION_VERTICAL") == 0)
                box->orientation = GTK_ORIENTATION_VERTICAL;
            else if (strcmp(current->value->value, "GTK_ORIENTATION_HORIZONTAL") == 0)
                box->orientation = GTK_ORIENTATION_HORIZONTAL;
        }
        else if (strcmp(current->name->value, "spac") == 0)
            box->spacing = atoi(current->value->value);
        else if (strcmp(current->name->value, "baslp") == 0) {
            if (strcmp(current->value->value, "GTK_BASELINE_POSITION_CENTER") == 0)
                box->baseline = GTK_BASELINE_POSITION_CENTER;
            else if (strcmp(current->value->value, "GTK_BASELINE_POSITION_BOTTOM") == 0)
                box->baseline = GTK_BASELINE_POSITION_BOTTOM;
        }
        else if (strcmp(current->name->value, "border") == 0)
            info_fill(box->border, current->value->value);
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return box;
}

/* Parse grid attributes */
Grid* parse_grid(FILE *file) {
    Attribute *list = parse_attributes(file);
    Attribute *current;
    Grid *grid = grid_create();
    
    if (!list) return grid;
    
    current = list;
    while (current) {
        if (strcmp(current->name->value, "rowspa") == 0)
            grid->row_spacing = atoi(current->value->value);
        else if (strcmp(current->name->value, "colspa") == 0)
            grid->column_spacing = atoi(current->value->value);
        else if (strcmp(current->name->value, "spac") == 0)
            grid->baseline_row = atoi(current->value->value);
        
        current = current->next;
    }
    
    attribute_list_free(list);
    return grid;
}