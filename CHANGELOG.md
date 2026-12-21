# Changelog

## Unreleased

### Added

- **Joy words that act on Max** (`joy`, `joy~`): `out`, `send`, `post`, `getbuf`, `putbuf`, and `graph` in `joy~`. A list led by a word or string is a message with that selector, so `[code "440 sinosc 0.3 *"] "synth" send` compiles a graph in a `dsp_graph~` behind `[r synth]`. `out` and `send` queue their messages until the evaluation ends: sent at once, a message that came back into the same object would run Joy inside a builtin, where a collection can move the caller's nodes. The words use Joy's new `joy_add_builtin` (upstream). Stack output now uses the same conversion, so a list led by a word goes out as a message, not as a list starting with a symbol, and an empty list outputs nothing.

- **`fill`** (`joy`, `joy~`): `[param freq $f] fill` gives `[param freq 220]`. Host words copy a quotation's words as names. `fill` puts in the values of the words marked `$`. It is explicit, not done by every host word, so a quotation means the same inside Joy and at the Max boundary. `$` matches Joy's `${expr}` string interpolation. `$` before a digit is left to Max, whose message boxes replace `$1` to `$9` when each is a whole atom: `[ $1 ]`, not `[$1]`. Written in Joy, so the interpreter keeps every list safe from the collector while the `$` words run. A failed `graph` now shows the text it compiled.

- **Quoted names** (`joy`, `joy~`): `send`, `getbuf` and `putbuf` take `[name]` as well as `"name"`, and `graph` takes a quotation, `[220 sinosc 0.1 *]`. A Max message box strips double quotes, so a string there had to be typed `\"wt\"`. A quotation is Joy's usual way to pass a word unevaluated.

- **`buffer~` nodes** (`dsp_graph~`, `joy~`): `<index> peek <name>`, `<phase> wave <name>`, `<trig> <rate> play <name>`. libdsp stays free of Max: the external passes a `dsp_table_host` of callbacks to the new `dsp_compile_ex`. Each node locks the buffer and reads its size every block, so a resize while playing is safe; a missing buffer gives silence.

- **mc voices** (`dsp_graph~ @chans N`): one graph per voice, each outlet an N-channel mc signal. New tokens `voice` and `voices`. Noise seeds now mix in the voice; voice 0 keeps the old seeds, so existing graphs are unchanged. One graph per voice over one N-wide graph: libdsp needs no change to its single-output nodes.

- **Saved state** (`dsp_graph~`, `joy~`, `@embed 1`; off by default, so a patch that sets its graph from a `loadbang` is not compiled twice): the definitions, the expression and runtime-set param values are saved with the patcher (`appendtodictionary`) and compiled when it opens. `joy~` saves only its DSP side. The text is the editor-block form from the new `dsp_func_table_text`, so a restore goes through `dsp_code_split`. Read back from `gensym("#D")` during `new`; untested in Max at the time of writing.

- **`pattr`** (`dsp_graph~`, `joy~`): `getvalueof`/`setvalueof` with the value `name value ...` over all params.

- **`joy_code`**: `bang` sends the document; `@autorun 1` sends it once the patcher has loaded. This restores `[joy]` definitions on reopen without saving Joy's heap.

- **Packaging**: `package-info.json`, reference pages in `docs/refpages/joy-max/`, and `make dist` (universal build, signed, zipped with the Joy library at the path `@stdlib` expects) and `make notarize`.

- **`@timeout`** (`joy`, `joy~`): an evaluation that runs longer than this many ms (default 1000, `0` for none) stops with "time limit exceeded". Before, an endless loop hung Max, since Joy runs on the thread that would have to deliver a stop message. The limit comes from Joy's new `joy_set_time_limit`, added upstream for this. `joy_eval_keep` now starts it, and also sets the GC stack bottom, as Joy's own evals do. Without that bottom, the collector for Joy's strings never ran (`gc.c` skips a collection with no stack bound), so they leaked.

