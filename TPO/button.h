#ifndef BUTTON_H
#define BUTTON_H

#include "functions.h"

typedef struct
{
    GtkWidget* button;
    gchar* title;
    gint typetitle;
    GtkIconSize icon_siz;
    GtkReliefStyle relief_type;
    gboolean use_underline;
    GtkPositionType image_position;
} button;

button* creer_initialiser_button()
{
    button* btn = (button*)malloc(sizeof(button));
    if (!btn)
    {
        printf("\nErreur d'allocation memoire de button !");
        exit(0);
    }
    btn->button = NULL;
    btn->title = "Button";
    btn->typetitle = 0;
    btn->icon_siz = GTK_ICON_SIZE_MENU;
    btn->relief_type = GTK_RELIEF_NORMAL;
    btn->use_underline = FALSE;
    btn->image_position = GTK_POS_LEFT;
    return btn;
}

void make_button(button* btn_info)
{
    if (!btn_info)
    {
        printf("\nErreur : button n'existe pas!");
        exit(0);
    }
    if (btn_info->typetitle == 0)
        btn_info->button = gtk_button_new_with_label(btn_info->title);
    else if (btn_info->typetitle == 1)
        btn_info->button = gtk_button_new_with_mnemonic(btn_info->title);
    else
        btn_info->button = gtk_button_new_from_icon_name(btn_info->title,
                                                          btn_info->icon_siz);
    gtk_button_set_relief(GTK_BUTTON(btn_info->button), btn_info->relief_type);
    gtk_button_set_use_underline(GTK_BUTTON(btn_info->button),
                                btn_info->use_underline);
    gtk_button_set_image_position(GTK_BUTTON(btn_info->button),
                                btn_info->image_position);
}

button* remplir_button(FILE* f1)
{
    button* btns = creer_initialiser_button();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "label"))
        {
            btns->title = p->valeur;
            btns->typetitle = 0;
        }
        else if (!strcmp(p->attribut, "mnemonic"))
        {
            btns->title = p->valeur;
            btns->typetitle = 1;
        }
        else if (!strcmp(p->attribut, "icon-name"))
        {
            btns->title = p->valeur;
            btns->typetitle = 2;
        }
        else if (!strcmp(p->attribut, "icon-size"))
        {
            if (!strcmp(p->valeur, "INVALID"))
                btns->icon_siz = GTK_ICON_SIZE_INVALID;
            else if (!strcmp(p->valeur, "SMALL_TOOLBAR"))
                btns->icon_siz = GTK_ICON_SIZE_SMALL_TOOLBAR;
            else if (!strcmp(p->valeur, "LARGE_TOOLBAR"))
                btns->icon_siz = GTK_ICON_SIZE_LARGE_TOOLBAR;
            else if (!strcmp(p->valeur, "BUTTON"))
                btns->icon_siz = GTK_ICON_SIZE_BUTTON;
            else if (!strcmp(p->valeur, "DND"))
                btns->icon_siz = GTK_ICON_SIZE_DND;
            else if (!strcmp(p->valeur, "DIALOG"))
                btns->icon_siz = GTK_ICON_SIZE_DIALOG;
        }
        else if (!strcmp(p->attribut, "relief-type"))
        {
            if (!strcmp(p->valeur, "HALF"))
                btns->relief_type = GTK_RELIEF_HALF;
            else if (!strcmp(p->valeur, "NONE"))
                btns->relief_type = GTK_RELIEF_NONE;
        }
        else if (!strcmp(p->attribut, "underline"))
        {
            if (!strcmp(p->valeur, "TRUE")) btns->use_underline = TRUE;
        }
        else if (!strcmp(p->attribut, "image-position"))
        {
            if (!strcmp(p->valeur, "RIGHT"))
                btns->image_position = GTK_POS_RIGHT;
            else if (!strcmp(p->valeur, "TOP"))
                btns->image_position = GTK_POS_TOP;
            else if (!strcmp(p->valeur, "BOTTOM"))
                btns->image_position = GTK_POS_BOTTOM;
        }
        p = p->suiv;
    }
    return btns;
}

#endif