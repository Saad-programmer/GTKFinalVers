#ifndef ENTRY_H
#define ENTRY_H

#include "functions.h"

typedef struct
{
    GtkWidget* entry;
    gchar* text;
    gboolean visibilty;
    gint max_entry;
    gboolean frame;
    gfloat alignement;
    gchar* placeholder;
    gboolean overwriten;
    gchar* icon_name;
    GtkEntryIconPosition icon_position;
    gchar* tooltip_text_icon;
    GtkInputPurpose purpose;
    GtkInputHints inputhints;
} entry;

entry* creer_initialiser_entry()
{
    entry* ent = (entry*)malloc(sizeof(entry));
    if (!ent)
    {
        printf("\nErreur d'allocation memoire pour entry");
        exit(0);
    }
    ent->entry = NULL;
    ent->text = NULL;
    ent->placeholder = NULL;
    ent->icon_name = NULL;
    ent->tooltip_text_icon = NULL;
    ent->icon_position = GTK_ENTRY_ICON_PRIMARY;
    ent->max_entry = 80;
    ent->frame = TRUE;
    ent->alignement = 0;
    ent->overwriten = TRUE;
    ent->purpose = GTK_INPUT_PURPOSE_EMAIL;
    ent->inputhints = GTK_INPUT_HINT_NONE;
    ent->visibilty = TRUE;
    return ent;
}

void make_entry(entry* en_info)
{
    if (!en_info)
    {
        printf("\nErreur : entry n'existe pas");
        exit(0);
    }
    en_info->entry = gtk_entry_new();
    if (en_info->text) gtk_entry_set_text(GTK_ENTRY(en_info->entry),
                                                    en_info->text);
    gtk_entry_set_visibility(GTK_ENTRY(en_info->entry), en_info->visibilty);
    gtk_entry_set_max_length(GTK_ENTRY(en_info->entry), en_info->max_entry);
    gtk_entry_set_has_frame(GTK_ENTRY(en_info->entry), en_info->frame);
    gtk_entry_set_alignment(GTK_ENTRY(en_info->entry), en_info->alignement);
    if (en_info->placeholder)
        gtk_entry_set_placeholder_text(GTK_ENTRY(en_info->entry),
                                       en_info->placeholder);
    gtk_entry_set_overwrite_mode(GTK_ENTRY(en_info->entry), en_info->overwriten);
    if (en_info->icon_name)
        gtk_entry_set_icon_from_icon_name(GTK_ENTRY(en_info->entry),
                                            en_info->icon_position,
                                            en_info->icon_name);
    if (en_info->tooltip_text_icon)
        gtk_entry_set_icon_tooltip_text(GTK_ENTRY(en_info->entry),
                                        en_info->icon_position,
                                        en_info->tooltip_text_icon);
    gtk_entry_set_input_purpose(GTK_ENTRY(en_info->entry), en_info->purpose);
    gtk_entry_set_input_hints(GTK_ENTRY(en_info->entry), en_info->inputhints);
}

entry* remplir_entry(FILE* f1)
{
    entry* ent = creer_initialiser_entry();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "text")) ent->text = p->valeur;
        else if (!strcmp(p->attribut, "visibility"))
        {
            if (!strcmp(p->valeur, "FALSE")) ent->visibilty = FALSE;
        }
        else if (!strcmp(p->attribut, "max")) ent->max_entry = atoi(p->valeur);
        else if (!strcmp(p->attribut, "frame"))
        {
            if (!strcmp(p->valeur, "FALSE")) ent->frame = FALSE;
        }
        else if (!strcmp(p->attribut, "alignement")) ent->alignement = atof(p->valeur);
        else if (!strcmp(p->attribut, "placeholder")) ent->placeholder = p->valeur;
        else if (!strcmp(p->attribut, "overwriten"))
        {
            if (!strcmp(p->valeur, "FALSE")) ent->overwriten = FALSE;
        }
        else if (!strcmp(p->attribut, "icon-position"))
        {
            if (!strcmp(p->valeur, "SECONDARY")) ent->icon_position = GTK_ENTRY_ICON_SECONDARY;
            else ent->icon_position = GTK_ENTRY_ICON_PRIMARY;
        }
        else if (!strcmp(p->attribut, "icon-name")) ent->icon_name = p->valeur;
        else if (!strcmp(p->attribut, "tool-type-text")) ent->tooltip_text_icon = p->valeur;
        else if (!strcmp(p->attribut, "purpose"))
        {
            if (!strcmp(p->valeur, "FREE_FORM")) ent->purpose = GTK_INPUT_PURPOSE_FREE_FORM;
            else if (!strcmp(p->valeur, "DIGITS")) ent->purpose = GTK_INPUT_PURPOSE_DIGITS;
            else if (!strcmp(p->valeur, "NUMBER")) ent->purpose = GTK_INPUT_PURPOSE_NUMBER;
            else if (!strcmp(p->valeur, "PHONE")) ent->purpose = GTK_INPUT_PURPOSE_PHONE;
            else if (!strcmp(p->valeur, "URL")) ent->purpose = GTK_INPUT_PURPOSE_URL;
            else if (!strcmp(p->valeur, "EMAIL")) ent->purpose = GTK_INPUT_PURPOSE_EMAIL;
            else if (!strcmp(p->valeur, "NAME")) ent->purpose = GTK_INPUT_PURPOSE_NAME;
            else if (!strcmp(p->valeur, "PASSWORD")) ent->purpose = GTK_INPUT_PURPOSE_PASSWORD;
            else if (!strcmp(p->valeur, "PIN")) ent->purpose = GTK_INPUT_PURPOSE_PIN;
            else if (!strcmp(p->valeur, "TERMINAL")) ent->purpose = GTK_INPUT_PURPOSE_TERMINAL;
        }
        else if (!strcmp(p->attribut, "input-hints"))
        {
            if (!strcmp(p->valeur, "LOWERCASE")) ent->inputhints = GTK_INPUT_HINT_LOWERCASE;
            else if (!strcmp(p->valeur, "UPPERCASE_CHARS")) ent->inputhints = GTK_INPUT_HINT_UPPERCASE_CHARS;
            else if (!strcmp(p->valeur, "UPPERCASE_WORDS")) ent->inputhints = GTK_INPUT_HINT_UPPERCASE_WORDS;
            else if (!strcmp(p->valeur, "UPPERCASE_SENTENCES")) ent->inputhints = GTK_INPUT_HINT_UPPERCASE_SENTENCES;
            else if (!strcmp(p->valeur, "INHIBIT_OSK")) ent->inputhints = GTK_INPUT_HINT_INHIBIT_OSK;
            else if (!strcmp(p->valeur, "SPELLCHECK")) ent->inputhints = GTK_INPUT_HINT_SPELLCHECK;
            else if (!strcmp(p->valeur, "NO_EMOJI")) ent->inputhints = GTK_INPUT_HINT_NO_EMOJI;
        }
        p = p->suiv;
    }
    return ent;
}

#endif