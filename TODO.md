# TODO

## Critical

## High

## Medium

- [ ] **Investigate lexical `let` scope in libdsp** - Scope is dynamic: a `def` body resolves free names from its caller's `let` bindings (`def inner x` + `def outer 5 let x inner` compiles). Lexical lookup would search only the current body's bindings plus the top level (`dsp_compile` binding lookup, `scope_base[]` in `dsp_graph.c`). Breaking for any `def` that reads caller names. Deferred pending the lexical-capture analysis in the joy repo ("let scope is dynamic" in its `TODO.md`).

## Low
