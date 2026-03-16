#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure d'un linkbutton ***********************************************/
typedef struct
{
    GtkWidget* link_btn; // pointeur sur le widget linkbutton
    // label du button
    gchar* label;       //gtk_link_button_new_with_label ()
    // le lien 
    gchar* url;         //gtk_link_button_set_uri ()
    gboolean visited;  //gtk_link_button_set_visited ()
}link_button;
/*******************************************************************************
 * Nom : creer_initialiser_link_button;
 * Sorties : link_button * : la structure link_buuton initialisee
 * La fonction permet d'allouer un espace memoire pour un button de lien et de
 * l'initialisee par des valeurs par defaut
 * */
link_button* creer_initialiser_link_button();
/******************************************************************************
 * Nom : make_link_button;
 * Entrees : label * : la structure d'un link_button
 * La fonction permet de creer un link_button passee en parametres
 * */
void make_link_button(link_button* link_btn_info);
/******************************************************************************
 * Nom : remplir_link_button;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : toggle_button * : la structure link_button remplit a partir du
 *           fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * link_button par les valeurs extrait de fichier
 * */
link_button* remplir_link_button(FILE* f1);