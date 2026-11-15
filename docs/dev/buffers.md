# Max buffer~ access

Plan for reading and writing Max `buffer~` objects from joy-max.
Status: level 1 implemented (`getbuf`, `putbuf`); levels 2 and 3 proposed.

## Available APIs

Max SDK (`source/max-sdk-base/c74support/msp-includes/ext_buffer.h`):

| Function | Use |
|-|-|
| `buffer_ref_new(self, name)` | bind to a `buffer~` by name |
| `buffer_ref_getobject(ref)` | the bound buffer object, or NULL |
| `buffer_locksamples(buf)` / `buffer_unlocksamples(buf)` | access interleaved `float` samples; callable from either thread |
| `buffer_getframecount(buf)`, `buffer_getchannelcount(buf)` | size |
| `buffer_setdirty(buf)` | tell Max the contents changed |
| `buffer_ref_notify(...)` | forward resize and rebind notifications |

Joy: the public `joy.h` has no call to register a C builtin. `joy~` reaches
Joy internals through `source/projects/joy_core/joy_max_bridge.h` (stack
inspection, `joy_eval_string_keep`), but a new Joy word needs a hook in Joy.

## Levels

### 1. joy~ messages (message thread) -- implemented

Two messages that `joy~` handles before Joy sees them:

- `getbuf <name>` copies a `buffer~` onto the Joy stack, one list per channel.
- `putbuf <name>` pops one list or vector per channel and writes it into the buffer.

The Joy stack persists between messages, so transforms compose:

```text
getbuf drums
[0.5 *] map
putbuf drums
```

- Limit: these are not Joy words. They cannot appear inside a Joy
  definition or quotation.

Decisions:

- **Lists, not vectors.** Joy's list words reject native vectors:
  `v[1 2 3] [0.5 *] map` fails, and `vscale` reports "list needed".
  `vlinspace` returns a list too. `getbuf` pushes lists of floats.
- **Channels.** One list per channel, channel 1 deepest. This matches buffer
  mode, where stack values fill outlets from the left. `putbuf` pops one
  value per buffer channel, top = last channel, so `getbuf` then `putbuf`
  leaves the buffer unchanged.
- **Length.** `putbuf` resizes the `buffer~` with its `sizeinsamps` message.
  Truncating would cut a generated wavetable to the old size without notice.
  All lists must have the same length.
- **Size cap.** 1M frames per channel (`JOY_TILDE_MAX_BUF_LEN`), as for
  buffer mode.
- **Order of checks.** `putbuf` validates every value and copies it out
  before it resizes the buffer or pops the stack. A failure changes neither.
- **Locking.** Samples are copied under `buffer_locksamples`; Joy lists are
  built after the unlock, so the lock is held only for the copy.

Code: `joy_core/joy_lists.{h,c}` (no Max dependency, tested by
`test_joy_lists`) and the two handlers in `joy_tilde.c`. `jm_push_list`
builds from the tail: `newnode` keeps its `r` argument and a `LIST_` value
across a collection, so the build is safe without a reservation.
`ensure_capacity` makes it collect once instead of once per heap doubling
(5 collections for 1M samples without it).

### 2. Joy words (message thread)

`bufread` and `bufwrite` as Joy builtins:

```text
"drums" bufread [0.5 *] map "drums" bufwrite
```

- Needs a builtin registration hook in the vendored Joy, for example
  `joy_register_builtin(ctx, name, fn)`. That change belongs upstream, in
  the joy repo.
- The `joy~` side is the same code as level 1.

### 3. libdsp nodes (audio thread)

Nodes that read or write a buffer in real time. The name comes from the
next token, as for `param <name>`:

```text
<phase> peek <name>
<signal> <index> poke <name>
```

- libdsp has no Max dependency. The external passes a callback that
  resolves a name to a sample source.
- Lock the samples and read the frame count every block. A `buffer~` can
  be resized while the graph runs, and a length captured at compile time
  reads past the end of the new samples.
- Changes: new node types, the callback interface, tests with a fake
  buffer, and handling for resized and missing buffers. The largest of the
  three.

## Open questions

1. **Windows.** Level 1 copies whole buffers. A 10-minute stereo buffer at
   48 kHz exceeds the cap. A window form such as `getbuf drums 0 48000`
   would cover long buffers.
2. **Goal.** Offline processing in Joy (normalise, reverse, generate) needs
   only level 1. Live playback (granular, wavetable) needs level 3.