- **Unbounded recursion is an error, "recursion too deep"; it crashed Max.** The bound comes from upstream Joy's new stack check. `joy_eval_keep` arms it per call, because the thread, and with it the stack, differs between the main and scheduler threads.

- **`@stdlib none|ini|basic`** (`joy`, `joy~`): loads the vendored Joy library. It is opt-in, because `basic` redefines the builtin `transpose` and would change existing patches. The library is found from the external's own path (`<package>/externals/NAME.mxo`, or `NAME.mxe64` on Windows), so Max's search path is not involved. The Windows lookup is untested: no Windows build exists yet.

- **`load <file>`** (`joy`): runs a Joy file found by Max's file search. Joy's own `include` also searches the patcher's folder, the package's `examples/` and the Joy library, after the current directory, which in Max is rarely the patch's. `examples/` is added so `include` finds what `load` finds there.

- **`joy_code`**: an in-patch editor for `joy`, `joy~` and `dsp_graph~`, ported from `py_code` with its LSP client removed. `@dialect joy` parses with the vendored `tree-sitter-joy`; `@dialect dsp` with a new `tree-sitter-joydsp` grammar (`joy_code/grammars/`). The DSP dialect gets its own grammar because `tree-sitter-joy` reads `let | a b |` as an error and has no line-ended `def`. A Joy unit ends at a top-level `.`, a DSP definition at a newline. Highlight roles and completion come from the interpreter's primitive table (via `joy_code/tools/gen_joy_words.py`) and from libdsp's new `dsp_builtin_name`, not a hand-kept list. A Joy primitive counts as a combinator when its signature quotes a program (`[P]`, `[body]`). Opening a `.joy` or `.dsp` file sets `@dialect`. In DSP mode the editor refuses Finder drops, because the dialect has no string literal to hold a path.

- **`code <text>`** message (`joy`, `joy~`, `dsp_graph~`): takes an editor block as one symbol. The DSP objects split the block with libdsp's new `dsp_code_split`. It strips `#` comments anywhere on a line, because the RPN tokenizer has none. The `def` lines go to a copy of the function table, which replaces the original only if every line parses. In `joy~`, a block with no `def` line that fails to compile as DSP runs as Joy from the raw text, since a `#` may sit inside a Joy string.

- **Named params**: `<number> param <name>` declares a parameter; the `param <name> <value>` message sets it without recompiling, smoothed over 10 ms. The `params` message sends `param <name> <value>` per param out the info outlet, in the same form the inlet accepts. Runtime values survive a recompile when the default text is unchanged. The message is `param`, not `set`, because `set` is a Joy word and `joy~` passes unknown messages to Joy.

- **`getbuf <name>`** and **`putbuf <name>`** (`joy~`): copy a `buffer~` to and from the Joy stack, one list of floats per channel, channel 1 deepest. `putbuf` resizes the `buffer~` to the data's length, so a generated wavetable is not cut to the old size. The values are lists rather than Joy vectors, because `map`, `vscale` and `v+` reject vectors. The list code is in `joy_core/joy_lists.c`, with no Max dependency, so `make test` now also runs `test_joy_lists`. See `docs/dev/buffers.md`.

- **`param <name> default`** and **`resetparams`** messages (`dsp_graph~`, `joy~`): set one param or every param back to its default, smoothed like a `param` message, then report the restored values on the info outlet, as `params` does, so number boxes can follow. Both also clear the runtime-set mark, so a header param takes a new default on the next re-declaration.

- **Header params**: `def param <name> <number>` declares a param that every compiled expression has and every `def` body can read by name, with no declaration order. It is a form of `def`, not a new message, so `.dsp` files, `undef` and `cleardef` handle it unchanged. Header params resolve after `let`s, `def`s and builtins, and a param cannot take a builtin's or a def's name. This stops a caller's param from replacing a builtin inside a body (`def select mix` with `param mix`). Re-declaring replaces the default; a value set at runtime survives the change. `status` reports the count as `header_params=N`.

  ```text
  def param freq 440
  def voice freq sawbl 2000 0.7 ladder
  ```

