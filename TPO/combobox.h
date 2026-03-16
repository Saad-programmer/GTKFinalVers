#ifndef COMBOBOX_H
#define COMBOBOX_H

#include "functions.h"

typedef struct cmb
{
    gchar* text;
    struct cmb* suiv;
} combo_box_text;

typedef struct
{
    GtkWidget* combobox;
    combo_box_text* info;
} combo_box;

combo_box_text* creer_initialiser_combo_box_text()
{
    combo_box_text* ne = (combo_box_text*)malloc(sizeof(combo_box_text));
    if (!ne)
    {
        printf("\nErreur d'allocation memoire pour combo box text");
        exit(0);
    }
    ne->text = NULL;
    ne->suiv = NULL;
    return ne;
}

combo_box* creer_initialiser_combo_box()
{
    combo_box* cb = (combo_box*)malloc(sizeof(combo_box));
    if (!cb)
    {
        printf("\nErreur d'allocation memoire pour combo box");
        exit(0);
    }
    cb->combobox = NULL;
    cb->info = NULL;
    return cb;
}

void make_combo_box_text(combo_box* cb)
{
    if (!cb)
    {
        printf("\nErreur: combo box n'existe pas");
        exit(0);
    }
    cb->combobox = gtk_combo_box_text_new();
    combo_box_text* ptr = cb->info;
    while (ptr)
    {
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(cb->combobox),
                                        ptr->text);
        ptr = ptr->suiv;
    }
}

combo_box_text* remplir_com_liste(FILE* f1)
{
    char mot[30];
    char text[30];
    combo_box_text* liste = NULL;
    combo_box_text* ne = NULL;
    
    fscanf(f1, "<%35[^>]>", mot);
    fscanf(f1, "%35[^<]<", text);
    fscanf(f1, "%35[^>]>\n", mot);
    fscanf(f1, "<%35[^ ] ", mot);
    
    liste = creer_initialiser_combo_box_text();
    liste->text = strdup(text);
    
    while (strcmp(mot, "/combotext") != 0)
    {
        fgetc(f1);
        fscanf(f1, "%35[^<]<", text);
        ne = creer_initialiser_combo_box_text();
        ne->text = strdup(text);
        ne->suiv = liste;
        liste = ne;
        fscanf(f1, "%35[^>]>\n", mot);
        fscanf(f1, "<%35[^ ] ", mot);
    }
    return liste;
}

#endif