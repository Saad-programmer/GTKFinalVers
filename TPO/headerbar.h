#ifndef HEADERBAR_H
#define HEADERBAR_H

#include "functions.h"

typedef struct
{
    GtkWidget* header_bar;
    gchar* title;
    gchar* sub_title;
    gboolean close_button_show;
    gchar* decoration_layout;
} header_bar;

header_bar* creer_initialiser_header_bar()
{
    header_bar* hbar = (header_bar*)malloc(sizeof(header_bar));
    if (!hbar)
    {
        printf("\nErreur d'allocation memoire pour l'entete!");
        exit(0);
    }
    hbar->header_bar = NULL;
    hbar->title = "Untitled";
    hbar->sub_title = "Untitled";
    hbar->close_button_show = TRUE;
    hbar->decoration_layout = "menu:minimize,maximize,close";
    return hbar;
}

void make_headerbar(header_bar* hbar_info)
{
    if (!hbar_info)
    {
        printf("\nErreur : headerbar n'existe pas!");
        exit(0);
    }
    hbar_info->header_bar = gtk_header_bar_new();
    gtk_header_bar_set_title(GTK_HEADER_BAR(hbar_info->header_bar),
                             hbar_info->title);
    gtk_header_bar_set_subtitle(GTK_HEADER_BAR(hbar_info->header_bar),
                                hbar_info->sub_title);
    gtk_header_bar_set_show_close_button(GTK_HEADER_BAR(hbar_info->header_bar),
                                         hbar_info->close_button_show);
    gtk_header_bar_set_decoration_layout(GTK_HEADER_BAR(hbar_info->header_bar),
                                         hbar_info->decoration_layout);
}

header_bar* remplir_header_bar(FILE* f1)
{
    header_bar* hdd = creer_initialiser_header_bar();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "title")) hdd->title = p->valeur;
        else if (!strcmp(p->attribut, "subtitle")) hdd->sub_title = p->valeur;
        else if (!strcmp(p->attribut, "close-btn"))
        {
            if (!strcmp(p->valeur, "FALSE")) hdd->close_button_show = FALSE;
        }
        else if (!strcmp(p->attribut, "decoration-layout"))
            hdd->decoration_layout = p->valeur;
        p = p->suiv;
    }
    return hdd;
}

#endif