#ifndef MENU_H
#define MENU_H

#include "functions.h"

typedef struct
{
    GtkWidget* menu_btn;
    GtkArrowType direction;
} menu_button;

typedef struct MItem
{
    GtkWidget* menu_item;
    gchar* title;
    gint typetitle;
    gchar* accel;
    int cpt;
    struct MItem* but;
    struct MItem* top;
    struct MItem* rght;
} menu_item;

typedef struct
{
    GtkWidget* menu;
    GtkPackDirection direction;
    menu_item* info;
} menu;

menu_button* creer_initialiser_menu_button()
{
    menu_button* menubtn = (menu_button*)malloc(sizeof(menu_button));
    if (!menubtn)
    {
        printf("\nErreur d'allocation memoire pour menu button");
        exit(0);
    }
    menubtn->menu_btn = NULL;
    menubtn->direction = GTK_ARROW_DOWN;
    return menubtn;
}

menu_item* creer_initialiser_menu_item()
{
    menu_item* mnit = (menu_item*)malloc(sizeof(menu_item));
    if (!mnit)
    {
        printf("\nErreur d'allocation memoire pour menu item!");
        exit(0);
    }
    mnit->menu_item = NULL;
    mnit->title = NULL;
    mnit->typetitle = 0;
    mnit->cpt = 0;
    mnit->but = NULL;
    mnit->rght = NULL;
    mnit->top = NULL;
    return mnit;
}

menu* creer_initialiser_menu()
{
    menu* mn = (menu*)malloc(sizeof(menu));
    if (!mn)
    {
        printf("\nErreur d'allocation memoire pour menu!");
        exit(0);
    }
    mn->direction = GTK_PACK_DIRECTION_LTR;
    mn->info = NULL;
    mn->menu = NULL;
    return mn;
}

void make_menu_button(menu_button* menu_btn_info)
{
    if (!menu_btn_info)
    {
        printf("\nErreur : menu button n'existe pas");
        exit(0);
    }
    menu_btn_info->menu_btn = gtk_menu_button_new();
    gtk_menu_button_set_direction(GTK_MENU_BUTTON(menu_btn_info->menu_btn),
                                    menu_btn_info->direction);
}

void make_menu_bar(menu_item* menu_item_info, GtkWidget* mn_bar)
{
    if (!menu_item_info)
    {
        printf("\nErreur : menu_item n'existe pas!");
        exit(0);
    }
    if (!menu_item_info->typetitle)
        menu_item_info->menu_item = gtk_menu_item_new_with_label(
                                                            menu_item_info->title);
    else
        menu_item_info->menu_item = gtk_menu_item_new_with_mnemonic(
                                                            menu_item_info->title);
    gtk_menu_shell_append(GTK_MENU_SHELL(mn_bar), menu_item_info->menu_item);
    
    if (menu_item_info->but)
        make_menu_bar(menu_item_info->but, mn_bar);
    
    if (menu_item_info->rght)
    {
        GtkWidget* submenu = gtk_menu_new();
        gtk_menu_item_set_submenu(GTK_MENU_ITEM(menu_item_info->menu_item),
                                                submenu);
        make_menu_bar(menu_item_info->rght, submenu);
    }
}

void make_menu(menu* menu_info)
{
    if (!menu_info)
    {
        printf("\nErreur: menu n'existe pas");
        exit(0);
    }
    menu_info->menu = gtk_menu_bar_new();
    gtk_menu_bar_set_pack_direction(GTK_MENU_BAR(menu_info->menu),
                                    menu_info->direction);
    if (menu_info->info)
        make_menu_bar(menu_info->info, menu_info->menu);
}

menu_button* remplir_menu_button(FILE* f1)
{
    menu_button* mnb = creer_initialiser_menu_button();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "direction"))
        {
            if (!strcmp(p->valeur, "UP")) mnb->direction = GTK_ARROW_UP;
            else if (!strcmp(p->valeur, "LEFT")) mnb->direction = GTK_ARROW_LEFT;
            else if (!strcmp(p->valeur, "RIGHT")) mnb->direction = GTK_ARROW_RIGHT;
            else if (!strcmp(p->valeur, "NONE")) mnb->direction = GTK_ARROW_NONE;
        }
        p = p->suiv;
    }
    return mnb;
}

menu_item* remplir_menu_item(FILE* f1)
{
    char mot[30];
    int k = 1;
    menu_item* in, * p, * ne;
    obj_att* liste = NULL;
    
    fscanf(f1, "<%30[^ ] ", mot);
    liste = lire_att(f1);
    in = creer_initialiser_menu_item();
    
    while (liste)
    {
        if (!strcmp(liste->attribut, "label")) in->title = liste->valeur;
        else if (!strcmp(liste->attribut, "mnemonic"))
        {
            in->title = liste->valeur;
            in->typetitle = 1;
        }
        liste = liste->suiv;
    }
    p = in;
    
    do {
        fscanf(f1, "<%30[^ ] ", mot);
        if (!strcmp(mot, "item"))
        {
            liste = lire_att(f1);
            ne = creer_initialiser_menu_item();
            while (liste)
            {
                if (!strcmp(liste->attribut, "label")) ne->title = liste->valeur;
                else if (!strcmp(liste->attribut, "mnemonic"))
                {
                    ne->title = liste->valeur;
                    ne->typetitle = 1;
                }
                liste = liste->suiv;
            }
            if (k == 0)
            {
                p->but = ne;
                k = 1;
            }
            else
                p->rght = ne;
            ne->top = p;
            p = ne;
        }
        else if (!strcmp(mot, "/item"))
        {
            fscanf(f1, ">\n");
            epurer_blan(f1);
            while (p->cpt == 1) p = p->top;
            p->cpt = 1;
            k = 0;
        }
    } while (strcmp(mot, "/menu") != 0);
    
    fscanf(f1, ">\n");
    epurer_blan(f1);
    return in;
}

menu* remplir_menu(FILE* f1)
{
    menu* mn = creer_initialiser_menu();
    obj_att* liste = NULL;
    liste = lire_att(f1);
    if (liste && !strcmp(liste->valeur, "RTL")) mn->direction = GTK_PACK_DIRECTION_RTL;
    else if (liste && !strcmp(liste->valeur, "TTB")) mn->direction = GTK_PACK_DIRECTION_TTB;
    else if (liste && !strcmp(liste->valeur, "BTT")) mn->direction = GTK_PACK_DIRECTION_BTT;
    
    mn->info = remplir_menu_item(f1);
    return mn;
}

#endif