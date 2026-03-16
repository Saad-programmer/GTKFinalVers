#include "widget_factory.h"
#include <string.h>

#include "utils.h"  /* Add this include for signal handlers */
#include "globals.h"



/* Create window widget */
void create_window(Window *win_info) {
    GtkWidget *window = gtk_window_new(win_info->type);
    
    if (win_info->title->id != -1)
        gtk_window_set_title(GTK_WINDOW(window), win_info->title->value);
    
    gtk_window_set_resizable(GTK_WINDOW(window), win_info->resizable);
    gtk_window_set_modal(GTK_WINDOW(window), win_info->modal);
    
    if (win_info->default_size[0] != -1) {
        gtk_window_set_default_size(GTK_WINDOW(window),
                                   win_info->default_size[0],
                                   win_info->default_size[1]);
    }
    
    if (win_info->request_size[0] != -1) {
        gtk_widget_set_size_request(window,
                                   win_info->request_size[0],
                                   win_info->request_size[1]);
    }
    
    if (win_info->icon->id != -1) {
        GError *error = NULL;
        gtk_window_set_icon_from_file(GTK_WINDOW(window), 
                                     win_info->icon->value, &error);
        if (error) {
            g_print("Error loading icon: %s\n", error->message);
            g_error_free(error);
        }
    }
    
    if (win_info->opacity >= 0 && win_info->opacity <= 1)
        gtk_widget_set_opacity(window, win_info->opacity);
    
    if (win_info->fullscreen)
        gtk_window_fullscreen(GTK_WINDOW(window));
    
    if (win_info->background->id != -1) {
        GtkStyleContext *context = gtk_widget_get_style_context(window);
        GtkCssProvider *provider = gtk_css_provider_new();
        gtk_css_provider_load_from_data(provider, 
                                        win_info->background->value, 
                                        -1, NULL);
        gtk_style_context_add_provider(context, 
                                       GTK_STYLE_PROVIDER(provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        g_object_unref(provider);
    }
    
    gtk_window_set_keep_below(GTK_WINDOW(window), win_info->keep_below);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    
    win_info->widget = window;
}

/* Create header bar widget */
void create_header_bar(HeaderBar *hb_info) {
    GtkWidget *hb = gtk_header_bar_new();
    
    if (hb_info->title->id != -1)
        gtk_header_bar_set_title(GTK_HEADER_BAR(hb), hb_info->title->value);
    
    if (hb_info->subtitle->id != -1)
        gtk_header_bar_set_subtitle(GTK_HEADER_BAR(hb), hb_info->subtitle->value);
    
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(hb), 
                                        hb_info->show_close_button);
    
    if (hb_info->decoration_layout->id != -1)
        gtk_header_bar_set_decoration_layout(GTK_HEADER_BAR(hb), 
                                            hb_info->decoration_layout->value);
    
    hb_info->widget = hb;
}

/* Create button widget */
void create_button(Button *btn_info) {
    GtkWidget *btn = NULL;
    
    if (btn_info->label->id != -1) {
        btn = gtk_button_new_with_label(btn_info->label->value);
    }
    else if (btn_info->mnemonic->id != -1) {
        btn = gtk_button_new_with_mnemonic(btn_info->mnemonic->value);
    }
    else if (btn_info->icon_name->id != -1) {
        btn = gtk_button_new_from_icon_name(btn_info->icon_name->value,
                                           btn_info->icon_size);
    } else {
        btn = gtk_button_new();
    }
    
    if (btn_info->background->id != -1) {
        GtkStyleContext *context = gtk_widget_get_style_context(btn);
        GtkCssProvider *provider = gtk_css_provider_new();
        gtk_css_provider_load_from_data(provider, 
                                        btn_info->background->value, 
                                        -1, NULL);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        g_object_unref(provider);
    }
    
    if (btn_info->signal->id != -1) {
        if (strcmp(btn_info->signal->value, "func") == 0)
            g_signal_connect(btn, "clicked", G_CALLBACK(on_button_clicked), NULL);
        else if (strcmp(btn_info->signal->value, "destroy") == 0)
            g_signal_connect(btn, "clicked", G_CALLBACK(gtk_main_quit), NULL);
        else if (strcmp(btn_info->signal->value, "affi") == 0)
            g_signal_connect(btn, "clicked", G_CALLBACK(on_button_hide), 
                           global_image2);
    }
    
    gtk_button_set_relief(GTK_BUTTON(btn), btn_info->relief);
    gtk_button_set_use_underline(GTK_BUTTON(btn), btn_info->use_underline);
    gtk_button_set_image_position(GTK_BUTTON(btn), btn_info->image_position);
    
    btn_info->widget = btn;
}

/* Create label widget */
void create_label(Label *label_info) {
    GtkWidget *label = NULL;
    
    if (label_info->text->id != -1) {
        label = gtk_label_new(label_info->text->value);
    }
    else if (label_info->mnemonic->id != -1) {
        label = gtk_label_new_with_mnemonic(label_info->mnemonic->value);
    } else {
        label = gtk_label_new("");
    }
    
    if (label_info->markup->id != -1)
        gtk_label_set_markup(GTK_LABEL(label), label_info->markup->value);
    
    if (label_info->markup_mnemonic->id != -1)
        gtk_label_set_markup_with_mnemonic(GTK_LABEL(label), 
                                          label_info->markup_mnemonic->value);
    
    if (label_info->pattern->id != -1)
        gtk_label_set_pattern(GTK_LABEL(label), label_info->pattern->value);
    
    gtk_label_set_justify(GTK_LABEL(label), label_info->justify);
    gtk_label_set_xalign(GTK_LABEL(label), (gfloat)label_info->xalign);
    gtk_label_set_yalign(GTK_LABEL(label), (gfloat)label_info->yalign);
    gtk_label_set_ellipsize(GTK_LABEL(label), label_info->ellipsize);
    gtk_label_set_selectable(GTK_LABEL(label), label_info->selectable);
    
    label_info->widget = label;
}

/* Create image widget */
void create_image(Image *img_info) {
    GdkPixbufAnimation *anim;
    GdkPixbuf *pixbuf;
    GdkPixbuf *scaled;
    
    if (img_info->filename->id != -1) {
        if (img_info->request_size[0] != -1 && img_info->request_size[1] != -1) {
            pixbuf = gdk_pixbuf_new_from_file(img_info->filename->value, NULL);
            if (pixbuf) {
                scaled = gdk_pixbuf_scale_simple(pixbuf,
                                                 img_info->request_size[0],
                                                 img_info->request_size[1],
                                                 GDK_INTERP_BILINEAR);
                global_image1 = gtk_image_new_from_pixbuf(scaled);
                g_object_unref(pixbuf);
                g_object_unref(scaled);
            }
        } else {
            global_image1 = gtk_image_new_from_file(img_info->filename->value);
        }
    }
    else if (img_info->animation_file->id != -1) {
        anim = gdk_pixbuf_animation_new_from_file(img_info->animation_file->value,
                                                  NULL);
        if (anim) {
            global_image1 = gtk_image_new_from_animation(anim);
            g_object_unref(anim);
        }
    }
    else if (img_info->icon_name->id != -1) {
        global_image1 = gtk_image_new_from_icon_name(img_info->icon_name->value,
                                                     img_info->icon_size);
    }
    
    if (global_image1 && img_info->pixel_size > 0)
        gtk_image_set_pixel_size(GTK_IMAGE(global_image1), img_info->pixel_size);
    
    if (img_info->signal->id != -1)
        global_image2 = global_image1;
    
    img_info->widget = global_image1;
}

/* Create radio button widget */
void create_radio_button(RadioButton *rb_info, GSList *group) {
    GtkWidget *rb = NULL;
    
    if (rb_info->label->id != -1) {
        rb = gtk_radio_button_new_with_label(group, rb_info->label->value);
    }
    else if (rb_info->mnemonic->id != -1) {
        rb = gtk_radio_button_new_with_mnemonic(group, rb_info->mnemonic->value);
    } else {
        rb = gtk_radio_button_new(group);
    }
    
    gtk_toggle_button_set_mode(GTK_TOGGLE_BUTTON(rb), rb_info->mode);
    
    rb_info->widget = rb;
}

/* Create check button widget */
void create_check_button(CheckButton *cb_info) {
    GtkWidget *cb = NULL;
    
    if (cb_info->label->id != -1) {
        cb = gtk_check_button_new_with_label(cb_info->label->value);
    }
    else if (cb_info->mnemonic->id != -1) {
        cb = gtk_check_button_new_with_mnemonic(cb_info->mnemonic->value);
    } else {
        cb = gtk_check_button_new();
    }
    
    gtk_toggle_button_set_mode(GTK_TOGGLE_BUTTON(cb), cb_info->mode);
    
    cb_info->widget = cb;
}

/* Create toggle button widget */
void create_toggle_button(ToggleButton *tb_info) {
    GtkWidget *tb = NULL;
    
    if (tb_info->label->id != -1) {
        tb = gtk_toggle_button_new_with_label(tb_info->label->value);
    }
    else if (tb_info->mnemonic->id != -1) {
        tb = gtk_toggle_button_new_with_mnemonic(tb_info->mnemonic->value);
    } else {
        tb = gtk_toggle_button_new();
    }
    
    gtk_toggle_button_set_mode(GTK_TOGGLE_BUTTON(tb), tb_info->mode);
    gtk_toggle_button_set_inconsistent(GTK_TOGGLE_BUTTON(tb), tb_info->inconsistent);
    
    tb_info->widget = tb;
}

/* Create link button widget */
void create_link_button(LinkButton *lb_info) {
    GtkWidget *lb = NULL;
    
    if (lb_info->url->id != -1) {
        if (lb_info->label->id != -1) {
            lb = gtk_link_button_new_with_label(lb_info->url->value, 
                                                lb_info->label->value);
        } else {
            lb = gtk_link_button_new(lb_info->url->value);
        }
    } else {
        lb = gtk_link_button_new("https://www.example.com");
    }
    
    gtk_link_button_set_visited(GTK_LINK_BUTTON(lb), lb_info->visited);
    
    lb_info->widget = lb;
}

/* Create menu button widget */
void create_menu_button(MenuButton *mb_info) {
    GtkWidget *mb = gtk_menu_button_new();
    gtk_menu_button_set_direction(GTK_MENU_BUTTON(mb), mb_info->direction);
    mb_info->widget = mb;
}

/* Create menu bar from menu items */
GtkWidget* create_menu_bar(MenuItem *items, GtkWidget *menu_bar) {
    GtkWidget *item = NULL;
    
    if (!items) return menu_bar;
    
    if (items->icon->id != -1 || items->shortcut->id != -1) {
        item = gtk_menu_item_new();
        GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 15);
        
        if (items->icon->id != -1) {
            GtkWidget *icon = gtk_image_new_from_icon_name(items->icon->value,
                                                          GTK_ICON_SIZE_MENU);
            gtk_box_pack_start(GTK_BOX(box), icon, FALSE, FALSE, 0);
        }
        
        GtkWidget *label = NULL;
        if (items->label->id != -1)
            label = gtk_label_new(items->label->value);
        else if (items->mnemonic->id != -1)
            label = gtk_label_new_with_mnemonic(items->mnemonic->value);
        
        if (label)
            gtk_box_pack_start(GTK_BOX(box), label, FALSE, FALSE, 0);
        
        if (items->shortcut->id != -1) {
            GtkWidget *shortcut = gtk_label_new(items->shortcut->value);
            gtk_box_pack_start(GTK_BOX(box), shortcut, FALSE, FALSE, 0);
        }
        
        gtk_container_add(GTK_CONTAINER(item), box);
    } else {
        if (items->label->id != -1)
            item = gtk_menu_item_new_with_label(items->label->value);
        else if (items->mnemonic->id != -1)
            item = gtk_menu_item_new_with_mnemonic(items->mnemonic->value);
        else
            item = gtk_menu_item_new();
    }
    
    gtk_menu_shell_append(GTK_MENU_SHELL(menu_bar), item);
    
    if (items->submenu)
        create_menu_bar(items->submenu, menu_bar);
    
    if (items->next) {
        GtkWidget *submenu = gtk_menu_new();
        gtk_menu_item_set_submenu(GTK_MENU_ITEM(item), submenu);
        create_menu_bar(items->next, submenu);
    }
    
    return menu_bar;
}

