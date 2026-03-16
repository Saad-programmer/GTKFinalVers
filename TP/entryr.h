#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure d'une entree **************************************************/
typedef struct
{
    GtkWidget* entry;           // pointeur sur le widget entry
    // le texte � saisir.
    gchar* text;                //gtk_entry_set_text ()
    //le texte est visible ou pas.
    gboolean visibilty;         //gtk_entry_set_visibility ()
    //nombre max des widgets d'une entr�e.
    gint max_entry;             //gtk_entry_set_max_length ()
    //si une bordure doit �tre affich�e autour de l'entr�e de texte ou non.
    gboolean frame;             //gtk_entry_set_has_frame ()
    //l'alignement horizontal du texte dans l'entr�e de texte.
    gfloat alignement;          //gtk_entry_set_alignment ()
    //un texte qui est affich� dans l'entr�e de texte lorsque celle-ci est vide.
    gchar* placeholder;         //gtk_entry_set_placeholder_text ()
    //si le mode d'�criture doit �tre en mode d'insertion ou en mode d'�crasement.
    gboolean overwriten;        //gtk_entry_set_overwrite_mode ()
    // une ic�ne � afficher dans l'entr�e de texte � partir de son nom.
    gchar* icon_name;           //gtk_entry_set_icon_from_icon_name()
    // position d'un icon
    GtkEntryIconPosition icon_position;
    //le texte de l'info-bulle qui appara�t lorsque l'utilisateur survole une ic�ne
    gchar* tooltip_text_icon;  //gtk_entry_set_icon_tooltip_text ()
    //le but de l'entr�e de texte
    GtkInputPurpose purpose;    //gtk_entry_set_input_purpose ()
    //fournir des indications sur le type de donn�es que l'utilisateur est cens� saisir.
    GtkInputHints inputhints;   //gtk_entry_set_input_hints()
}entry;
/*******************************************************************************
 * Nom : crrer_initialser_entry;
 * Sorties : enty * : la structure d'une entree initialisee
 * La fonction permet d'allouer un espace memoire pour une entree et de 
 * l'initialise
 * */
entry* crrer_initialser_entry();
/*******************************************************************************
 * Nom : make_entry;
 * Entrees : button * : la structure d'une entree
 * La fonction permet de creer une entree passee en parametres
 * */
void make_entry(entry* en_info);
entry* remplir_entry(FILE* f1);