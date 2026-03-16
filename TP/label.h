#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure d'un label ***************************************************/
typedef struct
{
    // pointeur sur le widget label
    GtkWidget* label;
    gchar* text;    //texte du label
    gint typetext;
    /*
     * 0 : GtkWidget *gtk_label_new (gchar *);
     * 1 : GtkWidget *gtk_label_new_with_mnemonic(gchar *);
     */
    /* le texte d'un widget d'etiquette en utilisant des balises Pango Markup
    pour formater le texte */
    gchar* markup_text;              //gtk_label_set_markup ()
    gchar* markup_text_with_mnemonic;//gtk_label_set_markup_with_mnemonic ()
    //un motif pour le texte d'un widget d'�tiquette
    gchar* pattern;                  //gtk_label_set_pattern ()
    /* l'alignement horizontal du texte dans un widget d'etiquette.
    GTK_JUSTIFY_LEFT : pour aligner le texte � gauche du widget d'�tiquette.
    GTK_JUSTIFY_RIGHT : pour aligner le texte � droite du widget d'�tiquette.
    GTK_JUSTIFY_CENTER : pour aligner le texte au centre du widget d'�tiquette.
    GTK_JUSTIFY_FILL : pour �tirer le texte pour remplir tout l'espace disponible
                        dans le widget d'�tiquette.
    */
    GtkJustification justify;       //gtk_label_set_justify ()
    //position de de la zone texte
    gdouble xalign;                 //gtk_label_set_xalign ()
    gdouble yalign;                 //gtk_label_set_yalign ()
    //un texte  tronque pour s'adapter a la taille d'un widget d'etiquette
    PangoEllipsizeMode ellipsis;    //gtk_label_set_ellipsize ()
    /* si le texte affiche dans un widget d'�tiquette peut etre selectionn� ou 
    non par l'utilisateur. */
    gboolean selectable;            //gtk_label_set_selectable()
}label;
/*******************************************************************************
 * Nom : crer_initialiser_label;
 * Sorties : label * : la structure label initialisee
 * La fonction permet d'allouer un espace memoire pour un label et de
 * l'initialisee par des valeurs par defaut
 * */
label* crer_initialiser_label();
/******************************************************************************
 * Nom : make_label;
 * Entrees : label * : la structure d'un label
 * La fonction permet de creer un label passee en parametres
 * */
void make_label(label* label_info);
/******************************************************************************
 * Nom : remplir_label;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : label * : la structure label remplit a partir du fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * label par les valeurs extrait de fichier
 * */
label* remplir_label(FILE* f1);