#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure de grid *******************************************************/
typedef struct
{
    GtkWidget* grid;    // pointeur sur le widget gerid
    // l'espacement vertical entre les rang�es d'une gride
    gint rowspacing;    //gtk_grid_set_row_spacing ()
    // l'espacement horizontal entre les deux colonnes de la gride
    gint columnspacing; //gtk_grid_set_column_spacing ()
    // la ligne de base d'une gride
    gint row_baseline;  //gtk_grid_set_baseline_row()
    //gtk_grid_attach()
}grid;
/*******************************************************************************
 * Nom : creer_initialiser_grid;
 * Sorties : grid * : la structure d'une gride initialisee
 * La fonction permet d'allouer un espace memoire pour une gride et de
 * l'initialise
 * */
grid* creer_initialiser_grid();
/*******************************************************************************
 * Nom : make_grid;
 * Entrees : grid * : la structure d'une gride
 * La fonction permet de creer une gride passee en parametres
 * */
void make_grid(grid* info_grid);
grid* remplir_grid(FILE* f1);