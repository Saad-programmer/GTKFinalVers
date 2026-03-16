#ifndef GRID_H
#define GRID_H

#include "functions.h"

typedef struct
{
    GtkWidget* grid;
    gint rowspacing;
    gint columnspacing;
    gint row_baseline;
} grid;

grid* creer_initialiser_grid()
{
    grid* gr = (grid*)malloc(sizeof(grid));
    if (!gr)
    {
        printf("\nErreur d'allocation memoire pour grid");
        exit(0);
    }
    gr->grid = NULL;
    gr->rowspacing = 20;
    gr->columnspacing = 20;
    gr->row_baseline = 0;
    return gr;
}

void make_grid(grid* info_grid)
{
    if (!info_grid)
    {
        printf("\nErreur : grid n'existe pas");
        exit(0);
    }
    info_grid->grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(info_grid->grid), info_grid->rowspacing);
    gtk_grid_set_column_spacing(GTK_GRID(info_grid->grid),
                                info_grid->columnspacing);
    gtk_grid_set_baseline_row(GTK_GRID(info_grid->grid),
                                info_grid->row_baseline);
}

grid* remplir_grid(FILE* f1)
{
    grid* gr = creer_initialiser_grid();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "rowspacing")) gr->rowspacing = atoi(p->valeur);
        else if (!strcmp(p->attribut, "columnspacing"))
            gr->columnspacing = atoi(p->valeur);
        else if (!strcmp(p->attribut, "row_baseline"))
            gr->row_baseline = atoi(p->valeur);
        p = p->suiv;
    }
    return gr;
}

#endif