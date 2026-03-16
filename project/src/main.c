#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "parser.h"
#include "widget_factory.h"
#include "utils.h"


#include "globals.h"

/* No need to redeclare global variables - they're in globals.h */

/* Forward declaration */


/* Forward declaration */
GtkWidget* parse_widget(FILE *file, GroupList *group_info);


/* Forward declaration */
GtkWidget* parse_widget(FILE *file, GroupList *group_info);

/* Main widget parsing function */

void Initialisation() {
    gtk_init(NULL, NULL);
}

void StartApplication() {
    gtk_main();
}
GtkWidget* parse_widget(FILE *file, GroupList *group_info) {
    char tag[35];
    char attr[35];
    char temp[35];
    int x, y, width, height;
    
    fscanf(file, "<%35[^ ] ", tag);
    
    if (strcmp(tag, "window") == 0) {
        Window *win = parse_window(file);
        create_window(win);
        
        fscanf(file, "<%35[^ ] ", tag);
        fscanf(file, "%35[^>]>\n", attr);
        skip_whitespace(file);
        
        do {
            if (strcmp(attr, "headerbar") == 0) {
                gtk_window_set_titlebar(GTK_WINDOW(win->widget), 
                                        parse_widget(file, group_info));
            }
            else if (strcmp(attr, "container-add") == 0) {
                gtk_container_add(GTK_CONTAINER(win->widget), 
                                 parse_widget(file, group_info));
            }
            
            fscanf(file, "<%35[^>]>\n", temp);
            skip_whitespace(file);
            fscanf(file, "<%35[^ ] ", tag);
            
            if (strcmp(tag, "child") == 0) {
                fscanf(file, "%35[^>]>\n", attr);
                skip_whitespace(file);
            }
        } while (strcmp(tag, "child") == 0);
        
        fscanf(file, ">\n");
        skip_whitespace(file);
        return win->widget;
    }
    else if (strcmp(tag, "headbar") == 0) {
        HeaderBar *hb = parse_header_bar(file);
        create_header_bar(hb);
        fscanf(file, "%35[^>]>\n", attr);
        skip_whitespace(file);
        return hb->widget;
    }
    else if (strcmp(tag, "box") == 0) {
        Box *box = parse_box(file);
        create_box(box);
        
        fscanf(file, "<%35[^ ] ", tag);
        fscanf(file, "%35[^>]>\n", attr);
        skip_whitespace(file);
        
        do {
            if (strcmp(attr, "pack-start") == 0) {
                gtk_box_pack_start(GTK_BOX(box->widget), 
                                   parse_widget(file, group_info), 
                                   FALSE, TRUE, 0);
            }
            else if (strcmp(attr, "pack-end") == 0) {
                gtk_box_pack_end(GTK_BOX(box->widget), 
                                 parse_widget(file, group_info), 
                                 FALSE, FALSE, 0);
            }
            
            fscanf(file, "<%35[^>]>\n", temp);
            skip_whitespace(file);
            fscanf(file, "<%35[^ ] ", tag);
            
            if (strcmp(tag, "child") == 0) {
                fscanf(file, "%35[^>]>\n", attr);
                skip_whitespace(file);
            }
        } while (strcmp(tag, "child") == 0);
        
        fscanf(file, ">\n");
        skip_whitespace(file);
        gtk_widget_show_all(box->widget);
        return box->widget;
    }
    else if (strcmp(tag, "layout") == 0) {
        int val1, val2;
        Info *pos_info = info_create();
        
        GtkWidget *layout = gtk_layout_new(NULL, NULL);
        fscanf(file, ">\n");
        skip_whitespace(file);
        
        fscanf(file, "<%35[^ ] ", tag);
        fscanf(file, "%35[^>]>\n", attr);
        sscanf(attr, "%d|%d", &val1, &val2);
        skip_whitespace(file);
        
        do {
            gtk_layout_put(GTK_LAYOUT(layout), 
                          parse_widget(file, group_info), 
                          val1, val2);
            
            fscanf(file, "<%35[^>]>\n", temp);
            skip_whitespace(file);
            fscanf(file, "<%35[^ ] ", tag);
            
            if (strcmp(tag, "child") == 0) {
                fscanf(file, "%35[^>]>\n", attr);
                skip_whitespace(file);
                info_fill(pos_info, attr);
                parse_dimensions(pos_info, &val1, &val2);
            }
        } while (strcmp(tag, "child") == 0);
        
        fscanf(file, ">\n");
        skip_whitespace(file);
        gtk_widget_show_all(layout);
        info_free(pos_info); // 
        return layout;
    }
    else if (strcmp(tag, "notebook") == 0) {
        fpos_t pos;
        GtkWidget *notebook = gtk_notebook_new();
        
        fscanf(file, ">\n");
        skip_whitespace(file);
        
        do {
            gtk_notebook_append_page(GTK_NOTEBOOK(notebook),
                                    parse_widget(file, group_info),
                                    parse_widget(file, group_info));
            
            fgetpos(file, &pos);
            fscanf(file, "<%35[^ ] ", tag);
            if (strcmp(tag, "/notebook") != 0) {
                fsetpos(file, &pos);
            }
        } while (strcmp(tag, "/notebook") != 0);
        
        fscanf(file, ">\n");
        skip_whitespace(file);
        gtk_widget_set_size_request(notebook, 400, 400);
        return notebook;
    }
    else if (strcmp(tag, "fixed") == 0) {
        int val1, val2;
        Info *pos_info = info_create();
        
        GtkWidget *fixed = gtk_fixed_new();
        fscanf(file, ">\n");
        skip_whitespace(file);
        
        fscanf(file, "<%35[^ ] ", tag);
        fscanf(file, "%35[^>]>\n", attr);
        sscanf(attr, "%d|%d", &val1, &val2);
        skip_whitespace(file);
        
        do {
            gtk_fixed_put(GTK_FIXED(fixed), 
                         parse_widget(file, group_info), 
                         val1, val2);
            
            fscanf(file, "<%35[^>]>\n", temp);
            skip_whitespace(file);
            fscanf(file, "<%35[^ ] ", tag);
            
            if (strcmp(tag, "child") == 0) {
                fscanf(file, "%35[^>]>\n", attr);
                skip_whitespace(file);
                info_fill(pos_info, attr);
                parse_dimensions(pos_info, &val1, &val2);
            }
        } while (strcmp(tag, "child") == 0);
        
        fscanf(file, ">\n");
        skip_whitespace(file);
        gtk_widget_show_all(fixed);
        info_free(pos_info);
        return fixed;
    }
    else if (strcmp(tag, "toolbar") == 0) {
        Toolbar *tb = parse_toolbar(file);
        create_toolbar(tb);
        return tb->widget;
    }
    else if (strcmp(tag, "entry") == 0) {
        Entry *entry = parse_entry(file);
        create_entry(entry);
        fscanf(file, "%35[^>]>\n", attr);
        skip_whitespace(file);
        return entry->widget;
    }
    else if (strcmp(tag, "btn") == 0) {
        Button *btn = parse_button(file);
        create_button(btn);
        fscanf(file, "<%35[^>]>\n", attr);
        skip_whitespace(file);
        return btn->widget;
    }
    else if (strcmp(tag, "menu") == 0) {
        Menu *menu = parse_menu(file);
        create_menu(menu);
        gtk_widget_show_all(menu->widget);
        group_info->menu_button = menu->widget;
        return menu->widget;
    }
    else if (strcmp(tag, "combotext") == 0) {
        fscanf(file, ">\n");
        ComboBox *combo = parse_combo_list(file);
        GtkWidget *combo_widget = create_combo_box(combo);
        combo_list_free(combo);
        return combo_widget;
    }
    else if (strcmp(tag, "linkbutton") == 0) {
        LinkButton *lb = parse_link_button(file);
        create_link_button(lb);
        fscanf(file, "<%35[^>]>\n", attr);
        skip_whitespace(file);
        return lb->widget;
    }
    else if (strcmp(tag, "tglbutton") == 0) {
        ToggleButton *tb = parse_toggle_button(file);
        create_toggle_button(tb);
        fscanf(file, "<%35[^>]>\n", attr);
        skip_whitespace(file);
        return tb->widget;
    }
    else if (strcmp(tag, "rdbutton") == 0) {
        RadioButton *rb = parse_radio_button(file);
        
        if (rb->is_main) {
            create_radio_button(rb, NULL);
        } else {
            create_radio_button(rb, group_info->groups->group);
        }
        
        GSList *group = gtk_radio_button_get_group(GTK_RADIO_BUTTON(rb->widget));
        group_list_insert(group_info, group);
        
        fscanf(file, "<%35[^>]>\n", attr);
        skip_whitespace(file);
        radio_button_free(rb);
        return rb->widget;
    }
    else if (strcmp(tag, "ckbutton") == 0) {
        CheckButton *cb = parse_check_button(file);
        create_check_button(cb);
        fscanf(file, "<%35[^>]>\n", attr);
        skip_whitespace(file);
        check_button_free(cb);
        return cb->widget;
    }
    else if (strcmp(tag, "image") == 0) {
        Image *img = parse_image(file);
        create_image(img);
        fscanf(file, "<%35[^>]>\n", attr);
        skip_whitespace(file);
        image_free(img);
        return img->widget;
    }
    else if (strcmp(tag, "label") == 0) {
        Label *label = parse_label(file);
        create_label(label);
        fscanf(file, "<%35[^>]>\n", attr);
        skip_whitespace(file);
        label_free(label);
        return label->widget;
    }
    else if (strcmp(tag, "grid") == 0) {
        Grid *grid = parse_grid(file);
        create_grid(grid);
        
        fscanf(file, "<%35[^ ] ", tag);
        fscanf(file, "%35[^,],%d,%d,%d,%d>\n", attr, &x, &y, &width, &height);
        skip_whitespace(file);
        
        do {
            gtk_grid_attach(GTK_GRID(grid->widget), 
                           parse_widget(file, group_info),
                           x, y, width, height);
            
            fscanf(file, "<%35[^>]>\n", temp);
            skip_whitespace(file);
            fscanf(file, "<%35[^ ] ", tag);
            
            if (strcmp(tag, "child") == 0) {
                fscanf(file, "%35[^,],%d,%d,%d,%d>\n", attr, &x, &y, &width, &height);
                skip_whitespace(file);
            }
        } while (strcmp(tag, "child") == 0);
        
        fscanf(file, ">\n");
        skip_whitespace(file);
        grid_free(grid);
        return grid->widget;
    }
    else if (strcmp(tag, "search_bar") == 0) {
        SearchBar *sb = parse_search_bar(file);
        create_search_bar(sb);
        gtk_search_bar_connect_entry(GTK_SEARCH_BAR(sb->widget),
                                     GTK_ENTRY(parse_widget(file, group_info)));
        fscanf(file, "<%35[^>]>\n", attr);
        skip_whitespace(file);
        search_bar_free(sb);
        return sb->widget;
    }
    else if (strcmp(tag, "mnbutton") == 0) {
        MenuButton *mb = parse_menu_button(file);
        create_menu_button(mb);
        gtk_menu_button_set_popup(GTK_MENU_BUTTON(mb->widget),
                                  parse_widget(file, group_info));
        fscanf(file, "<%35[^>]>\n", attr);
        skip_whitespace(file);
        menu_button_free(mb);
        return mb->widget;
    }
    else if (strcmp(tag, "scrollwin") == 0) {
        GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
        gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled),
                                       GTK_POLICY_ALWAYS,
                                       GTK_POLICY_ALWAYS);
        
        fscanf(file, ">\n");
        skip_whitespace(file);
        fscanf(file, "<%35[^ ] ", tag);
        fscanf(file, "%35[^>]>\n", attr);
        skip_whitespace(file);
        
        if (strcmp(attr, "container-add") == 0) {
            gtk_container_add(GTK_CONTAINER(scrolled), 
                             parse_widget(file, group_info));
        }
        
        fscanf(file, "%35[^>]>\n", attr);
        skip_whitespace(file);
        fscanf(file, "%35[^>]>\n", attr);
        skip_whitespace(file);
        
        return scrolled;
    }
    else if (strcmp(tag, "text") == 0) {
        GtkWidget *text = gtk_text_view_new();
        fscanf(file, ">\n");
        skip_whitespace(file);
        fscanf(file, "%35[^>]>\n", attr);
        skip_whitespace(file);
        return text;
    }
    
    return NULL;
}

/* Main application function */
void create_application_windows(void) {
    GroupList *info1 = group_list_create();
    GroupList *info2 = group_list_create();
    
    FILE *file = fopen("text1.txt", "r");
    if (!file) {
        g_print("Error opening file\n");
        exit(-1);
    }
    
    GtkWidget *win1 = parse_widget(file, info1);
    GtkWidget *win2 = parse_widget(file, info2);
    
    gtk_widget_show_all(win1);
    gtk_widget_show_all(win2);
    
    fclose(file);
    group_list_free(info1);
    group_list_free(info2);
}

int main(int argc, char *argv[]) {
    Initialisation();
    create_application_windows();
    
    
    
    
    StartApplication();
    return 0;
}