- **Units**: `sr` pushes the sample rate; `ms` converts milliseconds to samples. Both fold at compile time.

- **Sample-accurate feedback nodes**: `comb` (signal delay fb damp) and `allpass` (signal delay gain). `fbread`/`fbwrite` loops are delayed by one vector, which cannot tune a resonator; these keep the loop inside one node.

- **Envelopes**: `adsr` (gate a d s r), `follow` (signal attack release).

- **Generators**: `sawbl` and `pulsebl` (PolyBLEP band-limited), `syncphasor` (freq trig), `impulse` (freq), `brown`. `saw` and `pulse` remain naive; they are exact as LFOs and phase sources.

- **Filters**: `peq`, `lowshelf`, `highshelf` (RBJ cookbook; signal freq Q gain_db), `ladder` (signal freq res).

- **Math and stack**: `tan`, `atan`, `atan2`, `hypot`, `nip`, `tuck`, `dup2`. `dup2` is the Forth `2dup`; the tokenizer reads `2dup` as `2 dup`.

- **Utilities**: `counter` (trig max).

- **Prelude**: `scale`, `smoothstep`, `pluck` (Karplus-Strong via `comb`).

- **`examples/drums.dsp`**: `clock` (bpm steps_per_beat), `euclid` (clock steps pulses rotate) and drum voices `kick`, `snare`, `hat`, `openhat`, `clap`, `tom`, `cowbell`, `rim`. All are `def`s over existing nodes. `euclid` uses `counter` and the Bresenham rule (`(i * pulses) mod steps < pulses`) rather than Bjorklund's algorithm, which needs no new node but can yield a rotation of the published pattern; `rotate` aligns it.

- `DSP_MAX_FUNCTIONS` raised from 32 to 64, so `prelude.dsp` (29) and `drums.dsp` (12) load together.

- `dsp_graph_slot` API in libdsp (`dsp_slot_init`, `dsp_slot_replace`, `dsp_slot_get`, `dsp_slot_process`) and `dsp_graph_set_param` / `dsp_graph_inherit_params`.

- **Multi-name `let`** with `|` separator: `440 110 200 let | d m c |` binds three stack values at once. Single-name `let x` form unchanged.

- **Comparison ops**: `gt`, `lt`, `gte`, `lte`, `eq`, `neq` -- binary ops outputting 1.0 or 0.0, enabling signal-rate conditional logic. Constant-foldable.

- **SVF notch filter**: `svfnotch` (signal, freq, Q) -- band-reject filter using the existing SVF topology (`lp + hp`).

- **Fractional delay**: `delayf` (signal, delay_samples) -- linear-interpolating delay for chorus, flanger, Karplus-Strong, etc. Integer `delay` unchanged.

- **Cubic Hermite delay**: `delayc` (signal, delay_samples) -- 4-point cubic Hermite interpolating delay for higher-quality pitch-shifting, chorus, and Karplus-Strong. Smoother than `delayf` at the cost of extra computation.

- **Envelopes**: `line` (trig, time_s) -- triggered linear ramp 0->1; `ar` (trig, attack_s, release_s) -- triggered attack/release envelope. Both compose with `*` for amplitude shaping.

- **Compile-time functions** (`def`/`undef`/`cleardef`): reusable named operation patterns that inline at compile time with zero runtime cost.

  - `def osc2 dup 1.003 * sinosc swap sinosc + 0.5 *` defines a function; `440 osc2` uses it.

  - Functions persist across expression changes on the same instance.

  - Nested function calls supported up to 8 levels deep (compile-time recursion guard).

  - `undef <name>` removes a single function; `cleardef` removes all.

  - Available in both `dsp_graph~` and `joy~` externals.

- **File loading for function definitions** (`load` message and constructor arg):

  - `load prelude.dsp` loads a batch of `def` statements from a `.dsp` file resolved via the Max search path.

  - Constructor arg: `[dsp_graph~ 1 2 prelude.dsp]` or `[joy~ 1 2 prelude.dsp]` loads definitions at creation time.

  - `.dsp` file format: one `def <name> <body>` per line; `#` comments and blank lines are ignored.

  - Shared parser (`dsp_func_load_text`) in libdsp, testable without the Max SDK.

  - Available in both `dsp_graph~` and `joy~` externals.