/* Create menu widget */
void create_menu(Menu *menu_info) {
    GtkWidget *menu_bar = gtk_menu_bar_new();
    gtk_menu_bar_set_pack_direction(GTK_MENU_BAR(menu_bar), menu_info->direction);
    menu_bar = create_menu_bar(menu_info->items, menu_bar);
    menu_info->widget = menu_bar;
}

/* Create toolbar widget */
void create_toolbar(Toolbar *tb_info) {
    GtkWidget *toolbar = gtk_toolbar_new();
    GtkToolItem *tool_item;
    
    gtk_toolbar_set_show_arrow(GTK_TOOLBAR(toolbar), tb_info->show_arrow);
    gtk_toolbar_set_icon_size(GTK_TOOLBAR(toolbar), tb_info->icon_size);
    gtk_toolbar_set_style(GTK_TOOLBAR(toolbar), tb_info->style);
    
    ToolItem *current = tb_info->items;
    while (current) {
        if (current->label->id != -1 && 
            strcmp(current->label->value, "separator") == 0) {
            tool_item = gtk_separator_tool_item_new();
        } else {
            tool_item = gtk_tool_button_new(NULL, NULL);
            gtk_tool_button_set_use_underline(GTK_TOOL_BUTTON(tool_item), 
                                              current->use_underline);
            
            if (current->label->id != -1)
                gtk_tool_button_set_label(GTK_TOOL_BUTTON(tool_item), 
                                         current->label->value);
            
            if (current->icon_name->id != -1)
                gtk_tool_button_set_icon_name(GTK_TOOL_BUTTON(tool_item), 
                                             current->icon_name->value);
        }
        
        if (current->tooltip_markup->id != -1)
            gtk_tool_item_set_tooltip_markup(tool_item, 
                                            current->tooltip_markup->value);
        else if (current->tooltip_text->id != -1)
            gtk_tool_item_set_tooltip_text(tool_item, current->tooltip_text->value);
        
        gtk_toolbar_insert(GTK_TOOLBAR(toolbar), tool_item, -1);
        current = current->next;
    }
    
    tb_info->widget = toolbar;
}

