#ifndef RADIOBUTTON_H
#define RADIOBUTTON_H

#include "functions.h"

typedef struct
{
    GtkWidget* radio_btn;
    gchar* label;
    gint typelabel;
    gboolean main_rdb;
    gboolean mode;
} radio_button;

radio_button* creer_initialiser_radio_button()
{
    radio_button* rdbtn = (radio_button*)malloc(sizeof(radio_button));
    if (!rdbtn)
    {
        printf("Error allocation radio button\n");
        exit(-1);
    }
    rdbtn->radio_btn = NULL;
    rdbtn->label = "RadioButton";
    rdbtn->typelabel = 0;
    rdbtn->main_rdb = FALSE;
    rdbtn->mode = TRUE;
    return rdbtn;
}

void make_radio_button(radio_button* radiobtn_info, GSList** groupe)
{
    if (!radiobtn_info)
    {
        printf("\nErreur : radio button n'existe pas!");
        exit(0);
    }
    if (!radiobtn_info->typelabel)
        radiobtn_info->radio_btn = gtk_radio_button_new_with_label(*groupe,
                                                        radiobtn_info->label);
    else
        radiobtn_info->radio_btn = gtk_radio_button_new_with_mnemonic(*groupe,
                                                        radiobtn_info->label);
    
    gtk_toggle_button_set_mode(GTK_TOGGLE_BUTTON(radiobtn_info->radio_btn),
                                                        radiobtn_info->mode);
    *groupe = gtk_radio_button_get_group(GTK_RADIO_BUTTON(radiobtn_info->radio_btn));
}

radio_button* remplir_radio_button(FILE* f1)
{
    radio_button* rdb = creer_initialiser_radio_button();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "label"))
        {
            rdb->label = p->valeur;
            rdb->typelabel = 0;
        }
        else if (!strcmp(p->attribut, "mnemonic"))
        {
            rdb->label = p->valeur;
            rdb->typelabel = 1;
        }
        else if (!strcmp(p->attribut, "mode"))
        {
            if (!strcmp(p->valeur, "FALSE")) rdb->mode = FALSE;
        }
        else if (!strcmp(p->attribut, "mainrdb"))
        {
            if (!strcmp(p->valeur, "TRUE")) rdb->main_rdb = TRUE;
        }
        p = p->suiv;
    }
    return rdb;
}

#endif