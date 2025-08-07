/*
 * Portable sandboxing engine support for XdpAppInfo
 */
#include "config.h"
#include "xdp-app-info-portable-private.h"
#include <gio/gio.h>
#include <json-glib/json-glib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>

#define PORTABLE_RUNTIME_DIR_ENV "XDG_RUNTIME_DIR"
#define PORTABLE_SUBDIR "portable"
#define PORTABLE_BWRAPINFO "bwrapinfo.json"
#define PORTABLE_FLATPAKINFO "flatpak-info"

static gboolean
parse_bwrapinfo_json (const char *path, uint32_t *child_pid, GError **error)
{
    gboolean ret = FALSE;
    JsonParser *parser = json_parser_new ();
    if (!json_parser_load_from_file (parser, path, error))
        goto out;
    JsonNode *root = json_parser_get_root (parser);
    JsonObject *obj = json_node_get_object (root);
    if (json_object_has_member (obj, "child-pid")) {
        *child_pid = (uint32_t)json_object_get_int_member (obj, "child-pid");
        ret = TRUE;
    } else {
        g_set_error (error, G_IO_ERROR, G_IO_ERROR_FAILED, "Missing child-pid in bwrapinfo.json");
    }
  out:
    g_object_unref (parser);
    return ret;
}

static char *
get_portable_app_dir (const char *app_id)
{
    const char *runtime_dir = g_getenv (PORTABLE_RUNTIME_DIR_ENV);
    if (!runtime_dir)
        return NULL;
    return g_strdup_printf ("%s/%s/%s", runtime_dir, PORTABLE_SUBDIR, app_id);
}

XdpAppInfo *
xdp_app_info_portable_new (uint32_t pid, int *pidfd, GError **error)
{
    char *app_id = NULL;
    char *app_dir = NULL;
    char *bwrapinfo_path = NULL;
    char *flatpakinfo_path = NULL;
    uint32_t child_pid = 0;
    GKeyFile *keyfile = NULL;
    XdpAppInfo *app_info = NULL;
    gboolean ok;
    GError *local_error = NULL;

    // Try to get app_id from /proc/<pid>/comm or similar (stub: not implemented)
    // For now, require caller to know app_id or derive from pid
    // This is a placeholder, you may want to improve app_id detection
    // For demo, fail if pid is 0
    if (pid == 0) {
        g_set_error (error, XDP_APP_INFO_ERROR, XDP_APP_INFO_ERROR_WRONG_APP_KIND,
                     "Portable: invalid pid");
        return NULL;
    }
    // You may want to implement a lookup from pid to app_id here
    // For now, fail
    g_set_error (error, XDP_APP_INFO_ERROR, XDP_APP_INFO_ERROR_WRONG_APP_KIND,
                 "Portable: app_id detection not implemented");
    return NULL;

    // Example code below (unreachable):
    app_dir = get_portable_app_dir (app_id);
    if (!app_dir) {
        g_set_error (error, XDP_APP_INFO_ERROR, XDP_APP_INFO_ERROR_WRONG_APP_KIND,
                     "Portable: cannot get app dir");
        return NULL;
    }
    bwrapinfo_path = g_strdup_printf ("%s/%s", app_dir, PORTABLE_BWRAPINFO);
    flatpakinfo_path = g_strdup_printf ("%s/%s", app_dir, PORTABLE_FLATPAKINFO);

    ok = parse_bwrapinfo_json (bwrapinfo_path, &child_pid, &local_error);
    if (!ok) {
        g_propagate_error (error, local_error);
        goto out;
    }
    keyfile = g_key_file_new ();
    if (!g_key_file_load_from_file (keyfile, flatpakinfo_path, G_KEY_FILE_NONE, &local_error)) {
        g_propagate_error (error, local_error);
        goto out;
    }
    // You may want to parse keyfile and set up XdpAppInfo fields here
    // For now, stub: fail
    g_set_error (error, XDP_APP_INFO_ERROR, XDP_APP_INFO_ERROR_WRONG_APP_KIND,
                 "Portable: not fully implemented");
  out:
    g_free (app_dir);
    g_free (bwrapinfo_path);
    g_free (flatpakinfo_path);
    if (keyfile)
        g_key_file_unref (keyfile);
    return app_info;
}
