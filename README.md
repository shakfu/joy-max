# joy-max

Max/MSP externals for DSP programming with the Joy language and a compiled stack-based DSP graph.

## Externals

### joy~

Joy language DSP external. Dual mode operation:

- **`perform <expr>`** -- tries compiled DSP graph first, falls back to Joy interpreter (buffer mode).

- **`dsp <expr>`** -- compiles an RPN expression to a native DSP graph (no fallback, reports errors).

- **`bang`** -- re-evaluates the last perform expression.

- **`getbuf <name>`** / **`putbuf <name>`** -- copy a `buffer~` to and from the Joy stack. Other messages run as Joy and keep their results on the stack, so transforms compose across messages:

  ```text
  getbuf drums        -- push each channel as a list of floats, channel 1 deepest
  [0.5 *] map         -- Joy code on the top list
  putbuf drums        -- pop one list per channel (top = last channel) and write it back
  ```

  `putbuf` resizes the `buffer~` to the lists' length, and checks everything before it changes the stack or the buffer. Both are limited to 1M frames per channel. Values are lists, not Joy vectors: `map`, `vscale` and `v+` take lists.

### joy

Joy interpreter. A message runs as Joy; results stay on the stack and the top goes out the left outlet. `load <file>` runs a Joy file found by Max's file search.

### Joy attributes (`joy`, `joy~`)

| Attribute | Default | |
|-----------|---------|-|
| `@timeout` | `1000` | ms one evaluation may run before it stops with "time limit exceeded". `0` means no limit. The clock is read between Joy operations, so one builtin looping in C is not stopped. |
| `@stdlib` | `none` | `ini` loads `inilib.joy`; `basic` adds `agglib`, `seqlib` and `numlib`. `agglib` redefines the builtin `transpose`. Setting `none` takes effect at `reset` (`joy`) or in a new object (`joy~`). |

Unbounded recursion stops with "recursion too deep" instead of crashing Max. Joy's `include` and `libload` search the current directory, then the folders of files already included, then the patcher's folder, the package's `examples/`, the vendored `source/projects/joy/lib`, and `$HOME`. Warnings go to the Max console, not the error outlet.

### dsp_graph~

Standalone compiled DSP graph external (no Joy dependency). Any message is compiled as an RPN DSP expression.

```text
[dsp_graph~ 1 2]         -- 1 signal input, 2 signal outputs
440 sinosc 0.3 *         -- sine oscillator at 440 Hz, scaled to 0.3
in1 2000 0.707 svflp     -- SVF lowpass filter on input signal
```

### joy_code

In-patch editor with tree-sitter highlighting, for `joy`, `joy~` and `dsp_graph~`. `@dialect` picks the grammar: `joy` (statements end with `.`) or `dsp` (the RPN language below, one `def` per line). Opening a `.joy` or `.dsp` file sets it. Each evaluation sends `code <text>` with newlines and comments intact.

| Keys | Sends |
|------|-------|
| Shift-Return | the line |
| Cmd-Return | Joy: the items up to the next top-level `.`, so a `DEFINE` block goes whole. DSP: the `def` line, or the paragraph of expression lines |
| Cmd-Shift-Return | the document |

A selection always wins. The status bar shows the stack signature of the builtin at the caret, else the parse error on its line. Tab completes document names and builtins. The Joy builtins come from the interpreter's primitive table and the DSP builtins from libdsp, so new primitives appear without editing the editor. See `help/joy_code.maxhelp`.

The `code` message:

- `joy`: runs every statement, results kept on the stack. Text after the last `.` runs as if a `.` followed it. A definition resets the stack, as in Joy.
- `dsp_graph~`, `joy~`: `#` starts a comment anywhere on a line. `def` lines define; the other lines join into one expression, compiled as a message would be (`joy~`: as `perform`). Definitions apply only if every line succeeds. In `joy~`, a block with no `def` line that fails to compile as DSP runs as Joy, unchanged.

## DSP Expression Language

Stack-based RPN (reverse Polish notation). Values are pushed onto a stack; operators consume inputs and push results.

### Tokens

