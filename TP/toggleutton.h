#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* La structure d'une toggle button  ******************************************/
typedef struct
{
    GtkWidget* toogle_btn;      // pointeur sur le widget toggle button
    gchar* title;               // le titre du toggle  button
    gint typetitle;             // indique si le titre est un label ou mnemonic
    gboolean mode;              //gtk_toggle_button_set_mode()
    gboolean inconsitant;       //gtk_toggle_button_set_inconsistent()
}toggle_button;
/*******************************************************************************
 * Nom : creer_initialiser_toggle_button;
 * Sorties : toggle_button * : la structure toggle_button initialisee
 * La fonction permet d'allouer un espace memoire pour un toggle_button et de
 * l'initialisee par des valeurs par defaut
 * */
toggle_button* creer_initialiser_toggle_button();
/*******************************************************************************
 * Nom : make_toggle_button;
 * Entrees : toggle_button * : la structure d'un toggle button
 * La fonction permet de creer un toggle button passee en parametres
 * */
void make_toggle_button(toggle_button* tgl_btn_info);
/******************************************************************************
 * Nom : remplir_toggle_button;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : toggle_button * : la structure check_button remplit a partir du
 *           fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * toggle_button par les valeurs extrait de fichier
 * */
toggle_button* remplir_toggle_button(FILE* f1);