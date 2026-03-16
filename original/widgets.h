#ifndef WIDGETS_H
#define WIDGETS_H

#include <gtk/gtk.h>
#include <stdlib.h>
#include <string.h>

typedef struct iii
{
    info *attribut;
    info *valeur;
    struct iii *suiv;
}obj_att;

// Window macros
#define WINDOW(var, ...) \
    window* var##_info = creer_initialiser_win(); \
    obj_att* var##_attrs[] = {__VA_ARGS__, NULL}; \
    for(int i=0; var##_attrs[i] != NULL; i+=2) { \
        if(strcmp(var##_attrs[i], "title")==0) var##_info->title = var##_attrs[i+1]; \
        else if(strcmp(var##_attrs[i], "type")==0) { \
            if(strcmp(var##_attrs[i+1], "POPUP")==0) var##_info->type_win = GTK_WINDOW_POPUP; \
        } \
        else if(strcmp(var##_attrs[i], "def-size")==0) { \
            int w, h; sscanf(var##_attrs[i+1], "%d|%d", &w, &h); \
            var##_info->def_size[0] = w; var##_info->def_size[1] = h; \
        } \
        else if(strcmp(var##_attrs[i], "resize")==0) \
            var##_info->resize = (strcmp(var##_attrs[i+1], "FALSE")!=0); \
        else if(strcmp(var##_attrs[i], "modal")==0) \
            var##_info->modal = (strcmp(var##_attrs[i+1], "TRUE")==0); \
    } \
    make_window(var##_info); \
    GtkWidget* var = var##_info->win;

// Box macros
#define BOX(var, ...) \
    box* var##_info = creer_initialiser_box(); \
    obj_att* var##_attrs[] = {__VA_ARGS__, NULL}; \
    for(int i=0; var##_attrs[i] != NULL; i+=2) { \
        if(strcmp(var##_attrs[i], "orientation")==0) { \
            if(strcmp(var##_attrs[i+1], "VERTICAL")==0) var##_info->orientation = GTK_ORIENTATION_VERTICAL; \
        } \
        else if(strcmp(var##_attrs[i], "spacing")==0) var##_info->spacing = atoi(var##_attrs[i+1]); \
        else if(strcmp(var##_attrs[i], "homogeneous")==0) \
            var##_info->homogeneous = (strcmp(var##_attrs[i+1], "TRUE")==0); \
    } \
    make_box(var##_info); \
    GtkWidget* var = var##_info->box;

// Button macros
#define BUTTON(var, ...) \
    button* var##_info = creer_initialiser_button(); \
    obj_att* var##_attrs[] = {__VA_ARGS__, NULL}; \
    for(int i=0; var##_attrs[i] != NULL; i+=2) { \
        if(strcmp(var##_attrs[i], "label")==0) { \
            var##_info->title = var##_attrs[i+1]; \
            var##_info->typetitle = 0; \
        } \
        else if(strcmp(var##_attrs[i], "mnemonic")==0) { \
            var##_info->title = var##_attrs[i+1]; \
            var##_info->typetitle = 1; \
        } \
        else if(strcmp(var##_attrs[i], "icon-name")==0) { \
            var##_info->title = var##_attrs[i+1]; \
            var##_info->typetitle = 2; \
        } \
    } \
    make_button(var##_info); \
    GtkWidget* var = var##_info->button;

// Entry macros
#define ENTRY(var, ...) \
    entry* var##_info = crrer_initialser_entry(); \
    obj_att* var##_attrs[] = {__VA_ARGS__, NULL}; \
    for(int i=0; var##_attrs[i] != NULL; i+=2) { \
        if(strcmp(var##_attrs[i], "text")==0) var##_info->text = var##_attrs[i+1]; \
        else if(strcmp(var##_attrs[i], "placeholder")==0) var##_info->placeholder = var##_attrs[i+1]; \
        else if(strcmp(var##_attrs[i], "max")==0) var##_info->max_entry = atoi(var##_attrs[i+1]); \
        else if(strcmp(var##_attrs[i], "visibility")==0) \
            var##_info->visibilty = (strcmp(var##_attrs[i+1], "FALSE")!=0); \
    } \
    make_entry(var##_info); \
    GtkWidget* var = var##_info->entry;

// Label macros
#define LABEL(var, ...) \
    label* var##_info = crer_initialiser_label(); \
    obj_att* var##_attrs[] = {__VA_ARGS__, NULL}; \
    for(int i=0; var##_attrs[i] != NULL; i+=2) { \
        if(strcmp(var##_attrs[i], "text")==0) { \
            var##_info->text = var##_attrs[i+1]; \
            var##_info->typetext = 0; \
        } \
        else if(strcmp(var##_attrs[i], "mnemonic")==0) { \
            var##_info->text = var##_attrs[i+1]; \
            var##_info->typetext = 1; \
        } \
        else if(strcmp(var##_attrs[i], "markup")==0) var##_info->markup_text = var##_attrs[i+1]; \
    } \
    make_label(var##_info); \
    GtkWidget* var = var##_info->label;

// Check button macros
#define CHECK_BUTTON(var, ...) \
    check_button* var##_info = creer_initialiser_check_button(); \
    obj_att* var##_attrs[] = {__VA_ARGS__, NULL}; \
    for(int i=0; var##_attrs[i] != NULL; i+=2) { \
        if(strcmp(var##_attrs[i], "label")==0) { \
            var##_info->title = var##_attrs[i+1]; \
            var##_info->typetitle = 0; \
        } \
        else if(strcmp(var##_attrs[i], "mnemonic")==0) { \
            var##_info->title = var##_attrs[i+1]; \
            var##_info->typetitle = 1; \
        } \
        else if(strcmp(var##_attrs[i], "mode")==0) \
            var##_info->mode = (strcmp(var##_attrs[i+1], "FALSE")!=0); \
    } \
    make_check_button(var##_info); \
    GtkWidget* var = var##_info->checkbtn;

// Radio button macros
#define RADIO_BUTTON(var, group, ...) \
    radio_button* var##_info = creer_initialiser_radio_button(); \
    obj_att* var##_attrs[] = {__VA_ARGS__, NULL}; \
    for(int i=0; var##_attrs[i] != NULL; i+=2) { \
        if(strcmp(var##_attrs[i], "label")==0) { \
            var##_info->label = var##_attrs[i+1]; \
            var##_info->typelabel = 0; \
        } \
        else if(strcmp(var##_attrs[i], "mnemonic")==0) { \
            var##_info->label = var##_attrs[i+1]; \
            var##_info->typelabel = 1; \
        } \
    } \
    make_radio_button(var##_info, group); \
    GtkWidget* var = var##_info->radio_btn;

// Image macros
#define IMAGE(var, ...) \
    image* var##_info = creer_initialiser_image(); \
    obj_att* var##_attrs[] = {__VA_ARGS__, NULL}; \
    for(int i=0; var##_attrs[i] != NULL; i+=2) { \
        if(strcmp(var##_attrs[i], "file")==0) { \
            var##_info->img_name = var##_attrs[i+1]; \
            var##_info->type_img = 0; \
        } \
        else if(strcmp(var##_attrs[i], "icon")==0) { \
            var##_info->img_name = var##_attrs[i+1]; \
            var##_info->type_img = 2; \
        } \
        else if(strcmp(var##_attrs[i], "pixel")==0) var##_info->pixel_size = atoi(var##_attrs[i+1]); \
    } \
    make_image(var##_info); \
    GtkWidget* var = var##_info->image;

// Grid macros
#define GRID(var, ...) \
    grid* var##_info = creer_initialiser_grid(); \
    obj_att* var##_attrs[] = {__VA_ARGS__, NULL}; \
    for(int i=0; var##_attrs[i] != NULL; i+=2) { \
        if(strcmp(var##_attrs[i], "rowspacing")==0) var##_info->rowspacing = atoi(var##_attrs[i+1]); \
        else if(strcmp(var##_attrs[i], "columnspacing")==0) var##_info->columnspacing = atoi(var##_attrs[i+1]); \
    } \
    make_grid(var##_info); \
    GtkWidget* var = var##_info->grid;

// Utility macros
#define ADD(container, widget) gtk_container_add(GTK_CONTAINER(container), widget)
#define SHOW(widget) gtk_widget_show(widget)
#define SHOW_ALL(widget) gtk_widget_show_all(widget)
#define CLICK(button, callback) g_signal_connect(button, "clicked", G_CALLBACK(callback), NULL)
#define CLICK_DESTROY(button, window) g_signal_connect_swapped(button, "clicked", G_CALLBACK(gtk_widget_destroy), window)

// Application macros
#define APPLICATION(var, id, activate_cb) \
    GtkApplication* var = gtk_application_new(id, 0); \
    g_signal_connect(var, "activate", G_CALLBACK(activate_cb), NULL);

#define app_run(app, argc, argv) \
    ({ int status = g_application_run(G_APPLICATION(app), argc, argv); \
       g_object_unref(app); \
       status; })

// Include all your original header files with the structures and functions
#include "fenetre.h"
#include "box.h"
#include "button.h"
#include "entryr.h"
#include "label.h"
#include "checkbutton.h"
#include "radiobutton.h"
#include "image.h"
#include "grid.h"
#include "functions.h"

#endif