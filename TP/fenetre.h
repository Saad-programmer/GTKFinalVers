#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* La structure d'une fenetre *************************************************/
typedef struct win
{
    GtkWidget* win;         // pointeur sur la fenetre
    GtkWindowType type_win; // type de la fenetre (POPUP or TOPLEVEL)
    // GtkWidget *gtk_window_new(GtkWindowType );
    gchar* title;           // titre de la fenetre
    // void gtk_window_set_title(GtkWindow *, gchar *);
    gboolean resize;        // indique si la fenetre est resizable ou pas
    // void gtk_window_set_resizable(GtkWindow *, gboolean );
    gboolean modal;         // indique l'interaction avec d'autre fenetre
    // void gtk_window_set_modal (GtkWindow *, gboolean );
    gint def_size[2];
    // void gtk_window_set_default_size (GtkWindow *, gint , gint );
    gint req_size[2];
    // void gtk_widget_set_size_request (GtkWidget *, gint , gint );
    gchar* icon;
    // gboolean gtk_window_set_icon_from_file (GtkWindow *, gchar *, GError **);
    double opacity;        // indique l'ocapacity de la fenetre
    // void gtk_widget_set_opacity (GtkWidget *, double opacity);
    gboolean fullscreen;    // indique si la fenetre est en plein ecran
    // void gtk_window_fullscreen (GtkWindow *);
    gboolean keep_below;    // indique si la fenetre reste en dessous
    // void gtk_window_set_keep_below (GtkWindow *, gboolean );
}window;
/*******************************************************************************
 * Nom : creer_initialiser_win;
 * Sorties : window * : la structure window initialisee
 * La fonction permet d'allouer un espace memoire pour une fenetre et de
 * l'initialisee par des valeurs par defaut
 * */
window* creer_initialiser_win();
/******************************************************************************
 * Nom : make_window;
 * Entrees : window *wn_info : la structure d'une fenetre
 * La fonction permet de creer la fenetre passee en parametres
 * */
void make_window(window* wn_info);
/******************************************************************************
 * Nom : remplir_window;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : window * : la structure de la fenetre remplit a partir du fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * fenentre par les valeurs extrait de fichier et retourne la structure remplit.
 * */
window* remplir_window(FILE* fl);