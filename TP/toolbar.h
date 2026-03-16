#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure d'une barre d'outils  *****************************************/
typedef struct tli  // la structure d'un element de la barre d'outils
{
    GtkToolItem* item;      // pointeur sur le widget tool item
    // titre d'un tool item
    gchar* label;           //gtk_tool_button_set_label()
    // si le texte du bouton d'outil doit etre souligne 
    gboolean underline;     //gtk_tool_button_set_use_underline()
    // l'icone du bouton d'outil
    gchar* icon_name;       //gtk_tool_button_set_icon_name ()
    // le texte de l'info-bulle du bouton d'outil
    gchar *tooltip_markup;  //gtk_tool_item_set_tooltip_markup ()
    gchar *tooltip_text;    //gtk_tool_item_set_tooltip_text ()
    struct tli* suiv;
}tool_item;     
typedef struct  // structure de la barre d'outils
{
    GtkWidget* toolbar;         // pointeur sur le barre d'outils
    /* si les fleches doivent etre affichees pour les elements qui ne peuvent
    pas tenir sur la barre d'outils. */
    gboolean show_arrow;            //gtk_toolbar_set_show_arrow ()
    // taille de l'icon
    GtkIconSize icon_size;          //gtk_toolbar_set_icon_size ()
    // le style de la barre d'outils
    GtkToolbarStyle tolbar_style;   //gtk_toolbar_set_style ()
    // un pointeur de type sous structure tool_item
    tool_item* info;    //gtk_toolbar_insert ()
}tool_bar;
/*******************************************************************************
 * Nom : creer_intialiser_tool_item;
 * Sorties : tool_item * : la structure tool_item initialisee
 * La fonction permet d'allouer un espace memoire pour un element de la barre 
 * d'outils  et de l'initialisee par des valeurs par defaut
 * */
tool_item* creer_intialiser_tool_item();
/*******************************************************************************
 * Nom : creer_initilaiser_tool_bar;
 * Sorties : tool_bar * : la structure tool_bar initialisee
 * La fonction permet d'allouer un espace memoire pour une barre d'outils et de
 * l'initialisee par des valeurs par defaut
 * */
tool_bar* creer_initilaiser_tool_bar();
/*******************************************************************************
 * Nom : make_tool_bar;
 * Entrees : tool_bar * : la structure d'une barre d'outils
 * La fonction permet de creer une barre d'outils passee en parametres
 * */
void make_tool_bar(tool_bar* tlb);
/******************************************************************************
 * Nom : remplir_tool_item;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : tool_item * : la structure menu_button remplit a partir du fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * tool_item par les valeurs extrait de fichier
 * */
tool_item* remplir_tool_item(FILE* f1);
tool_item* remplir_tool_item_liste(FILE* f1);
tool_bar* remplir_tool_bar(FILE* f1);