/* Create combo box widget */
GtkWidget* create_combo_box(ComboBox *combo_info) {
    GtkWidget *combo = gtk_combo_box_text_new();
    ComboBox *current = combo_info;
    
    while (current) {
        if (current->text->id != -1) {
            gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), 
                                           current->text->value);
        }
        
        if (current->visible->id != -1) {
            gtk_combo_box_set_active_id(GTK_COMBO_BOX(combo), current->text->value);
            gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);
        }
        
        current = current->next;
    }
    
    return combo;
}

/* Create entry widget */
void create_entry(Entry *entry_info) {
    GtkWidget *entry = gtk_entry_new();
    
    if (entry_info->text->id != -1)
        gtk_entry_set_text(GTK_ENTRY(entry), entry_info->text->value);
    
    gtk_entry_set_visibility(GTK_ENTRY(entry), entry_info->visible);
    gtk_entry_set_max_length(GTK_ENTRY(entry), entry_info->max_length);
    gtk_entry_set_has_frame(GTK_ENTRY(entry), entry_info->has_frame);
    gtk_entry_set_alignment(GTK_ENTRY(entry), entry_info->alignment);
    
    if (entry_info->placeholder->id != -1)
        gtk_entry_set_placeholder_text(GTK_ENTRY(entry), 
                                       entry_info->placeholder->value);
    
    gtk_entry_set_overwrite_mode(GTK_ENTRY(entry), entry_info->overwrite_mode);
    
    if (entry_info->icon_name->id != -1) {
        gtk_entry_set_icon_from_icon_name(GTK_ENTRY(entry),
                                          entry_info->icon_position,
                                          entry_info->icon_name->value);
    }
    
    if (entry_info->icon_tooltip->id != -1) {
        gtk_entry_set_icon_tooltip_text(GTK_ENTRY(entry),
                                        entry_info->icon_position,
                                        entry_info->icon_tooltip->value);
    }
    
    gtk_entry_set_input_purpose(GTK_ENTRY(entry), entry_info->purpose);
    gtk_entry_set_input_hints(GTK_ENTRY(entry), entry_info->hints);
    
    entry_info->widget = entry;
}

