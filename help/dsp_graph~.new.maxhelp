{
 "patcher": {
  "fileversion": 1,
  "appversion": {
   "major": 9,
   "minor": 2,
   "revision": 1,
   "architecture": "x64",
   "modernui": 1
  },
  "classnamespace": "box",
  "rect": [
   176.0,
   92.0,
   1260.0,
   774.0
  ],
  "boxes": [
   {
    "box": {
     "id": "obj-1",
     "maxclass": "scope~",
     "numinlets": 2,
     "numoutlets": 0,
     "patching_rect": [
      583.0,
      1154.0,
      345.0,
      111.5
     ]
    }
   },
   {
    "box": {
     "id": "obj-dac",
     "maxclass": "ezdac~",
     "numinlets": 2,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      1358.0,
      45.0,
      45.0
     ]
    }
   },
   {
    "box": {
     "fontface": 1,
     "fontsize": 16.0,
     "id": "obj-title",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      15.0,
      15.0,
      444.0,
      24.0
     ],
     "text": "dsp_graph~ - Compiled DSP graph external for Max/MSP"
    }
   },
   {
    "box": {
     "id": "obj-desc",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      15.0,
      45.0,
      653.0,
      20.0
     ],
     "text": "Compiles stack-based RPN expressions to a native DSP graph. No Joy dependency. Any message is a DSP expression."
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-gen",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      80.0,
      400.0,
      20.0
     ],
     "text": "Generators"
    }
   },
   {
    "box": {
     "id": "obj-sinosc",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      105.0,
      103.0,
      22.0
     ],
     "text": "440 sinosc 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-tri",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      148.0,
      105.0,
      76.0,
      22.0
     ],
     "text": "440 tri 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-saw",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      240.0,
      105.0,
      93.0,
      22.0
     ],
     "text": "440 saw 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-pulse",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      349.0,
      105.0,
      120.0,
      22.0
     ],
     "text": "440 0.5 pulse 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-noise",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      135.0,
      73.0,
      22.0
     ],
     "text": "noise 0.2 *"
    }
   },
   {
    "box": {
     "id": "obj-phasor",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      148.0,
      135.0,
      135.0,
      22.0
     ],
     "text": "100 phasor 2 * 1 - abs"
    }
   },
   {
    "box": {
     "id": "obj-pink",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      294.0,
      135.0,
      73.0,
      22.0
     ],
     "text": "pink 0.2 *"
    }
   },
   {
    "box": {
     "id": "obj-dust",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      383.0,
      135.0,
      114.0,
      22.0
     ],
     "text": "10 dust 0.1 decay"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-stack",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      170.0,
      400.0,
      20.0
     ],
     "text": "Stack ops & math"
    }
   },
   {
    "box": {
     "id": "obj-dup",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      195.0,
      137.0,
      22.0
     ],
     "text": "440 sinosc dup * 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-mtof",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      174.0,
      195.0,
      114.0,
      22.0
     ],
     "text": "69 mtof sinosc 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-mix",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      311.0,
      195.0,
      177.0,
      22.0
     ],
     "text": "440 sinosc 880 tri 0.5 mix 0.3 *"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-filter",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      230.0,
      400.0,
      20.0
     ],
     "text": "Filters"
    }
   },
   {
    "box": {
     "id": "obj-onepole",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      255.0,
      129.0,
      22.0
     ],
     "text": "noise 5000 onepole"
    }
   },
   {
    "box": {
     "id": "obj-hp1",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      167.0,
      255.0,
      97.0,
      22.0
     ],
     "text": "noise 200 hp1"
    }
   },
   {
    "box": {
     "id": "obj-lag",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      285.0,
      255.0,
      96.0,
      22.0
     ],
     "text": "noise 0.01 lag"
    }
   },
   {
    "box": {
     "id": "obj-svflp",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      285.0,
      138.0,
      22.0
     ],
     "text": "noise 2000 0.707 svflp"
    }
   },
   {
    "box": {
     "id": "obj-svfhp",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      170.0,
      285.0,
      147.0,
      22.0
     ],
     "text": "noise 2000 0.707 svfhp"
    }
   },
   {
    "box": {
     "id": "obj-svfbp",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      335.0,
      285.0,
      115.0,
      22.0
     ],
     "text": "noise 1000 5 svfbp"
    }
   },
   {
    "box": {
     "id": "obj-slew",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      315.0,
      173.0,
      22.0
     ],
     "text": "noise sign 0.001 0.01 slew"
    }
   },
   {
    "box": {
     "id": "obj-biquad",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      214.0,
      315.0,
      270.0,
      22.0
     ],
     "text": "noise 0.0675 0.135 0.0675 -1.143 0.413 biquad"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-delay",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      350.0,
      400.0,
      20.0
     ],
     "text": "Delay & utilities"
    }
   },
   {
    "box": {
     "id": "obj-delay",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      375.0,
      151.0,
      22.0
     ],
     "text": "440 sinosc 22050 delay"
    }
   },
   {
    "box": {
     "id": "obj-decay",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      184.0,
      375.0,
      183.0,
      22.0
     ],
     "text": "noise 10 dust 0.1 decay * 0.3 *"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-input",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      410.0,
      400.0,
      20.0
     ],
     "text": "Signal input processing"
    }
   },
   {
    "box": {
     "id": "obj-input1",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      435.0,
      61.0,
      22.0
     ],
     "text": "in1 0.5 *"
    }
   },
   {
    "box": {
     "id": "obj-input2",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      240.0,
      435.0,
      127.0,
      22.0
     ],
     "text": "in1 2000 0.707 svflp"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-multi",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      468.0,
      400.0,
      20.0
     ],
     "text": "Multi-output -- leave N values on stack for N channels"
    }
   },
   {
    "box": {
     "id": "obj-stereo",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      493.0,
      129.0,
      22.0
     ],
     "text": "440 sinosc dup 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-stereo-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      164.0,
      494.0,
      320.0,
      20.0
     ],
     "text": "2 values on stack -> output 1: full sine, output 2: 0.3x sine"
    }
   },
   {
    "box": {
     "id": "obj-stereo-detune",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      520.0,
      185.0,
      22.0
     ],
     "text": "440 sinosc 0.3 * 443 sinosc 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-stereo-detune-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      235.0,
      522.0,
      262.0,
      20.0
     ],
     "text": "stereo detuned pair -- L and R slightly different"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-fb",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      553.0,
      262.0,
      20.0
     ],
     "text": "Feedback (fbread/fbwrite) -- one-block delay"
    }
   },
   {
    "box": {
     "id": "obj-fb1",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      578.0,
      200.0,
      22.0
     ],
     "text": "440 fbread1 + sinosc dup fbwrite1"
    }
   },
   {
    "box": {
     "id": "obj-fb1-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      240.0,
      579.0,
      290.0,
      20.0
     ],
     "text": "feedback FM -- fbread1 modulates sinosc frequency"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-func",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      613.0,
      359.0,
      20.0
     ],
     "text": "Functions (def/undef/cleardef) -- reusable operation patterns"
    }
   },
   {
    "box": {
     "id": "obj-func-def",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      638.0,
      275.0,
      22.0
     ],
     "text": "def osc2 dup 1.003 * sinosc swap sinosc + 0.5 *"
    }
   },
   {
    "box": {
     "id": "obj-func-use",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      668.0,
      92.0,
      22.0
     ],
     "text": "440 osc2 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-func-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      128.0,
      668.0,
      279.0,
      20.0
     ],
     "text": "def persists -- define once, use in any expression"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-load",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      698.0,
      305.0,
      20.0
     ],
     "text": "File loading -- batch load definitions from .dsp files"
    }
   },
   {
    "box": {
     "id": "obj-load",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      723.0,
      103.0,
      22.0
     ],
     "text": "load prelude.dsp"
    }
   },
   {
    "box": {
     "id": "obj-load-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      134.0,
      724.0,
      459.0,
      20.0
     ],
     "text": "load file of def statements from Max search path (also works as 3rd constructor arg)"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-macro",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      758.0,
      224.0,
      20.0
     ],
     "text": "Let bindings -- name values for reuse"
    }
   },
   {
    "box": {
     "id": "obj-macro1",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      783.0,
      151.0,
      22.0
     ],
     "text": "440 sinosc let | s | s s 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-macro1-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      190.0,
      784.0,
      226.0,
      20.0
     ],
     "text": "let binding: s = sinosc, output full + 0.3x"
    }
   },
   {
    "box": {
     "id": "obj-multilet",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      813.0,
      305.0,
      22.0
     ],
     "text": "440 110 200 let | d m c | m sinosc d * c + sinosc 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-multilet-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      345.0,
      814.0,
      250.0,
      20.0
     ],
     "text": "multi-name let: bind 3 values at once"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-cmp",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      848.0,
      182.0,
      20.0
     ],
     "text": "Comparisons & conditionals"
    }
   },
   {
    "box": {
     "id": "obj-cmp1",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      873.0,
      182.0,
      22.0
     ],
     "text": "440 sinosc let | s | s 0 gt s * 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-cmp1-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      305.0,
      874.0,
      280.0,
      20.0
     ],
     "text": "half-wave rectifier: zero out negative samples"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-env",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      908.0,
      281.0,
      20.0
     ],
     "text": "Envelopes -- line (ramp 0->1), ar (attack/release)"
    }
   },
   {
    "box": {
     "id": "obj-line",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      933.0,
      175.0,
      22.0
     ],
     "text": "440 sinosc 1 0.5 line * 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-line-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      222.0,
      934.0,
      148.0,
      20.0
     ],
     "text": "line: triggered 0.5s fade-in"
    }
   },
   {
    "box": {
     "id": "obj-ar",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      963.0,
      191.0,
      22.0
     ],
     "text": "440 sinosc 1 0.01 0.2 ar * 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-ar-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      235.0,
      964.0,
      181.0,
      20.0
     ],
     "text": "ar: 10ms attack, 200ms release"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-newdelay",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      30.0,
      998.0,
      182.0,
      20.0
     ],
     "text": "Fractional delay & notch filter"
    }
   },
   {
    "box": {
     "id": "obj-delayf",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      1023.0,
      340.0,
      22.0
     ],
     "text": "440 sinosc let s s s 0.3 sinosc 20 * 40 + delayf + 0.5 *"
    }
   },
   {
    "box": {
     "id": "obj-delayf-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      380.0,
      1024.0,
      213.0,
      20.0
     ],
     "text": "delayf: flanger effect (fractional delay)"
    }
   },
   {
    "box": {
     "id": "obj-svfnotch",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      30.0,
      1053.0,
      175.0,
      22.0
     ],
     "text": "noise 1000 5 svfnotch 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-svfnotch-comment",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      215.0,
      1054.0,
      280.0,
      20.0
     ],
     "text": "svfnotch: band-reject (notch) filter"
    }
   },
   {
    "box": {
     "id": "obj-stop",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      134.0,
      1090.0,
      50.0,
      22.0
     ],
     "text": "stop"
    }
   },
   {
    "box": {
     "id": "obj-status",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      199.0,
      1090.0,
      55.0,
      22.0
     ],
     "text": "status"
    }
   },
   {
    "box": {
     "id": "obj-cycle",
     "maxclass": "newobj",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      "signal"
     ],
     "patching_rect": [
      30.0,
      1090.0,
      66.0,
      22.0
     ],
     "text": "cycle~ 220"
    }
   },
   {
    "box": {
     "id": "obj-dg",
     "maxclass": "newobj",
     "numinlets": 1,
     "numoutlets": 3,
     "outlettype": [
      "signal",
      "signal",
      ""
     ],
     "patching_rect": [
      30.0,
      1135.0,
      92.0,
      22.0
     ],
     "text": "dsp_graph~ 1 2"
    }
   },
   {
    "box": {
     "id": "obj-gain",
     "maxclass": "gain~",
     "multichannelvariant": 0,
     "numinlets": 1,
     "numoutlets": 2,
     "outlettype": [
      "signal",
      ""
     ],
     "parameter_enable": 0,
     "patching_rect": [
      30.0,
      1180.0,
      29.0,
      150.0
     ]
    }
   },
   {
    "box": {
     "id": "obj-gain2",
     "maxclass": "gain~",
     "multichannelvariant": 0,
     "numinlets": 1,
     "numoutlets": 2,
     "outlettype": [
      "signal",
      ""
     ],
     "parameter_enable": 0,
     "patching_rect": [
      85.0,
      1180.0,
      29.0,
      150.0
     ]
    }
   },
   {
    "box": {
     "id": "obj-info",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      273.0,
      1090.0,
      200.0,
      22.0
     ]
    }
   },
   {
    "box": {
     "id": "obj-info-label",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      265.0,
      1116.0,
      100.0,
      20.0
     ],
     "text": "info outlet"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-ref",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      125.0,
      1142.0,
      300.0,
      20.0
     ],
     "text": "Reference:"
    }
   },
   {
    "box": {
     "id": "obj-ref0",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      140.0,
      1167.0,
      424.0,
      20.0
     ],
     "text": "<expr> - any message compiles and runs an RPN DSP expression"
    }
   },
   {
    "box": {
     "id": "obj-ref1",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      140.0,
      1187.0,
      424.0,
      20.0
     ],
     "text": "stop - silence output and free graph"
    }
   },
   {
    "box": {
     "id": "obj-ref-load",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      140.0,
      1207.0,
      424.0,
      20.0
     ],
     "text": "load <filename> - load .dsp file of def statements (also as 3rd constructor arg)"
    }
   },
   {
    "box": {
     "id": "obj-ref3",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      140.0,
      1227.0,
      424.0,
      20.0
     ],
     "text": "status - post info to Max console and info outlet"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-section-tokens",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      125.0,
      1292.0,
      400.0,
      20.0
     ],
     "text": "DSP expression tokens:"
    }
   },
   {
    "box": {
     "id": "obj-tok0",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      140.0,
      1315.0,
      1150.0,
      20.0
     ],
     "text": "math: + - * / pow min max mod clip mix/lerp atan2 hypot | cmp: gt lt gte lte eq neq | unary: neg abs sin cos tan atan tanh exp log sqrt wrap fold floor ceil round sign db2a a2db mtof ftom"
    }
   },
   {
    "box": {
     "id": "obj-tok1",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      140.0,
      1335.0,
      1150.0,
      20.0
     ],
     "text": "gen: sinosc phasor syncphasor impulse noise pink brown dust tri saw pulse sawbl pulsebl | env: decay line ar adsr follow | filt: onepole hp1 lag slew svflp svfhp svfbp svfnotch biquad peq lowshelf highshelf ladder"
    }
   },
   {
    "box": {
     "id": "obj-tok2",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      140.0,
      1355.0,
      1150.0,
      20.0
     ],
     "text": "delay: delay delayf delayc comb allpass | util: sah latch counter | stack: dup swap pop over rot nip tuck dup2 | fb: fbread1-4 fbwrite1-4 | bind: let <name> or let | n1 n2 | | func: def undef cleardef"
    }
   },
   {
    "box": {
     "id": "obj-tok3",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      140.0,
      1375.0,
      1350.0,
      20.0
     ],
     "text": "inputs: in1..in8, numbers | params: <number> param <name>, def param <name> <number> | units: sr, <x> ms | Multi-output: N stack values -> N outlets | Args: dsp_graph~ <num_in> <num_out> [file.dsp] (default 1 1, max 8)"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-new-sec1",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      640.0,
      80.0,
      560.0,
      20.0
     ],
     "text": "Band-limited and synced oscillators"
    }
   },
   {
    "box": {
     "id": "obj-new-msg2",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      105.0,
      111.5,
      22.0
     ],
     "text": "440 sawbl 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note2",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      761.5,
      106.0,
      448.5,
      20.0
     ],
     "text": "PolyBLEP saw: compare with 440 saw at high pitch"
    }
   },
   {
    "box": {
     "id": "obj-new-msg3",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      135.0,
      150.5,
      22.0
     ],
     "text": "440 0.3 pulsebl 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note3",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      800.5,
      136.0,
      409.5,
      20.0
     ],
     "text": "PolyBLEP pulse, 30% duty"
    }
   },
   {
    "box": {
     "id": "obj-new-msg4",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      165.0,
      274.0,
      22.0
     ],
     "text": "330 110 impulse syncphasor 2 * 1 - 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note4",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      924.0,
      166.0,
      286.0,
      20.0
     ],
     "text": "hard sync: 330 Hz saw reset at 110 Hz"
    }
   },
   {
    "box": {
     "id": "obj-new-msg5",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      195.0,
      267.5,
      22.0
     ],
     "text": "4 impulse 0.05 decay 880 sinosc * 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note5",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      917.5,
      196.0,
      292.5,
      20.0
     ],
     "text": "impulse: 4 clicks per second"
    }
   },
   {
    "box": {
     "id": "obj-new-msg6",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      225.0,
      85.5,
      22.0
     ],
     "text": "brown 0.5 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note6",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      735.5,
      226.0,
      474.5,
      20.0
     ],
     "text": "brown noise (-6 dB/oct); pink now -3 dB/oct"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-new-sec7",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      640.0,
      263.0,
      560.0,
      20.0
     ],
     "text": "Envelopes -- adsr (gated), follow (envelope follower)"
    }
   },
   {
    "box": {
     "id": "obj-new-msg8",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      288.0,
      371.5,
      22.0
     ],
     "text": "2 phasor 0.5 lt 0.01 0.1 0.6 0.3 adsr 220 sawbl * 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note8",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1021.5,
      289.0,
      188.5,
      20.0
     ],
     "text": "gate at 2 Hz: a 10ms d 100ms s 0.6 r 300ms"
    }
   },
   {
    "box": {
     "id": "obj-new-msg9",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      318.0,
      144.0,
      22.0
     ],
     "text": "in1 0.005 0.2 follow"
    }
   },
   {
    "box": {
     "id": "obj-new-note9",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      794.0,
      319.0,
      416.0,
      20.0
     ],
     "text": "peak envelope of in1"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-new-sec10",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      640.0,
      356.0,
      560.0,
      20.0
     ],
     "text": "Sample-accurate feedback -- comb, allpass"
    }
   },
   {
    "box": {
     "id": "obj-new-msg11",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      381.0,
      397.5,
      22.0
     ],
     "text": "2 impulse 0.002 decay noise * sr 220 / 0.995 0.3 comb 0.5 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note11",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1047.5,
      382.0,
      162.5,
      20.0
     ],
     "text": "Karplus-Strong pluck at 220 Hz"
    }
   },
   {
    "box": {
     "id": "obj-new-msg12",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      411.0,
      430.0,
      22.0
     ],
     "text": "10 dust 0.05 decay noise * 113 0.6 allpass 337 0.6 allpass 0.5 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note12",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1080.0,
      412.0,
      130.0,
      20.0
     ],
     "text": "allpass diffusion of noise bursts"
    }
   },
   {
    "box": {
     "id": "obj-new-msg13",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      441.0,
      345.5,
      22.0
     ],
     "text": "noise 0.1 * 0.3 sinosc 40 * 60 + 0.9 0.2 comb 0.2 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note13",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      995.5,
      442.0,
      214.5,
      20.0
     ],
     "text": "swept comb: fb 0.9, damp 0.2"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-new-sec14",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      640.0,
      479.0,
      560.0,
      20.0
     ],
     "text": "EQ and ladder filter"
    }
   },
   {
    "box": {
     "id": "obj-new-msg15",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      504.0,
      176.5,
      22.0
     ],
     "text": "noise 0.2 * 1000 2 12 peq"
    }
   },
   {
    "box": {
     "id": "obj-new-note15",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      826.5,
      505.0,
      383.5,
      20.0
     ],
     "text": "peaking EQ: +12 dB at 1 kHz"
    }
   },
   {
    "box": {
     "id": "obj-new-msg16",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      534.0,
      235.0,
      22.0
     ],
     "text": "noise 0.2 * 300 0.707 -18 lowshelf"
    }
   },
   {
    "box": {
     "id": "obj-new-note16",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      885.0,
      535.0,
      325.0,
      20.0
     ],
     "text": "low shelf: -18 dB below 300 Hz"
    }
   },
   {
    "box": {
     "id": "obj-new-msg17",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      564.0,
      241.5,
      22.0
     ],
     "text": "noise 0.1 * 4000 0.707 12 highshelf"
    }
   },
   {
    "box": {
     "id": "obj-new-note17",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      891.5,
      565.0,
      318.5,
      20.0
     ],
     "text": "high shelf: +12 dB above 4 kHz"
    }
   },
   {
    "box": {
     "id": "obj-new-msg18",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      594.0,
      345.5,
      22.0
     ],
     "text": "110 sawbl 0.2 sinosc 1500 * 2000 + 0.8 ladder 0.5 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note18",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      995.5,
      595.0,
      214.5,
      20.0
     ],
     "text": "ladder lowpass, swept, res 0.8"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-new-sec19",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      640.0,
      632.0,
      560.0,
      20.0
     ],
     "text": "Params -- change values without recompiling"
    }
   },
   {
    "box": {
     "id": "obj-new-msg20",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      657.0,
      417.0,
      22.0
     ],
     "text": "440 param freq sawbl 2000 param cut 0.7 ladder 0.3 param amp *"
    }
   },
   {
    "box": {
     "id": "obj-new-note20",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1067.0,
      658.0,
      143.0,
      20.0
     ],
     "text": "declare params with defaults"
    }
   },
   {
    "box": {
     "id": "obj-new-msg21",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      687.0,
      105.0,
      22.0
     ],
     "text": "param freq 220"
    }
   },
   {
    "box": {
     "id": "obj-new-note21",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      755.0,
      688.0,
      455.0,
      20.0
     ],
     "text": "set one param (smoothed over 10 ms)"
    }
   },
   {
    "box": {
     "id": "obj-new-msg22",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      717.0,
      98.5,
      22.0
     ],
     "text": "param amp 0.1"
    }
   },
   {
    "box": {
     "format": 6,
     "id": "obj-new-num23",
     "maxclass": "flonum",
     "numinlets": 1,
     "numoutlets": 2,
     "outlettype": [
      "",
      "bang"
     ],
     "parameter_enable": 0,
     "patching_rect": [
      640.0,
      747.0,
      60.0,
      22.0
     ]
    }
   },
   {
    "box": {
     "id": "obj-new-msg24",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      777.0,
      92.0,
      22.0
     ],
     "text": "param cut $1"
    }
   },
   {
    "box": {
     "id": "obj-new-note24",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      742.0,
      778.0,
      468.0,
      20.0
     ],
     "text": "drive a param from a number box"
    }
   },
   {
    "box": {
     "id": "obj-new-msg25",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      807.0,
      53.0,
      22.0
     ],
     "text": "params"
    }
   },
   {
    "box": {
     "id": "obj-new-note25",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      703.0,
      808.0,
      507.0,
      20.0
     ],
     "text": "list params -> info outlet and Max console"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-new-sec26",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      640.0,
      845.0,
      560.0,
      20.0
     ],
     "text": "Units, counter, stack words"
    }
   },
   {
    "box": {
     "id": "obj-new-msg27",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      870.0,
      280.5,
      22.0
     ],
     "text": "440 sinosc let s s s 250 ms delay + 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note27",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      930.5,
      871.0,
      279.5,
      20.0
     ],
     "text": "ms: 250 ms echo at any sample rate"
    }
   },
   {
    "box": {
     "id": "obj-new-msg28",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      900.0,
      306.5,
      22.0
     ],
     "text": "4 impulse 4 counter 5 * 57 + mtof sawbl 0.2 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note28",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      956.5,
      901.0,
      253.5,
      20.0
     ],
     "text": "counter: 4-step arpeggio"
    }
   },
   {
    "box": {
     "id": "obj-new-msg29",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      930.0,
      248.0,
      22.0
     ],
     "text": "440 sinosc 660 sinosc tuck * + 0.2 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note29",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      898.0,
      931.0,
      312.0,
      20.0
     ],
     "text": "tuck: a b -> b a b"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-new-sec30",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      640.0,
      968.0,
      560.0,
      20.0
     ],
     "text": "Shadowing builtins"
    }
   },
   {
    "box": {
     "id": "obj-new-msg31",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      993.0,
      98.5,
      22.0
     ],
     "text": "def saw sawbl"
    }
   },
   {
    "box": {
     "id": "obj-new-note31",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      748.5,
      994.0,
      461.5,
      20.0
     ],
     "text": "defs shadow builtins: saw is now band-limited"
    }
   },
   {
    "box": {
     "id": "obj-new-msg32",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      1023.0,
      72.5,
      22.0
     ],
     "text": "undef saw"
    }
   },
   {
    "box": {
     "id": "obj-new-note32",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      722.5,
      1024.0,
      487.5,
      20.0
     ],
     "text": "restore the builtin saw"
    }
   },
   {
    "box": {
     "fontface": 1,
     "id": "obj-new-sec33",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      640.0,
      1214.0,
      560.0,
      20.0
     ],
     "text": "Drums and Euclidean sequencing -- load drums.dsp first"
    }
   },
   {
    "box": {
     "id": "obj-new-msg34",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      1239.0,
      105.0,
      22.0
     ],
     "text": "load drums.dsp"
    }
   },
   {
    "box": {
     "id": "obj-new-note34",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      755.0,
      1240.0,
      455.0,
      20.0
     ],
     "text": "clock euclid kick snare hat openhat clap tom cowbell rim"
    }
   },
   {
    "box": {
     "id": "obj-new-msg35",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      1269.0,
      144.0,
      22.0
     ],
     "text": "2 impulse kick 0.8 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note35",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      794.0,
      1270.0,
      416.0,
      20.0
     ],
     "text": "one voice: trigger -> audio (try snare hat clap cowbell rim)"
    }
   },
   {
    "box": {
     "id": "obj-new-msg36",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      1299.0,
      163.5,
      22.0
     ],
     "text": "2 impulse 140 tom 0.8 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note36",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      813.5,
      1300.0,
      396.5,
      20.0
     ],
     "text": "tom takes trigger and pitch"
    }
   },
   {
    "box": {
     "id": "obj-new-msg37",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      1329.0,
      833.0,
      22.0
     ],
     "text": "120 4 clock let c c 16 4 0 euclid kick c 16 2 4 euclid snare + c 16 11 0 euclid hat 0.5 * + c 16 3 2 euclid clap 0.5 * + 0.5 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note37",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1483.0,
      1330.0,
      -273.0,
      20.0
     ],
     "text": "kick E(4,16), snare E(2,16) rotated 4, hats E(11,16), clap E(3,16)"
    }
   },
   {
    "box": {
     "id": "obj-new-msg38",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      1359.0,
      690.0,
      22.0
     ],
     "text": "120 4 clock let c c 16 5 0 euclid kick c 12 7 0 euclid hat 0.5 * + c 10 3 0 euclid 180 tom 0.6 * + 0.5 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note38",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      1340.0,
      1360.0,
      -130.0,
      20.0
     ],
     "text": "polymeter: 16, 12 and 10 step cycles on one clock"
    }
   },
   {
    "box": {
     "id": "obj-new-msg39",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      1389.0,
      261.0,
      22.0
     ],
     "text": "150 4 clock 8 5 6 euclid cowbell 0.6 *"
    }
   },
   {
    "box": {
     "id": "obj-new-note39",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      911.0,
      1390.0,
      299.0,
      20.0
     ],
     "text": "cinquillo E(5,8) at 150 BPM"
    }
   },
   {
    "box": {
     "id": "obj-new-ref0",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      140.0,
      1247.0,
      424.0,
      20.0
     ],
     "text": "param <name> <value> | default - set or restore one param"
    }
   },
   {
    "box": {
     "id": "obj-new-ref1",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      140.0,
      1267.0,
      482.0,
      20.0
     ],
     "text": "params - list params on the info outlet | resetparams - restore defaults"
    }
   },
   {
    "box": {
     "id": "obj-hp-sec",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      640.0,
      1061.0,
      560.0,
      20.0
     ],
     "text": "Header params (def param) -- declared once, read by any def body"
    }
   },
   {
    "box": {
     "id": "obj-hp-msg0",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      1086.0,
      131.0,
      22.0
     ],
     "text": "def param freq 440"
    }
   },
   {
    "box": {
     "id": "obj-hp-note0",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      781.0,
      1087.0,
      429.0,
      20.0
     ],
     "text": "declare a header param: every expression has it"
    }
   },
   {
    "box": {
     "id": "obj-hp-msg1",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      1116.0,
      287.0,
      22.0
     ],
     "text": "def voice freq sawbl 1500 0.7 ladder 0.3 *"
    }
   },
   {
    "box": {
     "id": "obj-hp-note1",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      937.0,
      1117.0,
      273.0,
      20.0
     ],
     "text": "a def body reads freq by name"
    }
   },
   {
    "box": {
     "id": "obj-hp-msg2",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      1146.0,
      46.5,
      22.0
     ],
     "text": "voice"
    }
   },
   {
    "box": {
     "id": "obj-hp-note2",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      696.5,
      1147.0,
      513.5,
      20.0
     ],
     "text": "no declaration in the expression; param freq 220 still sets it"
    }
   },
   {
    "box": {
     "id": "obj-hp-msg3",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      640.0,
      1176.0,
      79.0,
      22.0
     ],
     "text": "undef freq"
    }
   },
   {
    "box": {
     "id": "obj-hp-note3",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      729.0,
      1177.0,
      481.0,
      20.0
     ],
     "text": "remove it (cleardef removes all defs and params)"
    }
   },
   {
    "box": {
     "id": "obj-rp-msg",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      758.5,
      717.0,
      85.5,
      22.0
     ],
     "text": "resetparams"
    }
   },
   {
    "box": {
     "id": "obj-rp-note",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      854.0,
      718.0,
      356.0,
      20.0
     ],
     "text": "restore every param to its default (smoothed)"
    }
   },
   {
    "box": {
     "id": "obj-pd-msg",
     "maxclass": "message",
     "numinlets": 2,
     "numoutlets": 1,
     "outlettype": [
      ""
     ],
     "patching_rect": [
      720.0,
      747.0,
      131.0,
      22.0
     ],
     "text": "param freq default"
    }
   },
   {
    "box": {
     "id": "obj-pd-note",
     "maxclass": "comment",
     "numinlets": 1,
     "numoutlets": 0,
     "patching_rect": [
      861.0,
      748.0,
      349.0,
      20.0
     ],
     "text": "restore one param to its default"
    }
   }
  ],
  "lines": [
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-ar",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-biquad",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-cmp1",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "source": [
      "obj-cycle",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-decay",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-delay",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-delayf",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-1",
      0
     ],
     "order": 0,
     "source": [
      "obj-dg",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-gain",
      0
     ],
     "order": 1,
     "source": [
      "obj-dg",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-gain2",
      0
     ],
     "source": [
      "obj-dg",
      1
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-info",
      1
     ],
     "source": [
      "obj-dg",
      2
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-dup",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-dust",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-fb1",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-func-def",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-func-use",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dac",
      0
     ],
     "source": [
      "obj-gain",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dac",
      1
     ],
     "source": [
      "obj-gain2",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-hp1",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-input1",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-input2",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-lag",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-line",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-load",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-macro1",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-mix",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-mtof",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-multilet",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-noise",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-onepole",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-phasor",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-pink",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-pulse",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-saw",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-sinosc",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-slew",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "source": [
      "obj-status",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-stereo",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-stereo-detune",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "source": [
      "obj-stop",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-svfbp",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-svfhp",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-svflp",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-svfnotch",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-tri",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg2",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg3",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg4",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg5",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg6",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg8",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg9",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg11",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg12",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg13",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg15",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg16",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg17",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg18",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg20",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg21",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg22",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg24",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-new-msg24",
      0
     ],
     "source": [
      "obj-new-num23",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg25",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg27",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg28",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg29",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg31",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg32",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg34",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg35",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg36",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg37",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg38",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-new-msg39",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-hp-msg0",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-hp-msg1",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-hp-msg2",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-hp-msg3",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-rp-msg",
      0
     ]
    }
   },
   {
    "patchline": {
     "destination": [
      "obj-dg",
      0
     ],
     "hidden": 1,
     "source": [
      "obj-pd-msg",
      0
     ]
    }
   }
  ],
  "autosave": 0
 }
}