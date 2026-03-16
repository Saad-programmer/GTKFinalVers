#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure de boite de selection *****************************************/
typedef struct cmb  // structure d'un element de la boite
{
    // le text de l'element
    gchar* text;        //gtk_combo_box_text_append_text()
    struct cmb* suiv;   // pointeur sur le suivant
}combo_box_text;
typedef struct      // structure de la boite
{
    GtkWidget* combobox;    // pointeur sur la boite de selection
    // pointeur sur la liste des elements de la boite de selection
    combo_box_text* info;   
}combo_box;
/*******************************************************************************
 * Nom : creer_initaliser_combo_box_text;
 * Sorties : combo_box_text * : la structure combo_box_text initialisee
 * La fonction permet d'allouer un espace memoire pour un element de boite de
 * selection et de l'initialise
 * */
combo_box_text* creer_initaliser_combo_box_text();
/*******************************************************************************
 * Nom : creer_initialiser_combo_box;
 * Sorties : combo_box * : la structure combo_box initialisee
 * La fonction permet d'allouer un espace memoire pour une de boite de
 * selection et de l'initialise
 * */
combo_box* creer_initialiser_combo_box();
/******************************************************************************
 * Nom : make_combo_box_text;
 * Entrees : combo_box * : la structure d'une combo_box
 * La fonction permet de creer une boite de selection passee en parametres
 * */
void make_combo_box_text(combo_box* cb);
combo_box_text* remplir_com_liste(FILE* f1);