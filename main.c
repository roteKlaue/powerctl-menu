#include <gtk/gtk.h>
#include "conf.h"

#define BUTTON_COUNT 4

typedef struct {
    GtkWidget *buttons[BUTTON_COUNT];
    int selected_index;
    GtkWidget *window;
} AppState;

static void update_selection(const AppState *state) {
    for (int i = 0; i < BUTTON_COUNT; i++) {
        if (i == state->selected_index) {
            gtk_widget_grab_focus(state->buttons[i]);
        }
    }
}

static void on_button_clicked(GtkButton *button, gpointer data) {
    const AppState *state = data;
    const char *label = gtk_button_get_label(button);

    char cmd[512];
    if (conf_get_option(label, cmd, sizeof(cmd))) {
        g_spawn_command_line_async(cmd, nullptr);
    }

    if (g_strcmp0(label, "Cancel") == 0) {
        gtk_widget_destroy(state->window);
    }
}

static void load_css_from_config(GtkWidget *window) {
    char css_path[512];

    if (!conf_get_option("theme", css_path, sizeof(css_path))) {
        return;
    }

    GtkCssProvider *provider = gtk_css_provider_new();
    GError *error = nullptr;

    if (!gtk_css_provider_load_from_path(provider, css_path, &error)) {
        g_warning("Failed to load CSS: %s", error->message);
        g_clear_error(&error);
        g_object_unref(provider);
        return;
    }

    GdkScreen *screen = gtk_widget_get_screen(window);
    gtk_style_context_add_provider_for_screen(
        screen,
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_USER
    );

    g_object_unref(provider);
}



static gboolean on_key_press(GtkWidget *widget, const GdkEventKey *event, gpointer data) {
    AppState *state = data;
    (void *) widget;

    switch (event->keyval) {
        case GDK_KEY_Escape:
            gtk_widget_destroy(state->window);
            return true;

        case GDK_KEY_Up:
            state->selected_index--;
            if (state->selected_index < 0) state->selected_index = BUTTON_COUNT - 1;
            update_selection(state);
            return true;

        case GDK_KEY_Down:
            state->selected_index++;
            if (state->selected_index >= BUTTON_COUNT) state->selected_index = 0;
            update_selection(state);
            return true;

        case GDK_KEY_Return:
        case GDK_KEY_KP_Enter:
            g_signal_emit_by_name(state->buttons[state->selected_index], "clicked");
            return true;
        default:
            return false;
    }
}

int main(int argc, char **argv) {
    gtk_init(&argc, &argv);

    AppState state = { .selected_index = 0 };

    ensure_config();
    ensure_theme_dir();

    GtkWidget *window = gtk_window_new(GTK_WINDOW_POPUP);
    state.window = window;

    gtk_window_set_decorated(GTK_WINDOW(window), false);
    gtk_window_set_resizable(GTK_WINDOW(window), false);
    gtk_window_set_keep_above(GTK_WINDOW(window), true);
    gtk_window_set_type_hint(GTK_WINDOW(window), GDK_WINDOW_TYPE_HINT_UTILITY);
    gtk_window_set_skip_taskbar_hint(GTK_WINDOW(window), true);
    gtk_window_set_skip_pager_hint(GTK_WINDOW(window), true);
    gtk_window_set_keep_above(GTK_WINDOW(window), true);
    gtk_window_set_skip_taskbar_hint(GTK_WINDOW(window), true);
    gtk_window_set_skip_pager_hint(GTK_WINDOW(window), true);
    gtk_window_set_accept_focus(GTK_WINDOW(window), true);
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 250);
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    load_css_from_config(window);

    g_signal_connect(window, "key-press-event", G_CALLBACK(on_key_press), &state);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), nullptr);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(box), 16);

    for (int i = 0; i < BUTTON_COUNT; i++) {
        const char *labels[BUTTON_COUNT] = {"Logout", "Shutdown", "Restart", "Cancel"};
        state.buttons[i] = gtk_button_new_with_label(labels[i]);
        g_signal_connect(state.buttons[i], "clicked", G_CALLBACK(on_button_clicked), &state);
        gtk_box_pack_start(GTK_BOX(box), state.buttons[i], true, true, 0);
    }

    GtkWidget *label = gtk_label_new("↑ / ↓ to navigate");
    GtkWidget *l2 = gtk_label_new("Esc to close");
    gtk_box_pack_start(GTK_BOX(box), label, true, true, 0);
    gtk_box_pack_start(GTK_BOX(box), l2, true, true, 0);

    gtk_container_add(GTK_CONTAINER(window), box);
    gtk_widget_show_all(window);
    update_selection(&state);

    gtk_main();
    return 0;
}
