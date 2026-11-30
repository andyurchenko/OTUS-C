#include <gtk/gtk.h>

enum {
    COL_NAME = 0,
    NUM_COLS
};


static void populate_tree(GtkTreeStore *store, GtkTreeIter *parent, const char *path) {
    GError *error = NULL;
    GDir *dir = g_dir_open(path, 0, &error);
    if (dir == NULL) {
        g_printerr("Cannot open a directory %s: %s\n", path, error->message);
        g_error_free(error);
        return;
    }

    const char *next_file_name;
    while ((next_file_name = g_dir_read_name(dir)) != NULL) {
        GtkTreeIter child;
        gtk_tree_store_append(store, &child, parent);
        gtk_tree_store_set(store, &child, COL_NAME, next_file_name, -1);
        char *full_path = g_build_filename(path, next_file_name, NULL);
        const gboolean is_dir = g_file_test(full_path, G_FILE_TEST_IS_DIR);
        if (is_dir) {
            populate_tree(store, &child, full_path);
        }
        g_free(full_path);
    }
    g_dir_close(dir);
}

static GtkWidget *create_tree_view(void) {
    GtkTreeStore *store = gtk_tree_store_new(NUM_COLS, G_TYPE_STRING);
    populate_tree(store, NULL, ".");

    GtkWidget *tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
    g_object_unref(store);

    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    GtkTreeViewColumn *column = gtk_tree_view_column_new_with_attributes("Name", renderer, "text", COL_NAME, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree_view), column);

    return tree_view;
}

static void activate(GtkApplication *app) {
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "File Tree Viewer");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 600);

    GtkWidget *scrolled_window = gtk_scrolled_window_new();
    gtk_scrolled_window_set_policy(
        GTK_SCROLLED_WINDOW(scrolled_window),
        GTK_POLICY_AUTOMATIC,
        GTK_POLICY_AUTOMATIC
    );

    GtkWidget *tree_view = create_tree_view();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled_window), tree_view);
    gtk_window_set_child(GTK_WINDOW(window), scrolled_window);
    gtk_window_present(GTK_WINDOW(window));
}

int main(const int argc, char *argv[]) {
    GtkApplication *app = gtk_application_new("edu.otus.FileTreeViewer", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    const int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}