/*
 *  joy_max_files.h -- where [joy] and [joy~] look for Joy files.
 *
 *  `include` tries the current directory, then the folders of files already
 *  included, then (set here) the patcher's folder, the package's examples/,
 *  the vendored Joy library, and HOME. Include after the Max headers and joy_max_bridge.h.
 */
#ifndef JOY_MAX_FILES_H
#define JOY_MAX_FILES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "jpatcher_api.h"
#ifndef _WIN32
#include <dlfcn.h>
#endif

/* Strip the last n components of a '/' path, in place. Returns 0 if too few. */
static int jm_path_up(char* path, int n)
{
    while (n-- > 0) {
        char* slash = strrchr(path, '/');
        if (!slash || slash == path)
            return 0;
        *slash = '\0';
    }
    return 1;
}

/* Replace '\\' with '/', in place: jm_path_up and Joy's include join with '/' */
static void jm_slashes(char* path)
{
    for (; *path; path++)
        if (*path == '\\')
            *path = '/';
}

/*
 * jm_package_dir -- the joy-max package folder, or NULL if unknown.
 * This binary is <package>/externals/NAME.mxo/Contents/MacOS/NAME on macOS,
 * <package>/externals/NAME.mxe64 on Windows.
 */
static const char* jm_package_dir(void)
{
    static char root[MAX_PATH_CHARS];

    if (root[0])
        return root;
#ifdef _WIN32
    HMODULE self;
    DWORD n;
    if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCSTR)root, &self))
        return NULL;
    n = GetModuleFileNameA(self, root, sizeof root);
    if (!n || n >= sizeof root)
        return root[0] = '\0', NULL;
    jm_slashes(root);
    if (!jm_path_up(root, 2))
        return root[0] = '\0', NULL;
#else
    Dl_info info;
    if (!dladdr(root, &info) || !info.dli_fname)
        return NULL;
    snprintf(root, sizeof root, "%s", info.dli_fname);
    if (!jm_path_up(root, 5))
        return root[0] = '\0', NULL;
#endif
    return root;
}

/* jm_examples_dir -- <package>/examples, or NULL if the package is unknown */
static const char* jm_examples_dir(void)
{
    static char dir[MAX_PATH_CHARS];
    const char* root = jm_package_dir();

    if (!dir[0] && root)
        snprintf(dir, sizeof dir, "%s/examples", root);
    return dir[0] ? dir : NULL;
}

/* jm_stdlib_dir -- the package's vendored Joy lib/, or NULL if absent */
static const char* jm_stdlib_dir(void)
{
    static char dir[MAX_PATH_CHARS];
    const char* root = jm_package_dir();
    char probe[MAX_PATH_CHARS];
    FILE* fp;

    if (dir[0])
        return dir;
    if (!root)
        return NULL;
    snprintf(probe, sizeof probe, "%s/source/projects/joy/lib/inilib.joy", root);
    if (!(fp = fopen(probe, "r")))
        return NULL;
    fclose(fp);
    snprintf(dir, sizeof dir, "%s/source/projects/joy/lib", root);
    return dir;
}

/*
 * jm_patcher_dir -- into out (MAX_PATH_CHARS), the folder of the nearest
 * saved patcher that contains x; "." if there is none. A patcher's file path
 * is unset while it loads, so call this when evaluating, not in new().
 */
static void jm_patcher_dir(t_object* x, char* out)
{
    t_object* p = NULL;
    char native[MAX_PATH_CHARS];

    strcpy(out, ".");
    if (object_obex_lookup(x, gensym("#P"), &p) != MAX_ERR_NONE)
        return;
    for (; p; p = jpatcher_get_parentpatcher(p)) {
        t_symbol* file = jpatcher_get_filepath(p);
        if (file && file->s_name[0]) {
#ifdef _WIN32
            const long type = PATH_TYPE_ABSOLUTE; /* C:\... */
#else
            const long type = PATH_TYPE_BOOT;     /* /Users/... */
#endif
            if (!path_nameconform(file->s_name, native, PATH_STYLE_NATIVE, type)) {
                jm_slashes(native);
                if (jm_path_up(native, 1))
                    strcpy(out, native);
            }
            return;
        }
    }
}

/*
 * jm_search_init -- add HOME, the Joy library, the package's examples/ and
 * patcher_dir to the include search; the last added is tried first. The
 * strings must outlive ctx: the search keeps the pointers, so an update to
 * patcher_dir takes effect.
 */
static void jm_search_init(JoyContext* ctx, char* patcher_dir)
{
    pEnv env = joy_get_env(ctx);
    const char* lib = jm_stdlib_dir();
    const char* examples = jm_examples_dir();

    if (!env->homedir && (env->homedir = getenv("HOME")))
        vec_push(env->pathnames, env->homedir);
    if (lib)
        vec_push(env->pathnames, (char*)lib);
    if (examples)
        vec_push(env->pathnames, (char*)examples);
    vec_push(env->pathnames, patcher_dir);
}

/* True if level names an @stdlib setting */
static int jm_stdlib_valid(t_symbol* level)
{
    return level == gensym("none") || level == gensym("ini") || level == gensym("basic");
}

/*
 * jm_load_stdlib -- "ini" loads inilib.joy; "basic" adds agglib, seqlib and
 * numlib. JOY_ERROR_IO if the library is not found.
 */
static JoyResult jm_load_stdlib(JoyContext* ctx, t_symbol* level)
{
    const char* lib = jm_stdlib_dir();
    char path[MAX_PATH_CHARS];
    JoyResult result;

    if (!level || level == gensym("none"))
        return JOY_OK;
    if (!lib)
        return JOY_ERROR_IO;
    snprintf(path, sizeof path, "%s/inilib.joy", lib);
    result = joy_load_stdlib(ctx, path);
    if (result == JOY_OK && level == gensym("basic"))
        result = joy_eval_string(ctx, "basic-libload .");
    return result;
}

/*
 * jm_include_code -- into out, the Joy statement that includes path.
 * Returns 0 if it does not fit.
 */
static int jm_include_code(const char* path, char* out, size_t n)
{
    size_t k = 0;

    if (n < 1)
        return 0;
    out[k++] = '"';
    for (; *path; path++) {
        if (k + 2 >= n)
            return 0;
        if (*path == '"' || *path == '\\')
            out[k++] = '\\';
        out[k++] = *path;
    }
    if (k + sizeof("\" include .") > n)
        return 0;
    strcpy(out + k, "\" include .");
    return 1;
}

#endif /* JOY_MAX_FILES_H */
