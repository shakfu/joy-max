/*
 *  max_atoms_text.h -- a Max message as source text, for dsp_graph~, joy~ and joy
 *
 *  Symbols go in verbatim (no quotes added, no escapes), ints in full, and
 *  floats through dsp_format_number. atom_gettext keeps 6 significant digits,
 *  so 0.123456789 compiled as 0.123457.
 *
 *  Include after the Max headers and dsp_graph.h.
 */
#ifndef MAX_ATOMS_TEXT_H
#define MAX_ATOMS_TEXT_H

/* argv as space-separated text; "" for argc 0. Free with sysmem_freeptr; NULL on failure. */
static char* mat_text(long argc, const t_atom* argv)
{
    size_t cap = 1;
    for (long i = 0; i < argc; i++)
        cap += (atom_gettype(argv + i) == A_SYM ? strlen(atom_getsym(argv + i)->s_name) : 40) + 1;
    char* out = (char*)sysmem_newptr((long)cap);
    if (!out)
        return NULL;
    size_t len = 0;
    out[0] = '\0';
    for (long i = 0; i < argc; i++) {
        const t_atom* a = argv + i;
        if (i)
            out[len++] = ' ';
        switch (atom_gettype(a)) {
        case A_SYM:
            len += snprintf(out + len, cap - len, "%s", atom_getsym(a)->s_name);
            break;
        case A_LONG:
            len += snprintf(out + len, cap - len, "%lld", (long long)atom_getlong(a));
            break;
        case A_FLOAT:
            len += dsp_format_number(out + len, cap - len, atom_getfloat(a));
            break;
        default: /* not from a message box; nothing to compile */
            len += snprintf(out + len, cap - len, "?");
            break;
        }
    }
    return out;
}

#endif /* MAX_ATOMS_TEXT_H */