| Category | Tokens |
|----------|--------|
| Math | `+` `-` `*` `/` `pow` `min` `max` `mod` `clip` `mix`/`lerp` |
| Comparison | `gt` `lt` `gte` `lte` `eq` `neq` (output 1.0 or 0.0) |
| Unary | `neg` `abs` `sin` `cos` `tan` `atan` `tanh` `exp` `log` `sqrt` `wrap` `fold` `floor` `ceil` `round` `sign` `db2a` `a2db` `mtof` `ftom` |
| Binary | `atan2` (y x) `hypot` |
| Generators | `sinosc` `phasor` `syncphasor` `impulse` `noise` `pink` `brown` `dust` `tri` `saw` `pulse` `sawbl` `pulsebl` |
| Envelope | `decay` `line` `ar` `adsr` `follow` |
| Filters | `onepole` `hp1` `lag` `slew` `svflp` `svfhp` `svfbp` `svfnotch` `biquad` `peq` `lowshelf` `highshelf` `ladder` |
| Delay | `delay` `delayf` `delayc` `comb` `allpass` |
| Utilities | `sah` `latch` `counter` |
| Stack | `dup` `swap` `pop`/`drop` `over` `rot` `nip` `tuck` `dup2` |
| Feedback | `fbread1`-`fbread4` `fbwrite1`-`fbwrite4` |
| Bindings | `let <name>` or `let &#124; n1 n2 ... &#124;` |
| Params | `<number> param <name>` |
| Units | `sr` (sample rate) `ms` (milliseconds -> samples) |
| Inputs | `in1`..`in8` |

Signatures for the newer nodes (inputs in stack order):

| Token | Inputs | Notes |
|-------|--------|-------|
| `sawbl` | freq | PolyBLEP band-limited saw. `saw` stays naive for LFO and phase use. |
| `pulsebl` | freq duty | PolyBLEP band-limited pulse |
| `syncphasor` | freq trig | phasor reset to 0 on the trigger's rising edge |
| `impulse` | freq | 1.0 on the first sample of each period |
| `adsr` | gate attack decay sustain release | times in seconds, each the duration of its segment. Re-attacks from the current level. |
| `follow` | signal attack release | peak envelope follower, times in seconds |
| `peq` `lowshelf` `highshelf` | signal freq Q gain_db | RBJ cookbook biquads |
| `ladder` | signal freq res | 4-pole lowpass, tanh-saturated input; `res` near 1 self-oscillates |
| `comb` | signal delay fb damp | feedback comb, one-pole damping in the loop, delay in samples |
| `allpass` | signal delay gain | Schroeder allpass, delay in samples |
| `counter` | trig max | counts rising edges from 0, wraps at `max` (`max` < 1: no wrap) |

`comb` and `allpass` keep feedback inside the node, so the loop delay is exact to the sample. `fbread`/`fbwrite` loops are delayed by one signal vector. Feedback and allpass gains are clamped to +-0.999.

### Let Bindings

Bind stack values to names for reuse:

```text
440 sinosc let s  s s 0.3 * -- single name
440 110 200 let | d m c |  m sinosc d * c + sinosc -- multi-name
```

Multi-name `let` binds left-to-right from top of stack: in `let | a b c |`, `a` gets the top value, `b` the next, `c` the third.

Bindings shadow functions and builtins. A binding made inside a function body ends when the body ends, so functions can name their arguments with `let` without affecting the caller. Keywords (`let`, `param`, `sr`, `ms`, the stack words, `inN`, `fbreadN`, `fbwriteN`) cannot be rebound or redefined.

### Params

`<number> param <name>` declares a named parameter. It pushes the param and binds `<name>`. Change it at runtime without recompiling:

```text
440 param freq sinosc 0.3 param amp *
param freq 220            -- message to dsp_graph~ or joy~
param freq default        -- restore one param to its default
params                    -- list params: "param <name> <value>" on the info outlet
resetparams               -- restore every param to its default, then list them as params does
```

- Values change smoothly (10 ms one-pole), so there is no zipper noise.

- A recompile keeps a param's runtime value if its default text is unchanged. Editing the default resets it.

- Declaring the same name twice with the same default reuses one param.

- The name is local, like a `let` name: a `def` body cannot read its caller's inline param.

#### Header params

`def param <name> <number>` declares a param for every expression the object compiles. Any `def` body can read it by name. Put declarations at the top of a `.dsp` file:

```text
def param freq 440
def param cut 2000
def param amp 0.3
def voice freq sawbl cut 0.7 ladder amp *
```

Then `voice` compiles with no declaration in the expression.

- `params` lists header params even when the expression does not use them.

- Header params resolve last: a `let`, `def` or builtin of the same name wins. Declaring a param with a builtin's or a def's name is an error, and so is defining a def with a param's name.

