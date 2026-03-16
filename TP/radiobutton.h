#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure d'un radiobutton  *********************************************/
typedef struct
{
    GtkWidget* radio_btn; // pointeur sur le widget radio button
    gchar* label;       // label bu radio button
    gint typelabel;
    /*
     * 0 : gtk_radio_button_new_with_label();
     * 1: gtk_radio_button_new_with_mnemonic ();
     * */
    gboolean main_rdb;  // pour savoir que le radio button est le pere
    gboolean mode;
}radio_button;
/*******************************************************************************
 * Nom : creer_initialiser_radio_button;
 * Sorties : radio_button * : la structure radio_button initialisee
 * La fonction permet d'allouer un espace memoire pour un radiobutton et de
 * l'initialisee par des valeurs par defaut
 * */
radio_button* creer_initialiser_radio_button();
/******************************************************************************
 * Nom : make_radio_button;
 * Entrees : radio_button * : la structure d'un radio_button
 *           GList * : le groupe auquel appartient le radio button
 * La fonction permet de creer un radio button passee en parametres
 * */
void make_radio_button(radio_button* radiobtn_info, GSList* groupe);
/******************************************************************************
 * Nom : remplir_radio_button;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : radio_button * : la structure radio_button remplit a partir du
 *           fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * radio_button par les valeurs extrait de fichier
 * */
radio_button* remplir_radio_button(FILE* f1);