#ifndef TYPES_H
#define TYPES_H

#include <gtk/gtk.h>
#include <glib.h>

/* Basic info structure */
typedef struct Info {
    gchar *value;
    int id;
} Info;

/* Attribute list for parsing */
typedef struct Attribute {
    Info *name;
    Info *value;
    struct Attribute *next;
} Attribute;

/* Window structure */
typedef struct Window {
    GtkWidget *widget;
    Info *background;
    GtkWindowType type;
    Info *title;
    gboolean resizable;
    gboolean modal;
    int default_size[2];
    int request_size[2];
    Info *icon;
    double opacity;
    gboolean fullscreen;
    gboolean keep_below;
} Window;

/* Header Bar structure */
typedef struct HeaderBar {
    GtkWidget *widget;
    Info *title;
    Info *subtitle;
    gboolean show_close_button;
    Info *decoration_layout;
} HeaderBar;

/* Button structure */
typedef struct Button {
    GtkWidget *widget;
    Info *background;
    Info *signal;
    Info *label;
    Info *mnemonic;
    Info *icon_name;
    GtkIconSize icon_size;
    GtkReliefStyle relief;
    gboolean use_underline;
    GtkPositionType image_position;
} Button;

/* Label structure */
typedef struct Label {
    GtkWidget *widget;
    Info *text;
    Info *mnemonic;
    Info *markup;
    Info *markup_mnemonic;
    Info *pattern;
    GtkJustification justify;
    gdouble xalign;
    gdouble yalign;
    PangoEllipsizeMode ellipsize;
    gboolean selectable;
} Label;

/* Image structure */
typedef struct Image {
    GtkWidget *widget;
    int request_size[2];
    Info *filename;
    Info *signal;
    Info *animation_file;
    Info *icon_name;
    GtkIconSize icon_size;
    int pixel_size;
} Image;

/* Radio Button structure */
typedef struct RadioButton {
    GtkWidget *widget;
    Info *label;
    Info *mnemonic;
    gboolean is_main;
    gboolean mode;
} RadioButton;

/* Check Button structure */
typedef struct CheckButton {
    GtkWidget *widget;
    Info *label;
    Info *mnemonic;
    gboolean mode;
} CheckButton;

/* Toggle Button structure */
typedef struct ToggleButton {
    GtkWidget *widget;
    Info *label;
    Info *mnemonic;
    gboolean mode;
    gboolean inconsistent;
} ToggleButton;

/* Link Button structure */
typedef struct LinkButton {
    GtkWidget *widget;
    Info *label;
    Info *url;
    gboolean visited;
} LinkButton;

/* Menu Button structure */
typedef struct MenuButton {
    GtkWidget *widget;
    GtkArrowType direction;
} MenuButton;

/* Menu Item structure */
typedef struct MenuItem {
    Info *label;
    Info *mnemonic;
    Info *shortcut;
    Info *icon;
    int count;
    struct MenuItem *submenu;
    struct MenuItem *next;
    struct MenuItem *parent;
} MenuItem;

/* Menu structure */
typedef struct Menu {
    GtkWidget *widget;
    GtkPackDirection direction;
    MenuItem *items;
} Menu;

/* Tool Item structure */
typedef struct ToolItem {
    Info *label;
    gboolean use_underline;
    Info *icon_name;
    Info *tooltip_markup;
    Info *tooltip_text;
    struct ToolItem *next;
} ToolItem;

/* Toolbar structure */
typedef struct Toolbar {
    GtkWidget *widget;
    gboolean show_arrow;
    GtkIconSize icon_size;
    GtkToolbarStyle style;
    ToolItem *items;
} Toolbar;

/* Combo Box structure */
typedef struct ComboBox {
    Info *text;
    Info *visible;
    struct ComboBox *next;
} ComboBox;

/* Entry structure */
typedef struct Entry {
    GtkWidget *widget;
    Info *text;
    gboolean visible;
    gint max_length;
    gboolean has_frame;
    gfloat alignment;
    Info *placeholder;
    gboolean overwrite_mode;
    Info *icon_name;
    GtkEntryIconPosition icon_position;
    Info *icon_tooltip;
    GtkInputPurpose purpose;
    GtkInputHints hints;
} Entry;

/* Search Bar structure */
typedef struct SearchBar {
    GtkWidget *widget;
    gboolean search_mode;
    gboolean show_close_button;
} SearchBar;

/* Box structure */
typedef struct Box {
    GtkWidget *widget;
    Info *border;
    gboolean homogeneous;
    GtkOrientation orientation;
    gint spacing;
    GtkBaselinePosition baseline;
} Box;

/* Grid structure */
typedef struct Grid {
    GtkWidget *widget;
    gint row_spacing;
    gint column_spacing;
    gint baseline_row;
} Grid;

/* Group list for radio buttons */
typedef struct GroupNode {
    GSList *group;
    struct GroupNode *next;
} GroupNode;

typedef struct GroupList {
    GroupNode *groups;
    GtkWidget *menu_button;
} GroupList;

#endif /* TYPES_H */