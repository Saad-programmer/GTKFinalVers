#ifndef TOOLBAR_H
#define TOOLBAR_H

#include "functions.h"

typedef struct tli
{
    GtkToolItem* item;
    gchar* label;
    gboolean underline;
    gchar* icon_name;
    gchar *tooltip_markup;
    gchar *tooltip_text;
    struct tli* suiv;
} tool_item;

typedef struct
{
    GtkWidget* toolbar;
    gboolean show_arrow;
    GtkIconSize icon_size;
    GtkToolbarStyle toolbar_style;
    tool_item* info;
} tool_bar;

tool_item* creer_initialiser_tool_item()
{
    tool_item* ne = (tool_item*)malloc(sizeof(tool_item));
    if (!ne)
    {
        printf("\nErreur d'allocation memoire pour tool item");
        exit(0);
    }
    ne->item = NULL;
    ne->label = NULL;
    ne->icon_name = NULL;
    ne->tooltip_markup = NULL;
    ne->tooltip_text = NULL;
    ne->underline = FALSE;
    ne->suiv = NULL;
    return ne;
}

tool_bar* creer_initialiser_tool_bar()
{
    tool_bar* tlb = (tool_bar*)malloc(sizeof(tool_bar));
    if (!tlb)
    {
        printf("\nErreur d'allocation memoire pour toolbar!");
        exit(0);
    }
    tlb->toolbar = NULL;
    tlb->show_arrow = TRUE;
    tlb->icon_size = GTK_ICON_SIZE_MENU;
    tlb->toolbar_style = GTK_TOOLBAR_TEXT;
    tlb->info = NULL;
    return tlb;
}

void make_tool_bar(tool_bar* tlb)
{
    if (!tlb)
    {
        printf("\nErreur: toolbar n'existe pas");
        exit(0);
    }
    tlb->toolbar = gtk_toolbar_new();
    gtk_toolbar_set_show_arrow(GTK_TOOLBAR(tlb->toolbar), tlb->show_arrow);
    gtk_toolbar_set_icon_size(GTK_TOOLBAR(tlb->toolbar), tlb->icon_size);
    gtk_toolbar_set_style(GTK_TOOLBAR(tlb->toolbar), tlb->toolbar_style);
    
    tool_item* p = tlb->info;
    while (p)
    {
        if (p->label && strcmp(p->label, "separator") == 0)
            p->item = gtk_separator_tool_item_new();
        else
        {
            p->item = gtk_tool_button_new(NULL, NULL);
            gtk_tool_button_set_use_underline(GTK_TOOL_BUTTON(p->item), p->underline);
            if (p->label)
                gtk_tool_button_set_label(GTK_TOOL_BUTTON(p->item), p->label);
            if (p->icon_name)
                gtk_tool_button_set_icon_name(GTK_TOOL_BUTTON(p->item), p->icon_name);
        }
        
        if (p->tooltip_markup)
            gtk_tool_item_set_tooltip_markup(p->item, p->tooltip_markup);
        else if (p->tooltip_text)
            gtk_tool_item_set_tooltip_text(p->item, p->tooltip_text);
        
        gtk_toolbar_insert(GTK_TOOLBAR(tlb->toolbar), p->item, -1);
        p = p->suiv;
    }
}

tool_item* remplir_tool_item(FILE* f1)
{
    tool_item* toit = creer_initialiser_tool_item();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "label")) toit->label = p->valeur;
        else if (!strcmp(p->attribut, "icon-name")) toit->icon_name = p->valeur;
        else if (!strcmp(p->attribut, "tooltip-markup")) toit->tooltip_markup = p->valeur;
        else if (!strcmp(p->attribut, "tooltip-text")) toit->tooltip_text = p->valeur;
        p = p->suiv;
    }
    return toit;
}

tool_item* remplir_tool_item_liste(FILE* f1)
{
    char mot[30];
    tool_item* liste = NULL;
    tool_item* ne = NULL;
    
    fscanf(f1, "<%30[^ ] ", mot);
    liste = remplir_tool_item(f1);
    fscanf(f1, "<%30[^>]>\n", mot);
    epurer_blan(f1);
    fscanf(f1, "<%30[^ ] ", mot);
    
    while (strcmp(mot, "/toolbar") != 0)
    {
        ne = remplir_tool_item(f1);
        ne->suiv = liste;
        liste = ne;
        fscanf(f1, "<%30[^>]>\n", mot);
        epurer_blan(f1);
        fscanf(f1, "<%30[^ ] ", mot);
    }
    fscanf(f1, ">\n");
    epurer_blan(f1);
    return liste;
}

tool_bar* remplir_tool_bar(FILE* f1)
{
    tool_bar* tlbar = creer_initialiser_tool_bar();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "show-arrow"))
        {
            if (!strcmp(p->valeur, "FALSE")) tlbar->show_arrow = FALSE;
        }
        else if (!strcmp(p->attribut, "icon-size"))
        {
            if (!strcmp(p->valeur, "INVALID")) tlbar->icon_size = GTK_ICON_SIZE_INVALID;
            else if (!strcmp(p->valeur, "SMALL_TOOLBAR")) tlbar->icon_size = GTK_ICON_SIZE_SMALL_TOOLBAR;
            else if (!strcmp(p->valeur, "LARGE_TOOLBAR")) tlbar->icon_size = GTK_ICON_SIZE_LARGE_TOOLBAR;
            else if (!strcmp(p->valeur, "BUTTON")) tlbar->icon_size = GTK_ICON_SIZE_BUTTON;
            else if (!strcmp(p->valeur, "DND")) tlbar->icon_size = GTK_ICON_SIZE_DND;
            else if (!strcmp(p->valeur, "DIALOG")) tlbar->icon_size = GTK_ICON_SIZE_DIALOG;
        }
        else if (!strcmp(p->attribut, "style"))
        {
            if (!strcmp(p->valeur, "ICONS")) tlbar->toolbar_style = GTK_TOOLBAR_ICONS;
            else if (!strcmp(p->valeur, "BOTH")) tlbar->toolbar_style = GTK_TOOLBAR_BOTH;
            else if (!strcmp(p->valeur, "BOTH_HORIZ")) tlbar->toolbar_style = GTK_TOOLBAR_BOTH_HORIZ;
        }
        p = p->suiv;
    }
    tlbar->info = remplir_tool_item_liste(f1);
    return tlbar;
}

#endif