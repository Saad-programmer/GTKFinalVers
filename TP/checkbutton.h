#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure d'un checkbutton **********************************************/
typedef struct
{
    // pointeur sur le widget checkbutton
    GtkWidget* checkbtn;
    // le titre du button
    gchar* title;
    // indique si le titre est un label ou mnemonic
    gint typetitle;
    /*
     * 0: label     gtk_check_button_new_with_label ();
     * 1: mnemonic  gtk_check_button_new_with_mnemonic ();
     * */
    gboolean mode;    //gtk_toggle_button_set_mode()
}check_button;
/*******************************************************************************
 * Nom : creer_initialiser_check_button;
 * Sorties : check_button * : la structure checkbtn initialisee
 * La fonction permet d'allouer un espace memoire pour un checkbutton et de
 * l'initialisee par des valeurs par defaut
 * */
check_button* creer_initialiser_check_button();
/******************************************************************************
 * Nom : make_check_button;
 * Entrees : check_button * : la structure d'un checkbutton
 * La fonction permet de creer un checkbutton passee en parametres
 * */
void make_check_button(check_button* checkbtn_info);
/******************************************************************************
 * Nom : remplir_check_button;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : check_button * : la structure check_button remplit a partir du
 *           fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * check_button par les valeurs extrait de fichier
 * */
check_button* remplir_check_button(FILE* f1);