- `dsp_func_table` API in libdsp: `dsp_func_table_init`, `dsp_func_define`, `dsp_func_undef`, `dsp_func_clear`, `dsp_func_load_text`.

- `dsp_compile()` now accepts an optional `const dsp_func_table*` parameter (pass `NULL` for no functions).

- `examples/prelude.dsp`: example definitions file with `osc2`, `double`, `softclip`. Updated to use multi-name `let` syntax.

- Function and file loading examples and token reference in both help patches.

- **Help patch examples** for all new features: multi-name `let`, comparisons (half-wave rectifier), `line`, `ar`, `delayf` (flanger), `svfnotch` -- added to both `dsp_graph~.maxhelp` and `joy~.maxhelp` with updated token reference lines.

- **Constant folding for comparisons**: `gt`, `lt`, `gte`, `lte`, `eq`, `neq` with constant inputs now fold at compile time (e.g. `5 3 gt` -> `1`).

- **Prelude additions** (22 -> 26 definitions):

  - `select` -- conditional selection alias (`a b cond select`, where cond is 0/1 from a comparison op).

  - `gate` -- signal gate using `gt` (`signal threshold gate` -> signal when above threshold, else 0).

  - `burst` -- AR-shaped noise transient (2ms attack, 50ms release).

  - `flange` -- basic flanger using sinusoidal delay modulation via `delayf`.

### Fixed

- `joy`, `joy~` and `dsp_graph~` required macOS 26.0, the SDK version, so they would not load on earlier systems. CMake creates `CMAKE_OSX_DEPLOYMENT_TARGET` empty in `project()`, so max-pretarget's default never applied; the top-level `CMakeLists.txt` now sets 12.0 before `project()`.

- **Floats in messages kept 6 significant digits** (`dsp_graph~`, `joy~`, `joy`). A message was turned into code text with Max's `atom_gettext`, so `0.123456789` compiled as `0.123457`. `patchers/tests/max_boundary.maxpat` measured it. Floats now go through libdsp's new `dsp_format_number`: the shortest text that reads back as the same double, always with a `.` or exponent. That also keeps a whole float such as `1.0` a float in `[joy]`, which read `1.` as the integer 1 and a statement end.

- **Joy ran on whichever thread sent the message** (`joy`, `joy~`). With Overdrive on, a `metro` ran Joy on the scheduler thread: a long evaluation stalled all timing for up to `@timeout`, and a UI message could enter the same interpreter at once. Joy's GC stack bottom is process-global, so two instances on two threads also raced. Every message that runs Joy or swaps a graph is now deferred to the main thread, in all three DSP and Joy objects. `param` still applies at once: a per-object critical section orders it against graph swaps, which free the old graph.

- `def param x 1e999` was accepted, but its default printed as `inf`, which does not load back. A non-finite default is now an error.

- **A Joy string could not be sent from a message box** (`joy`, `joy~`). Max drops plain quotes, so a string needs `\"demo.joy\"`. `atom_gettext` then escaped that quote again, so Joy received `\"demo.joy\"` and no string. The text is now built with `OBEX_UTIL_ATOM_GETTEXT_NOESCAPE`.

- Joy error messages lose their trailing newline in the Max console and on the error outlet; the outlet symbol carried it.

- **Joy text with several statements** (`joy`, `joy~`): only the first `.`-terminated statement ran. The rest stayed in the scanner's pushback and ran ahead of the next message. `joy_eval_string_keep` is replaced by `joy_eval_keep` (`joy_core/joy_max_bridge.h`), which reads to the end of the text and drops the unread rest after an error.

- **Definitions lost at the first collection** (`joy`, `joy~`): a `DEFINE` body was allocated in collected memory, but the collector traces only from the stack and program roots, so it copied the body away. Later calls ran freed nodes: wrong results, or a hang. `[] 100 [ramp] times` with a float-heavy `ramp` left 11 items, not one. Definitions now go below `mem_low`, as in Joy's `repl`, which means a definition resets the stack, as it does in Joy.

