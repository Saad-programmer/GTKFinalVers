#include <gtk/gtk.h>
#include "widgets.h"

static void print_hello(GtkWidget* widget, gpointer data)
{
    g_print("Hello World\n");
}

static void activate(GtkApplication* app, gpointer user_data)
{
    // Create window using your macro
    WINDOW(window,
        title="My Application",
        def-size=400|300
    );
    
    // Create a box
    BOX(box,
        orientation=VERTICAL,
        spacing=10,
        homogeneous=FALSE
    );
    ADD(window, box);
    
    // Create a button
    BUTTON(button,
        label="Click Me"
    );
    CLICK(button, print_hello);
    ADD(box, button);
    
    // Create an entry
    ENTRY(entry,
        placeholder="Enter text here...",
        max=50
    );
    ADD(box, entry);
    
    // Create a check button
    CHECK_BUTTON(check,
        label="Check me"
    );
    ADD(box, check);
    
    SHOW_ALL(window);
}

int main(int argc, char** argv)
{
    APPLICATION(app, "org.example.app", activate);
    return app_run(app, argc, argv);
}