- Re-declaring replaces the default. A value set with the `param` message survives the change; an unset param takes the new default on the next compile.

- Declarations take effect on the next compile, like `def`.

### Units

```text
sr                         -- sample rate
250 ms delay               -- 250 ms delay at any sample rate
sr 220 / delayf            -- one period of 220 Hz, in samples
```

### Functions

Define reusable operations that inline at compile time:

```text
def osc2 dup 1.003 * sinosc swap sinosc + 0.5 *
440 osc2 0.3 *
```

- `def <name> <body>` -- define a function

- `def param <name> <number>` -- declare a header param (see Params)

- `undef <name>` -- remove a function or header param

- `cleardef` -- remove all functions and header params

### File Loading

Load batches of function definitions from `.dsp` files:

```text
load prelude.dsp
```

Or as a constructor argument:

```text
[dsp_graph~ 1 2 prelude.dsp]
[joy~ 1 2 prelude.dsp]
```

`.dsp` file format:

```text
# comment lines start with #
def osc2 dup 1.003 * sinosc swap sinosc + 0.5 *
def double dup +
def softclip tanh
```

Files are resolved through the Max search path.

### Drums and Euclidean Sequencing

`examples/drums.dsp` defines a step clock, a Euclidean sequencer and eight drum voices. Load it with `load drums.dsp`, alongside `prelude.dsp` if you want both.

```text
120 4 clock let c                      -- 16th-note impulses at 120 BPM
c 16 4 0 euclid kick                   -- E(4,16): four on the floor
c 16 2 4 euclid snare +                -- E(2,16) rotated 4: beats 2 and 4
c 16 11 0 euclid hat 0.5 * +           -- E(11,16) hats
0.5 *
```

| Definition | Stack | Notes |
|------------|-------|-------|
| `clock` | bpm steps_per_beat | one impulse per step |
| `euclid` | clock steps pulses rotate | trigger on onset steps; `rotate` (0..steps) shifts the pattern later |
| `kick` `snare` `hat` `openhat` `clap` `cowbell` `rim` | trigger | audio, peak below 1.0 |
| `tom` | trigger freq | pitched tom |

`euclid` marks step i as an onset when `(i * pulses) mod steps < pulses`. Step 0 is an onset at rotation 0, so the result can be a rotation of the published form: `8 5 0 euclid` is `x.x.xx.x`, and `8 5 6 euclid` gives the cinquillo `x.xx.xx.`. Voices that share a clock with different `steps` give polymeters.

Drum voices expect single-sample triggers, as `clock` and `euclid` produce. The four-voice beat above uses 146 of the 256-node limit per expression.

### Multi-output

N values left on the stack produce N output channels (max 8):

```text
440 sinosc 0.3 * 443 sinosc 0.3 *    -- stereo detuned pair
```

### Comparison Ops

Signal-rate conditionals returning 1.0 or 0.0:

```text
in1 0.5 gt                -- gate: 1.0 when input > 0.5, else 0.0
in1 dup 0 lt 0 swap mix   -- half-wave rectifier (zero out negatives)
```

### Envelopes

```text
1 0.01 decay               -- triggered exponential decay (0.01s)
1 0.1 line                 -- triggered linear ramp 0->1 (0.1s)
1 0.01 0.1 ar              -- triggered attack/release (10ms atk, 100ms rel)
```

`line` ramps from 0 to 1 and stays. `ar` ramps up then back down to 0. Both trigger on the rising edge of the first input. `adsr` is gated: it holds the sustain level while the gate is above 0. Compose with `*` for amplitude shaping.

### Delay

```text
in1 4410 delay             -- integer sample delay (100ms at 44.1kHz)
in1 44.5 delayf            -- fractional delay with linear interpolation
```

All delays support up to ~4 seconds. Karplus-Strong with `comb`:

```text
1 impulse 0.002 decay noise *  sr 220 /  0.995 0.3 comb
```

### Constant Folding

Pure math subexpressions are folded to constants at compile time:

```text
69 mtof sinosc    -- 69 mtof folds to 440 at compile time
```

Comparison ops are also foldable: `3 5 lt` folds to `1` at compile time.

## Build

Requires the [Min-DevKit](https://github.com/Cycling74/min-devkit) (included as submodule).

```sh
make setup    # init submodules + symlink to Max Packages
make build    # cmake build
make test     # run unit tests
```

## License

See [LICENSE](LICENSE).
