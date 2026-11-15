# TODO

## Critical

## High

## Medium

- [x] **Investigate lexical `let` scope in libdsp** - Scope was dynamic: a `def` body resolved free names from its caller's `let` bindings (`def inner x` + `def outer 5 let x inner` compiled). Done: binding lookup in `dsp_compile` stops at `scope_base[tok_depth]`, so a body sees only its own bindings. No top-level fallthrough: it would keep `5 let x inner` working at depth 1. Matches the vendored Joy's option A (`source/projects/joy/doc/dev/lexical-let.md`).

- [x] **A `def` body can bind a caller's token** - `let` and `param` read their name with `NEXT_TOKEN()`, which crosses a body's end. With `def f 5 let`, `f x` bound `x` in the caller. Done: `NEXT_NAME_TOKEN` rejects a name token from a shallower `tok_depth`.

## Low
