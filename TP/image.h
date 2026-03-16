#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure d'une image **************************************************/
typedef struct
{
    // pointeur sur le widget image
    GtkWidget* image;
    gchar* img_name; //le chemin d�emplacement de l'image
    gint type_img; // indique si l'image est un file , animation ou icon
    /*
     * 0: gtk_image_new_from_file ();
     * 1: gtk_image_new_from_animation ();et gdk_pixbuf_animation_new_from_file();
     * 2: gtk_image_new_from_icon_name ();
     * */
    GtkIconSize icon_siz; //la taille d'icon
    int pixel_size;         //gtk_image_set_pixel_size ()
}image;
/*******************************************************************************
 * Nom : creer_initialiser_image;
 * Sorties : image * : la structure image initialisee
 * La fonction permet d'allouer un espace memoire pour une image et de
 * l'initialisee par des valeurs par defaut
 * */
image* creer_initialiser_image();
/******************************************************************************
 * Nom : make_image;
 * Entrees : image * : la structure d'une image
 * La fonction permet de creer une image passee en parametres
 * */
void make_image(image* img_info);
/******************************************************************************
 * Nom : remplir_image;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : image * : la structure image remplit a partir du fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * image par les valeurs extrait de fichier
 * */
image* remplir_image(FILE* f1);