/* Create search bar widget */
void create_search_bar(SearchBar *sb_info) {
    GtkWidget *sb = gtk_search_bar_new();
    gtk_search_bar_set_search_mode(GTK_SEARCH_BAR(sb), sb_info->search_mode);
    gtk_search_bar_set_show_close_button(GTK_SEARCH_BAR(sb), 
                                        sb_info->show_close_button);
    sb_info->widget = sb;
}

/* Create box widget */
void create_box(Box *box_info) {
    GtkWidget *box = gtk_box_new(box_info->orientation, box_info->spacing);
    gtk_box_set_baseline_position(GTK_BOX(box), box_info->baseline);
    gtk_box_set_homogeneous(GTK_BOX(box), box_info->homogeneous);
    
    if (box_info->border->id != -1) {
        GtkStyleContext *context = gtk_widget_get_style_context(box);
        GtkCssProvider *provider = gtk_css_provider_new();
        gtk_css_provider_load_from_data(provider, 
                                        box_info->border->value, 
                                        -1, NULL);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        g_object_unref(provider);
    }
    
    box_info->widget = box;
}

/* Create grid widget */
void create_grid(Grid *grid_info) {
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), grid_info->row_spacing);
    gtk_grid_set_column_spacing(GTK_GRID(grid), grid_info->column_spacing);
    gtk_grid_set_baseline_row(GTK_GRID(grid), grid_info->baseline_row);
    grid_info->widget = grid;
}