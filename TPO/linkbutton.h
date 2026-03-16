#ifndef LINKBUTTON_H
#define LINKBUTTON_H

#include "functions.h"

typedef struct
{
    GtkWidget* link_btn;
    gchar* label;
    gchar* url;
    gboolean visited;
} link_button;

link_button* creer_initialiser_link_button()
{
    link_button* linbtn = (link_button*)malloc(sizeof(link_button));
    if (!linbtn)
    {
        printf("\nErreur d'allocation memoire pour link button");
        exit(0);
    }
    linbtn->link_btn = NULL;
    linbtn->label = "Link button";
    linbtn->url = NULL;
    linbtn->visited = FALSE;
    return linbtn;
}

void make_link_button(link_button* link_btn_info)
{
    if (!link_btn_info)
    {
        printf("\nErreur : link button n'existe pas!");
        exit(0);
    }
    link_btn_info->link_btn = gtk_link_button_new_with_label(link_btn_info->url,
                                                          link_btn_info->label);
    gtk_link_button_set_visited(GTK_LINK_BUTTON(link_btn_info->link_btn),
                                link_btn_info->visited);
}

link_button* remplir_link_button(FILE* f1)
{
    link_button* linkb = creer_initialiser_link_button();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "label")) linkb->label = p->valeur;
        else if (!strcmp(p->attribut, "url")) linkb->url = p->valeur;
        else if (!strcmp(p->attribut, "visited"))
        {
            if (!strcmp(p->valeur, "TRUE")) linkb->visited = TRUE;
        }
        p = p->suiv;
    }
    return linkb;
}

#endif