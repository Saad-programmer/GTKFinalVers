#ifndef CHECKBUTTON_H
#define CHECKBUTTON_H

#include "functions.h"

typedef struct
{
    GtkWidget* checkbtn;
    gchar* title;
    gint typetitle;
    gboolean mode;
} check_button;

check_button* creer_initialiser_check_button()
{
    check_button* checkbtn = (check_button*)malloc(sizeof(check_button));
    if (!checkbtn)
    {
        printf("\nErreur d'allocation memoire pour checkbutton!");
        exit(0);
    }
    checkbtn->checkbtn = NULL;
    checkbtn->title = "CheckButton";
    checkbtn->typetitle = 0;
    checkbtn->mode = TRUE;
    return checkbtn;
}

void make_check_button(check_button* checkbtn_info)
{
    if (!checkbtn_info)
    {
        printf("\nErreur : Checkbutton n'existe pas!");
        exit(0);
    }
    if (!checkbtn_info->typetitle)
        checkbtn_info->checkbtn = gtk_check_button_new_with_label(
                                                checkbtn_info->title);
    else
        checkbtn_info->checkbtn = gtk_check_button_new_with_mnemonic(
                                                checkbtn_info->title);
    gtk_toggle_button_set_mode(GTK_TOGGLE_BUTTON(checkbtn_info->checkbtn),
                               checkbtn_info->mode);
}

check_button* remplir_check_button(FILE* f1)
{
    check_button* ckb = creer_initialiser_check_button();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "label"))
        {
            ckb->title = p->valeur;
            ckb->typetitle = 0;
        }
        else if (!strcmp(p->attribut, "mnemonic"))
        {
            ckb->title = p->valeur;
            ckb->typetitle = 1;
        }
        else if (!strcmp(p->attribut, "mode"))
        {
            if (!strcmp(p->valeur, "FALSE")) ckb->mode = FALSE;
        }
        p = p->suiv;
    }
    return ckb;
}

#endif