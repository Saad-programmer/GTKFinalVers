#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure de l'entete ***************************************************/
typedef struct
{
    // pointeur sur le headerbar
    GtkWidget* header_bar;      
    // le titre de l'entete
    gchar* title;               
    // le sous titre de l'entete
    gchar* sub_title;           //gtk_header_bar_set_subtitle ()
    // les bouttons de l'entete (menu:minimize,maximize,close)
    gboolean close_button_show; //gtk_header_bar_set_show_close_button ()
    // 
    gchar* decoration_layout;   // gtk_header_bar_set_decoration_layout ()
}header_bar;
/*******************************************************************************
 * Nom : creer_initialiser_header_bar;
 * Sorties : header_bar *hdb : la structure header_bar initialisee
 * La fonction permet d'allouer un espace memoire pour l'entete et de
 * l'initialisee par des valeurs par defaut
 * */
header_bar* creer_initialiser_header_bar();
/******************************************************************************
 * Nom : make_headerbar;
 * Entrees : header_bar *hdb : la structure header_bar
 * La fonction permet de creer une headerbar passer en parametre
 * */
void make_headerbar(header_bar* hbar_info);
/******************************************************************************
 * Nom : remplir_header_bar;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : header_bar * : la structure header_bar remplit a partir du fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * header_bar par les valeurs extrait de fichier
 * */
header_bar* remplir_header_bar(FILE* f1);