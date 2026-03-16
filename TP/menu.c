#include"menu.h"

/*******************************************************************************
 * Nom : creer_intialiser_menu_button;
 * Sorties : menu_button * : la structure menu_button initialisee
 * La fonction permet d'allouer un espace memoire pour un menu_button et de
 * l'initialisee par des valeurs par defaut
 * */
menu_button* creer_intialiser_menu_button();
/*******************************************************************************
 * Nom : creer_intialiser_menu_item;
 * Sorties : menu_item * : la structure menu_item initialisee
 * La fonction permet d'allouer un espace memoire pour un menu_item et de
 * l'initialisee par des valeurs par defaut
 * */
menu_item* creer_intialiser_menu_item();

menu* crer_initi_menu();
/******************************************************************************
 * Nom : make_menu_button;
 * Entrees : menu_button * : la structure d'un menu_button
 * La fonction permet de creer un menu_button passee en parametres
 * */
void make_menu_button(menu_button* menu_btn_info);
/******************************************************************************
 * Nom : make_menu_bar;
 * Entrees : menu_item * : la structure d'un menu_item
 *           GtkWidget * : le menu bar
 * La fonction permet de creer un menu bar passee en parametres
 * */
void make_menu_bar(menu_item* menu_item_info, GtkWidget* mn_bar);
/******************************************************************************
 * Nom : make_menu;
 * Entrees : menu * : la structure d'un menu
 * La fonction permet de creer un menu passee en parametres
 * */
void make_menu(menu* menu_info);
/******************************************************************************
 * Nom : remplir_menu_button;
 * Entrees : FILE *fl : le fichier qui contient le code source
 * Sorties : menu_button * : la structure menu_button remplit a partir du
 *           fichier
 * La fonction permet de modifier les valeurs par defaut de la structure
 * menu_button par les valeurs extrait de fichier
 * */
menu_button* remplir_menu_button(FILE* f1);
menu_item* remplir_menu_item(FILE* f1);

menu* remplir_menu(FILE* f1);