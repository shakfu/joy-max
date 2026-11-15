# Changelog

## Unreleased

### Added

- **Named params**: `<number> param <name>` declares a parameter; the `param <name> <value>` message sets it without recompiling, smoothed over 10 ms. The `params` message sends `param <name> <value>` per param out the info outlet, in the same form the inlet accepts. Runtime values survive a recompile when the default text is unchanged. The message is `param`, not `set`, because `set` is a Joy word and `joy~` passes unknown messages to Joy.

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

- **Use-after-free on graph swap** (`dsp_graph~`, `joy~`): a new expression freed the old graph on the message thread while `perform64` could still be processing it. Both externals now hand graphs over through `dsp_graph_slot`. The audio thread increments an epoch counter before and after each block. The message thread frees a replaced graph once the epoch moves past the block in flight, so it waits at most one block. A plain busy flag starved the message thread when blocks ran back to back (15.8 ms worst case in the stress test, vs 0.04 ms with the epoch). A mutex `trylock` on the audio thread drops a block whenever the lock is contended.

- **SVF with Q <= 0**: `k = 1/q` became inf or negative, so `svfhp` and `svfnotch` output NaN at Q = 0, and a negative Q diverged. Q is now floored at 0.01.

- **Duplicate `fbwrite`**: two writers on one bus silently kept the last. This is now a compile error.

### Changed (breaking)

- **`let` is scoped to the function body.** A binding made inside a `def` used to leak to the caller and replace a same-named caller binding. It now ends with the body. Code that used a `def` to export a binding no longer compiles:

  ```text
  def mkosc 440 sinosc let osc
  mkosc osc osc +            -- before: compiles; now: unknown token 'osc'
  ```

  Migrate by leaving the value on the stack: `def mkosc 440 sinosc`, then `mkosc let osc osc osc +`.

- **Name lookup order** is now keywords, `let` bindings, `def`s, builtins. Before, builtins won, so `let sin` compiled but never resolved; now it shadows `sin`.

- **Keywords are reserved.** `let`, `param`, `sr`, `ms`, the stack words, `inN`, `fbreadN` and `fbwriteN` cannot be bound with `let` or defined with `def`. Before, this compiled and the name was unreachable.

- **`let` takes an identifier.** A single-name `let` must be followed by a name starting with a letter or `_`; `let +` is rejected.

### Changed

- **`pink`** uses Paul Kellet's refined filter instead of 3-row Voss-McCartney, which was only roughly -3 dB/octave.

- Filter coefficients (`onepole`, `hp1`, `lag`, SVF family, RBJ EQs, `ladder`, `follow`) are recomputed only when their control input changes, instead of every sample.

- **Pink noise instance isolation**: `pull_pink` used a `static long counter` shared across all instances. Counter moved to per-node state; RNG seed now varies per node index so multiple `pink` nodes produce independent output.

- **Noise/dust instance isolation**: `noise` and `dust` nodes shared hardcoded RNG seeds across all instances. Seeds now vary per node index (same golden-ratio scramble as `pink`).

- **Function definition overflow**: `dsp_func_define` now returns an error if name or body exceeds max length, instead of silently truncating via `strncpy`.

- **Stale `joy_tilde.c` comment**: `joy_tilde_dsp_msg` comment block updated to reflect the full current token set.

### Tests

- 38 new tests (113 -> 151): graph slot hand-off and swap stress (run clean under ASan and TSan), params, units, scoping and shadowing, every new node, noise colour ordering, SVF at Q <= 0, prelude `scale`/`smoothstep`/`pluck`, `example_files_compile`, which loads the shipped `prelude.dsp` and `drums.dsp` together and compiles every definition, Euclidean onset positions and rotation, and drum voice level and decay.

### Docs

- `help/dsp_graph~.new.maxhelp` and `help/joy~.new.maxhelp`: copies of the help patches with an added column covering the new tokens, params and the `params` message. The `joy~` copy also updates the token list in `[p reference]`. The originals are unchanged.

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
