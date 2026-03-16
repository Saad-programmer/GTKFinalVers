#ifndef IMAGE_H
#define IMAGE_H

#include "functions.h"

typedef struct
{
    GtkWidget* image;
    gchar* img_name;
    gint type_img;
    GtkIconSize icon_siz;
    int pixel_size;
} image;

image* creer_initialiser_image()
{
    image* im = (image*)malloc(sizeof(image));
    if (!im)
    {
        printf("`\nErreur d'allocation memoire de l'image!");
        exit(0);
    }
    im->image = NULL;
    im->img_name = NULL;
    im->type_img = 0;
    im->icon_siz = GTK_ICON_SIZE_MENU;
    im->pixel_size = 100;
    return im;
}

void make_image(image* img_info)
{
    if (!img_info)
    {
        printf("\nErreur : image n'existe pas");
        exit(0);
    }
    if (!img_info->type_img)
        img_info->image = gtk_image_new_from_file(img_info->img_name);
    else if (img_info->type_img == 2)
        img_info->image = gtk_image_new_from_icon_name(img_info->img_name,
                                                        img_info->icon_siz);
    else
        img_info->image = gtk_image_new_from_animation(
                gdk_pixbuf_animation_new_from_file(img_info->img_name, NULL));
    gtk_image_set_pixel_size(GTK_IMAGE(img_info->image), img_info->pixel_size);
}

image* remplir_image(FILE* f1)
{
    image* im = creer_initialiser_image();
    obj_att* p = NULL;
    p = lire_att(f1);
    while (p)
    {
        if (!strcmp(p->attribut, "filename"))
        {
            im->img_name = p->valeur;
            im->type_img = 0;
        }
        else if (!strcmp(p->attribut, "animation-file"))
        {
            im->img_name = p->valeur;
            im->type_img = 1;
        }
        else if (!strcmp(p->attribut, "icon-name"))
        {
            im->img_name = p->valeur;
            im->type_img = 2;
        }
        else if (!strcmp(p->attribut, "icon-size"))
        {
            if (!strcmp(p->valeur, "BUTTON"))
                im->icon_siz = GTK_ICON_SIZE_BUTTON;
            else if (!strcmp(p->valeur, "DND"))
                im->icon_siz = GTK_ICON_SIZE_DND;
            else if (!strcmp(p->valeur, "DIALOG"))
                im->icon_siz = GTK_ICON_SIZE_DIALOG;
            else if (!strcmp(p->valeur, "SMALL_TOOLBAR"))
                im->icon_siz = GTK_ICON_SIZE_SMALL_TOOLBAR;
            else if (!strcmp(p->valeur, "LARGE_TOOLBAR"))
                im->icon_siz = GTK_ICON_SIZE_LARGE_TOOLBAR;
        }
        else if (!strcmp(p->attribut, "pixel")) im->pixel_size = atoi(p->valeur);
        p = p->suiv;
    }
    return im;
}

#endif