- **Use-after-free on graph swap** (`dsp_graph~`, `joy~`): a new expression freed the old graph on the message thread while `perform64` could still be processing it. Both externals now hand graphs over through `dsp_graph_slot`. The audio thread increments an epoch counter before and after each block. The message thread frees a replaced graph once the epoch moves past the block in flight, so it waits at most one block. A plain busy flag starved the message thread when blocks ran back to back (15.8 ms worst case in the stress test, vs 0.04 ms with the epoch). A mutex `trylock` on the audio thread drops a block whenever the lock is contended.

- **SVF with Q <= 0**: `k = 1/q` became inf or negative, so `svfhp` and `svfnotch` output NaN at Q = 0, and a negative Q diverged. Q is now floored at 0.01.

- **`let` or `param` at the end of a `def` body** took its name from the caller: with `def f 5 let`, `f x` bound `x` in the caller's scope. The name lookahead crossed the body's end. This is now a compile error.

- **`joy~` buffer mode with fewer values than outlets** reported "not enough values on stack" and put the one value on the last outlet. `perform 0. 6.283185 512 vlinspace [sin] map` into `[joy~ 1 2]` failed this way. Values now fill outlets from the left and the rest are silent, as in DSP mode.

- **`joy~` buffer over-read**: the audio thread reads every channel up to the longest channel's length, but the silence filled in for a missing value was one vector long, and a shorter list kept its own length. A 1024-sample wavetable at vector size 512 read 512 doubles past a heap buffer. Every channel now has the common length: shorter lists and vectors are zero-padded, and scalars fill it.

- **`joy~` buffer swap race**: buffer mode swaps two output buffers, and the next `perform` frees the inactive one. A block that loaded a buffer before a swap could still be reading it, so two `perform`s within one block freed memory in use. The message thread now waits for that block to end after each swap, using an epoch counter as `dsp_graph_slot` does. Phase reset moved to the audio thread for the same reason: a block that started before the swap stored a phase for the old length over the reset, and a shorter new buffer was then read past its end. `has_perform`, which the audio thread also reads, is now atomic.

- **`joy~` whole floats in Joy code**: Max writes a whole float atom as `0.`, which Joy reads as `0` followed by its `.` statement terminator. `perform 0. 6.283185 512 vlinspace [sin] map` ran `0`, then failed on `vlinspace` with two arguments, and nothing played. Typing `0.0` does not help, since Max stores it as the same atom. Float atoms are now converted one at a time, and one ending in `.` gets a `0`; symbols are not rewritten.

- **`joy~` console messages** printed the prefix twice (`joy~: joy~: ...`), since `object_error` and `object_post` already add the object name.

- **Duplicate `fbwrite`**: two writers on one bus silently kept the last. This is now a compile error.

### Changed (breaking)

- **`joy~` no longer falls back from DSP to Joy.** `perform` and `code` read their text by the new `@lang` (`joy`, the default, or `dsp`). Before, a DSP compile error silently ran the text as Joy, which reported a different, misleading error. `perform 440 sinosc 0.3 *` now needs `@lang dsp`, or the `dsp` message, or `"440 sinosc 0.3 *" graph` in Joy.

- **`let` is scoped to the function body.** A binding made inside a `def` used to leak to the caller and replace a same-named caller binding. It now ends with the body. Code that used a `def` to export a binding no longer compiles:

  ```text
  def mkosc 440 sinosc let osc
  mkosc osc osc +            -- before: compiles; now: unknown token 'osc'
  ```

  Migrate by leaving the value on the stack: `def mkosc 440 sinosc`, then `mkosc let osc osc osc +`.

