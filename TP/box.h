#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* La structure d'une boite ***************************************************/
/*
 * structure du widget GTK_BOX
 * Expend: n'est utile que si la GtkBox en question n'est pas d�finie comme 
 * homog�ne (homogeneous=FALSE lors de la cr�ation).
 * Dans ce cas, tous les widgets qui auront �t� ins�r�s avec la valeur expand=TRUE
 * se partageront tout l'espace libre de la GtkBox (les widgets avec expand=FALSE
 *  n'utiliseront que l'espace qui leur est n�cessaire).
 */
typedef struct
{
    // pointeur sur le widget box
    GtkWidget* box;                     // gtk_box_new()
    // indique l'orientation
    GtkOrientation orientation;
    // indique Si les fils doivent tous avoir la m�me taille
    gboolean homogeneous;               // gtk_box_set_homogeneous()           
    // indique la taille en pixels entre les fils de la boite
    gint spacing;                       //gtk_box_set_spacing ()
    GtkBaselinePosition basline_position;// gtk_box_set_baseline_position ()
}box;


/*******************************************************************************
 * Nom : creer_initialiser_box;
 * Sorties : box * : la structure box initialisee
 * La fonction permet d'allouer un espace memoire pour une boite et de
 * l'initialisee par des valeurs par defaut
 * */
box* creer_initialiser_box();
/******************************************************************************
 * Nom : make_box;
 * Entrees : box *box_info : la structure d'une boite
 * La fonction permet de creer la box passee en parametres
 * */
void make_box(box* box_info);
/******************************************************************************
 * Nom : remplir_box;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : box * : la structure de la box remplit a partir du fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * box par les valeurs extrait de fichier et retourne la structure remplit.
 * */
box* remplir_box(FILE* f1);