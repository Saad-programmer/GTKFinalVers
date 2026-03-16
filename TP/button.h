#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure de button *****************************************************/
typedef struct
{
    // pointeur sur le bouton
    GtkWidget* button;              
    // titre du bouton
    gchar* title;                   
    // indique si le titre est un label, mnemonic ou icon
    gint typetitle;                 
    /*
     * typetitle = 0 : gtk_button_new_with_label ();
     * typetitle = 1 : gtk_button_new_with_mnemonic();
     * typetitle = 2 : gtk_button_new_from_icon_name();
     */
    // la taille de l'icon
    GtkIconSize icon_siz;           
    GtkReliefStyle relief_type;     //gtk_button_set_relief();
    gboolean use_underline;         //gtk_button_set_use_underline ()
    GtkPositionType image_position; //gtk_button_set_image_position ()
}button;
/*******************************************************************************
 * Nom : creer_initialiser_button;
 * Sorties : button * : la structure button initialisee
 * La fonction permet d'allouer un espace memoire pour un button et de
 * l'initialisee par des valeurs par defaut
 * */
button* creer_initialiser_button();
/******************************************************************************
 * Nom : make_button;
 * Entrees : button * : la structure d'un button
 * La fonction permet de creer un button passee en parametres
 * */
void make_button(button* btn_info);
/******************************************************************************
 * Nom : remplir_button;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : button * : la structure button remplit a partir du fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * button par les valeurs extrait de fichier
 * */
button* remplir_button(FILE* f1);