- **`let` scope is lexical.** A `def` body sees only its own `let` and inline `param` names, plus header params. Before, it also saw its caller's, so a body's free name changed meaning with the call site:

  ```text
  def inner x
  5 let x inner              -- before: compiles to 5; now: unknown token 'x'
  ```

  Migrate by passing the value on the stack: `def inner let x x`. All `def`s in `examples/`, `patchers/` and `help/` already do. This matches the vendored Joy, whose `let`, `match` and `cases` became lexical in the same release.

- **Name lookup order** is now keywords, `let` bindings, `def`s, builtins. Before, builtins won, so `let sin` compiled but never resolved; now it shadows `sin`.

- **Keywords are reserved.** `let`, `param`, `sr`, `ms`, the stack words, `inN`, `fbreadN` and `fbwriteN` cannot be bound with `let` or defined with `def`. Before, this compiled and the name was unreachable.

- **`let` takes an identifier.** A single-name `let` must be followed by a name starting with a letter or `_`; `let +` is rejected.

### Changed

- `joy_code` is rebuilt on [mx-code](https://github.com/shakfu/mx-code), a submodule at `source/thirdparty/mx-code`, which supplies the editor and the Max box; `joy_code` keeps the Joy and DSP syntax rules. Its sources are a copy of `joy_code` in [mx-code-adapters](https://github.com/shakfu/mx-code-adapters). The builtin lists are checked-in files in `joy_code/vocab/` instead of being generated at build time, so the copy builds outside joy-max; the new `joy_code_vocab` test regenerates them and fails on a difference. The DSP grammar moved to `source/thirdparty/tree-sitter-joydsp`.

- `joy_code` `@file` is found in the Max search path, and a file found at load wins over the text saved in the patcher.

- `dsp_func_load_text` accepts a tab after `def`, and reports a bare `def` as a missing name instead of "expected 'def'".

- Vendored Joy (`source/projects/joy`) updated to upstream `a7c26ac`: `let`, `match` and `cases` substitute values into the body instead of rebinding the global symbol table. See `source/projects/joy/doc/dev/lexical-let.md`.

- **`pink`** uses Paul Kellet's refined filter instead of 3-row Voss-McCartney, which was only roughly -3 dB/octave.

- Filter coefficients (`onepole`, `hp1`, `lag`, SVF family, RBJ EQs, `ladder`, `follow`) are recomputed only when their control input changes, instead of every sample.

- **Pink noise instance isolation**: `pull_pink` used a `static long counter` shared across all instances. Counter moved to per-node state; RNG seed now varies per node index so multiple `pink` nodes produce independent output.

- **Noise/dust instance isolation**: `noise` and `dust` nodes shared hardcoded RNG seeds across all instances. Seeds now vary per node index (same golden-ratio scramble as `pink`).

- **Function definition overflow**: `dsp_func_define` now returns an error if name or body exceeds max length, instead of silently truncating via `strncpy`.

- **Stale `joy_tilde.c` comment**: `joy_tilde_dsp_msg` comment block updated to reflect the full current token set.

### Tests

- libdsp 172 -> 182: `peek`/`wave`/`play` against a fake table host (interpolation, wrap, triggers, table sample rate, missing and resized tables, balanced acquire/release on every error path), `voice`/`voices`, per-voice noise, `dsp_func_table_text` round trip. `test_joy_lists` covers `jm_flatten`. Upstream Joy's `test_api` covers `joy_add_builtin`.

- `patchers/tests/`: `words` (each word, re-entry, Overdrive stress), `dsp_max` (buffers, mc, `pattr`, save and reopen), `joy_tilde_lang` (`@lang`, `graph`, and a `poly~` voice restored from saved state, `poly_voice`).

- `patchers/tests/*.maxpat`: manual checks of `[joy]` in Max, one per feature (`time_limit`, `recursion`, `stdlib`, `files`, `messages`), each row with its expected result. They cover what `make test` cannot: Max threads, Max's file search, the console and the outlets.

- `joy_code_tests` (112) joins `make test`: both grammars' highlighting, evaluation spans, indentation, vocabulary, and the editor core carried over from `py_code`. libdsp gains 5 tests (167 -> 172) for `dsp_code_split` and `dsp_builtin_name`; the latter compiles every builtin with its declared input count. `test_joy_lists` covers `joy_eval_keep`, including that nothing leaks into the next eval and that a definition survives 1000 uses across collections.

- 54 new tests (113 -> 167), plus `test_joy_lists` (list round trip, `map` on a pushed list, two 1M-sample lists across collections, accepted value types): graph slot hand-off and swap stress (run clean under ASan and TSan), params, header params (lookup, validation, re-declaration, loading), param reset, units, scoping, lexical lookup and shadowing, every new node, noise colour ordering, SVF at Q <= 0, prelude `scale`/`smoothstep`/`pluck`, `example_files_compile`, which loads the shipped `prelude.dsp` and `drums.dsp` together and compiles every definition, Euclidean onset positions and rotation, and drum voice level and decay.

### Docs

- `patchers/joy-max-demo.maxpat`: one patch per new feature group: Joy writing `dsp_graph~` code from a harmonic list, a Joy sequencer driving params, `pattr` presets, Joy-filled wavetables played by `wave` and `play`, six mc voices, and `joy~` with `graph` and buffer mode.

- `help/dsp_graph~.new.maxhelp` and `help/joy~.new.maxhelp`: copies of the help patches with an added column covering the new tokens, params and the `params` message. The `joy~` copy also updates the token list in `[p reference]`. Both copies have a "Header params" group (`def param`, a `def` that reads it, `undef`) and the `param freq default` and `resetparams` messages. The originals are unchanged. `README.md` documents header params and both reset messages.

- `help/joy~.new2.maxhelp` and `help/dsp_graph~.new.maxhelp`: the help in four tabs, each fitting one screen. `intro` has generators, stack ops, filters, inputs, multi-output, `let` and buffer mode; `advanced` has envelopes, band-limited oscillators, delays, feedback, comparisons, EQ and units; `defs` has functions, file loading, shadowing, params, header params and drums, which need their defs in the same `joy~`. Each example tab has its own `joy~` chain. `reference` groups messages, arguments, outlets, name lookup and (`joy~` only) buffer mode, and lists every DSP token with its inputs in stack order. `dsp_graph~` has no buffer mode, so its intro has the extra generator and `mix` examples instead.

- `patchers/dsp_cmds.txt` and `patchers/README.md`: entries 36-68 for the same examples, including drums.

- 28 new unit tests (82 -> 110 total): multi-name let (6), comparisons (1), svfnotch (1), delayf (2), line/ar envelopes (2), pink independence (1), noise independence (1), dust independence (1), hp1 (1), svflp/svfhp/svfbp attenuation (3), delay multi-sample (1), sah rising-edge (1), latch zero-hold (1), func body/name overflow (2), comparison folding (1), delay boundary (3: one-sample, near-max clamping for both `delay` and `delayf`).

## 0.2.0

### Added

- `dsp_graph~` external: standalone compiled DSP graph (no Joy dependency).

- Let bindings (`<expr> let <name>`): name a node and reuse it without re-evaluation.

- Feedback buses (`fbread1`-`fbread4`, `fbwrite1`-`fbwrite4`): one-block delay feedback paths.

- Constant folding: pure math expressions collapse to single constants at compile time.

- Generators: `sinosc`, `phasor`, `noise`, `pink`, `dust`, `tri`, `saw`, `pulse`.

- Envelope: `decay`.

- Filters: `onepole`, `hp1`, `lag`, `slew`, `svflp`, `svfhp`, `svfbp`, `biquad`.

- Utilities: `delay`, `sah`, `latch`.

- Stack ops: `dup`, `swap`, `pop`/`drop`, `over`, `rot`.

- Multi-output: N values on stack produce N outlet channels (max 8).

- Signal inputs: `in1`..`in8`.

## 0.1.0

### Added

- `joy~` external: Joy language DSP for Max/MSP.

- Dual mode: `perform` (Joy eval with DSP compile fast-path) and `dsp` (pure compiled graph).

- Double-buffered Joy output for lock-free audio thread reads.
