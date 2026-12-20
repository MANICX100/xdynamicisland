#include "obstacles.h"

#include <glib.h>
#include <stdlib.h>
#include <string.h>

/* Built-in fallbacks for portable installs and nonstandard WM_CLASS values. */
static bool known_browser(const char *name) {
    static const char *const browsers[] = {
        "vivaldi", "vivaldi-stable", "vivaldi-snapshot", "google-chrome",
        "google-chrome-stable", "google-chrome-beta", "google-chrome-unstable",
        "chrome", "chromium", "chromium-browser", "firefox", "firefox-esr",
        "firefox-nightly", "firefoxdeveloperedition", "mozilla firefox",
        "org.mozilla.firefox", "com.google.chrome", "com.vivaldi.vivaldi",
        "org.chromium.chromium", "com.brave.browser",
        "brave-browser", "microsoft-edge", "opera", "librewolf", NULL
    };
    if (!name) return false;
    for (int i = 0; browsers[i]; i++) {
        if (strcasecmp(name, browsers[i]) == 0) return true;
    }
    return false;
}

/* Use GLib (already linked by Pango) to read freedesktop metadata once.
   Never execute desktop commands or infer the browser from page titles. */
static GPtrArray *classes;

static void free_classes(void) {
    g_ptr_array_free(classes, TRUE);
}

static void read_application(const char *path, const char *file) {
    char *contents;
    gsize length;
    if (!g_file_test(path, G_FILE_TEST_IS_REGULAR) ||
        !g_file_get_contents(path, &contents, &length, NULL)) return;

    /* Skip parsing translations and actions for unrelated applications. */
    if (strstr(contents, "WebBrowser")) {
        GKeyFile *keys = g_key_file_new();
        const char *group = G_KEY_FILE_DESKTOP_GROUP;
        if (g_key_file_load_from_data(keys, contents, length, G_KEY_FILE_NONE, NULL)) {
            char **categories = g_key_file_get_string_list(keys, group, "Categories", NULL, NULL);
            for (int i = 0; categories && categories[i]; i++) {
                if (strcmp(categories[i], "WebBrowser") != 0) continue;
                g_ptr_array_add(classes, g_strndup(file, strlen(file) - strlen(".desktop")));
                char *wm = g_key_file_get_string(keys, group, "StartupWMClass", NULL);
                char *name = g_key_file_get_string(keys, group, "Name", NULL);
                if (wm) g_ptr_array_add(classes, wm);
                if (name) g_ptr_array_add(classes, name);
                break;
            }
            g_strfreev(categories);
        }
        g_key_file_free(keys);
    }
    g_free(contents);
}

static void scan_applications(const char *dir) {
    char *path = g_build_filename(dir, "applications", NULL);
    GDir *apps = g_dir_open(path, 0, NULL);
    const char *file;
    while (apps && (file = g_dir_read_name(apps))) {
        if (!g_str_has_suffix(file, ".desktop")) continue;
        char *entry = g_build_filename(path, file, NULL);
        read_application(entry, file);
        g_free(entry);
    }
    if (apps) g_dir_close(apps);
    g_free(path);
}

bool xdi_is_browser(const char *class_name, const char *instance) {
    if (known_browser(class_name) || known_browser(instance)) return true;
    if (!classes) {
        classes = g_ptr_array_new_with_free_func(g_free);
        atexit(free_classes);
        scan_applications(g_get_user_data_dir());
        const char *const *dirs = g_get_system_data_dirs();
        for (int i = 0; dirs[i]; i++) scan_applications(dirs[i]);
    }
    for (guint i = 0; i < classes->len; i++) {
        const char *id = g_ptr_array_index(classes, i);
        if (*id && ((class_name && strcasecmp(id, class_name) == 0) ||
                    (instance && strcasecmp(id, instance) == 0))) return true;
    }
    return false;
}
