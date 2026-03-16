#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure d'une bar de recherche  ***************************************/
typedef struct 
{
    GtkWidget* serch_bar;       // pointeur sur la bar de recherche
    // si la barre de recherche doit �tre en mode recherche.
    gboolean search_mod;        //gtk_search_bar_set_search_mode ()
    // afficher ou masquer le closebutton 
    gboolean shwo_close_button; //gtk_search_bar_set_show_close_button ()
}search_bar;
/*******************************************************************************
 * Nom : creer_intialiser_search_bar;
 * Sorties : search_bar * : la structure search_bar initialisee
 * La fonction permet d'allouer un espace memoire pour un search_bar et de
 * l'initialisee par des valeurs par defaut
 * */
search_bar* creer_intialiser_search_bar();
/******************************************************************************
 * Nom : make_search_bar;
 * Entrees : search_bar * : la structure d'un search_bar
 * La fonction permet de creer un search_bar passee en parametres
 * */
void make_search_bar(search_bar* srbar_info);

search_bar* remplir_search_bar(FILE* f1);