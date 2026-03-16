#ifndef FENETRE_H
#define FENETRE_H

#include "functions.h"

typedef struct win
{
    GtkWidget* win;
    GtkWindowType type_win;
    gchar* title;
    gboolean resize;
    gboolean modal;
    gint def_size[2];
    gint req_size[2];
    gchar* icon;
    double opacity;
    gboolean fullscreen;
    gboolean keep_below;
} window;

window* creer_initialiser_win()
{
    window* win = (window*)malloc(sizeof(window));
    if (!win)
    {
        printf("\nErreur d'allocation memoire pour la fenetre!");
        exit(0);
    }
    win->win = NULL;
    win->type_win = GTK_WINDOW_TOPLEVEL;
    win->title = "untitled";
    win->resize = TRUE;
    win->modal = FALSE;
    win->def_size[0] = 200;
    win->def_size[1] = 200;
    win->req_size[0] = -1;
    win->req_size[1] = -1;
    win->icon = NULL;
    win->opacity = 1;
    win->fullscreen = FALSE;
    win->keep_below = FALSE;
    return win;
}

void make_window(window* wn_info)
{
    if (!wn_info)
    {
        printf("\nErreur : fenetre n'existe pas!!");
        exit(0);
    }
    wn_info->win = gtk_window_new(wn_info->type_win);
    gtk_window_set_title(GTK_WINDOW(wn_info->win), wn_info->title);
    gtk_window_set_resizable(GTK_WINDOW(wn_info->win), wn_info->resize);
    
    if (wn_info->def_size[0] != -1)
        gtk_window_set_default_size(GTK_WINDOW(wn_info->win),
                                    wn_info->def_size[0], wn_info->def_size[1]);
    else if (wn_info->req_size[0] != -1)
        gtk_window_set_default_size(GTK_WINDOW(wn_info->win),
                                    wn_info->req_size[0], wn_info->req_size[1]);
    
    gtk_window_set_modal(GTK_WINDOW(wn_info->win), wn_info->modal);
    
    if (wn_info->icon)
        gtk_window_set_icon_from_file(GTK_WINDOW(wn_info->win), wn_info->icon, NULL);
    
    gtk_widget_set_opacity(GTK_WIDGET(wn_info->win), wn_info->opacity);
    
    if (wn_info->fullscreen)
        gtk_window_fullscreen(GTK_WINDOW(wn_info->win));
    
    gtk_window_set_keep_below(GTK_WINDOW(wn_info->win), wn_info->keep_below);
    g_signal_connect(wn_info->win, "destroy", G_CALLBACK(gtk_main_quit), NULL);
}

window* remplir_window(FILE* fl)
{
    int val1, val2;
    obj_att* p = NULL;
    window* wn_info = creer_initialiser_win();
    p = lire_att(fl);
    while (p)
    {
        if (!strcmp(p->attribut, "type"))
        {
            if (!strcmp(p->valeur, "POPUP")) wn_info->type_win = GTK_WINDOW_POPUP;
        }
        else if (!strcmp(p->attribut, "title")) wn_info->title = p->valeur;
        else if (!strcmp(p->attribut, "resize"))
        {
            if (!strcmp(p->valeur, "FALSE")) wn_info->resize = FALSE;
        }
        else if (!strcmp(p->attribut, "modal"))
        {
            if (!strcmp(p->valeur, "TRUE")) wn_info->modal = TRUE;
        }
        else if (!strcmp(p->attribut, "def-size"))
        {
            str_to_val1_val2(p->valeur, &val1, &val2);
            wn_info->def_size[0] = val1;
            wn_info->def_size[1] = val2;
        }
        else if (!strcmp(p->attribut, "req-size"))
        {
            str_to_val1_val2(p->valeur, &val1, &val2);
            wn_info->req_size[0] = val1;
            wn_info->req_size[1] = val2;
            wn_info->def_size[0] = -1;
            wn_info->def_size[1] = -1;
        }
        else if (!strcmp(p->attribut, "icon")) wn_info->icon = p->valeur;
        else if (!strcmp(p->attribut, "opacity")) wn_info->opacity = atof(p->valeur);
        else if (!strcmp(p->attribut, "fullscreen"))
        {
            if (!strcmp(p->valeur, "TRUE")) wn_info->fullscreen = TRUE;
        }
        else if (!strcmp(p->attribut, "keep-bellow"))
        {
            if (!strcmp(p->valeur, "TRUE")) wn_info->keep_below = TRUE;
        }
        p = p->suiv;
    }
    return wn_info;
}

#endif