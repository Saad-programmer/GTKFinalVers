#ifndef SEARCHBAR_H
#define SEARCHBAR_H

#include "functions.h"

typedef struct
{
    GtkWidget* search_bar;
    gboolean search_mode;
    gboolean show_close_button;
} search_bar;

search_bar* creer_initialiser_search_bar()
{
    search_bar* srchb = (search_bar*)malloc(sizeof(search_bar));
    if (!srchb)
    {
        printf("\nErreur d'allocation memoire pour search bar");
        exit(0);
    }
    srchb->search_bar = NULL;
    srchb->search_mode = TRUE;
    srchb->show_close_button = TRUE;
    return srchb;
}

void make_search_bar(search_bar* srbar_info)
{
    if (!srbar_info)
    {
        printf("\nErreur : search bar n'existe pas");
        exit(0);
    }
    srbar_info->search_bar = gtk_search_bar_new();
    gtk_search_bar_set_search_mode(GTK_SEARCH_BAR(srbar_info->search_bar),
                                    srbar_info->search_mode);
    gtk_search_bar_set_show_close_button(GTK_SEARCH_BAR(srbar_info->search_bar),
                                    srbar_info->show_close_button);
}

search_bar* remplir_search_bar(FILE* f1)
{
    search_bar* srb = creer_initialiser_search_bar();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "mode"))
        {
            if (!strcmp(p->valeur, "FALSE")) srb->search_mode = FALSE;
        }
        else if (!strcmp(p->attribut, "close-btn"))
        {
            if (!strcmp(p->valeur, "FALSE")) srb->show_close_button = FALSE;
        }
        p = p->suiv;
    }
    return srb;
}

#endif