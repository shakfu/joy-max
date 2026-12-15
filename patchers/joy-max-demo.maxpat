{
    "patcher": {
        "fileversion": 1,
        "appversion": {
            "major": 9,
            "minor": 2,
            "revision": 2,
            "architecture": "x64",
            "modernui": 1
        },
        "classnamespace": "box",
        "rect": [ 100.0, 100.0, 1420.0, 1000.0 ],
        "autosave": 0,
        "boxes": [
            {
                "box": {
                    "id": "obj-1",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 8.0, 900.0, 20.0 ],
                    "text": "joy-max demo: Joy drives DSP, buffers, mc voices, presets. Turn audio on, then click down each column.",
                    "fontface": 1
                }
            },
            {
                "box": {
                    "id": "obj-2",
                    "maxclass": "ezdac~",
                    "numinlets": 2,
                    "numoutlets": 0,
                    "patching_rect": [ 1340.0, 8.0, 45.0, 45.0 ]
                }
            },
            {
                "box": {
                    "id": "obj-3",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 40.0, 640.0, 20.0 ],
                    "text": "1. Joy writes DSP code. The editor's definitions load with the patch (joy_code @autorun 1).",
                    "fontface": 1
                }
            },
            {
                "box": {
                    "id": "obj-4",
                    "maxclass": "joy_code",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "patching_rect": [ 20.0, 65.0, 620.0, 235.0 ],
                    "outlettype": [ "" ],
                    "joy_code_text": "# Definitions for this demo. Cmd-Shift-Return sends them again.\nDEFINE\n    # harmonic n -> [<110n> sinosc <1/n> * +]\n    partial == dup 110.0 * [sinosc] cons\n               swap 1.0 swap / [* +] cons concat ;\n    # [n1 n2 ...] -> [code 0 [partial] ... 0.15 *]; send flattens it\n    additive == [partial] map 0 swap cons [0.15 *] concat ;\n    organ == additive [code] swap concat [synth] send ;\n    # a random note from a scale; fill puts its value in place of $note\n    scale == [57 60 62 64 67 69 72 74] ;\n    choose == rand abs over size rem at ;\n    note == scale choose ;\n    next == [param note $note] fill [lead] send .\n",
                    "joy_code_caret": 0,
                    "joy_code_scroll": 0.0,
                    "autorun": 1,
                    "dialect": "joy",
                    "file": "",
                    "snippets": ""
                }
            },
            {
                "box": {
                    "id": "obj-5",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "patching_rect": [ 20.0, 420.0, 120.0, 22.0 ],
                    "outlettype": [ "", "" ],
                    "text": "joy"
                }
            },
            {
                "box": {
                    "id": "obj-6",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 20.0, 455.0, 80.0, 22.0 ],
                    "text": "print joy"
                }
            },
            {
                "box": {
                    "id": "obj-7",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 110.0, 455.0, 100.0, 22.0 ],
                    "text": "print joy-err"
                }
            },
            {
                "box": {
                    "id": "obj-8",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 20.0, 310.0, 200.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "[1 2 3 4 5 6] organ"
                }
            },
            {
                "box": {
                    "id": "obj-9",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 230.0, 310.0, 200.0, 22.0 ],
                    "text": "all harmonics: bright"
                }
            },
            {
                "box": {
                    "id": "obj-10",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 20.0, 340.0, 200.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "[1 3 5 7 9] organ"
                }
            },
            {
                "box": {
                    "id": "obj-11",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 230.0, 340.0, 200.0, 22.0 ],
                    "text": "odd harmonics: hollow"
                }
            },
            {
                "box": {
                    "id": "obj-12",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 20.0, 370.0, 200.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "[1 2 4 8] organ"
                }
            },
            {
                "box": {
                    "id": "obj-13",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 230.0, 370.0, 200.0, 22.0 ],
                    "text": "octaves"
                }
            },
            {
                "box": {
                    "id": "obj-14",
                    "maxclass": "newobj",
                    "numinlets": 0,
                    "numoutlets": 1,
                    "patching_rect": [ 450.0, 330.0, 60.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "r synth"
                }
            },
            {
                "box": {
                    "id": "obj-15",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "patching_rect": [ 450.0, 365.0, 190.0, 22.0 ],
                    "outlettype": [ "signal", "" ],
                    "text": "dsp_graph~ 1 1 @embed 1"
                }
            },
            {
                "box": {
                    "id": "obj-16",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 520.0, 330.0, 40.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "stop"
                }
            },
            {
                "box": {
                    "id": "obj-17",
                    "maxclass": "newobj",
                    "numinlets": 2,
                    "numoutlets": 0,
                    "patching_rect": [ 450.0, 400.0, 50.0, 22.0 ],
                    "text": "dac~"
                }
            },
            {
                "box": {
                    "id": "obj-18",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 450.0, 425.0, 200.0, 34.0 ],
                    "text": "@embed 1: the last graph is saved with the patch"
                }
            },
            {
                "box": {
                    "id": "obj-19",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 500.0, 640.0, 20.0 ],
                    "text": "2. A sequencer in Joy: each tick runs next, which sends param note to the lead. Safe with Overdrive on.",
                    "fontface": 1
                }
            },
            {
                "box": {
                    "id": "obj-20",
                    "maxclass": "toggle",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "patching_rect": [ 20.0, 530.0, 22.0, 22.0 ],
                    "outlettype": [ "int" ],
                    "parameter_enable": 0
                }
            },
            {
                "box": {
                    "id": "obj-21",
                    "maxclass": "newobj",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 50.0, 530.0, 75.0, 22.0 ],
                    "outlettype": [ "bang" ],
                    "text": "metro 125"
                }
            },
            {
                "box": {
                    "id": "obj-22",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 135.0, 530.0, 40.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "next"
                }
            },
            {
                "box": {
                    "id": "obj-23",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 185.0, 530.0, 200.0, 20.0 ],
                    "text": "<- start the sequencer"
                }
            },
            {
                "box": {
                    "id": "obj-24",
                    "maxclass": "newobj",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 390.0, 530.0, 45.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "* 0.2"
                }
            },
            {
                "box": {
                    "id": "obj-25",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "patching_rect": [ 445.0, 530.0, 110.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "prepend param amp"
                }
            },
            {
                "box": {
                    "id": "obj-26",
                    "maxclass": "newobj",
                    "numinlets": 0,
                    "numoutlets": 1,
                    "patching_rect": [ 20.0, 640.0, 60.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "r lead"
                }
            },
            {
                "box": {
                    "id": "obj-27",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "patching_rect": [ 20.0, 680.0, 200.0, 22.0 ],
                    "outlettype": [ "signal", "" ],
                    "text": "dsp_graph~ 1 1",
                    "varname": "lead"
                }
            },
            {
                "box": {
                    "id": "obj-28",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 20.0, 565.0, 400.0, 35.0 ],
                    "outlettype": [ "" ],
                    "text": "57 param note mtof 0.5 pulsebl 2000 param cut 0.6 ladder 8 phasor 0.3 lt 0.005 0.1 0.3 0.1 adsr * 0 param amp *"
                }
            },
            {
                "box": {
                    "id": "obj-29",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 430.0, 565.0, 220.0, 35.0 ],
                    "text": "the lead voice, loaded on open; amp starts at 0, the toggle sets it to 0.2"
                }
            },
            {
                "box": {
                    "id": "obj-30",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "patching_rect": [ 90.0, 640.0, 60.0, 22.0 ],
                    "outlettype": [ "bang" ],
                    "text": "loadbang"
                }
            },
            {
                "box": {
                    "id": "obj-31",
                    "maxclass": "newobj",
                    "numinlets": 2,
                    "numoutlets": 0,
                    "patching_rect": [ 20.0, 715.0, 50.0, 22.0 ],
                    "text": "dac~"
                }
            },
            {
                "box": {
                    "id": "obj-32",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 120.0, 715.0, 80.0, 22.0 ],
                    "text": "print lead"
                }
            },
            {
                "box": {
                    "id": "obj-33",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 250.0, 640.0, 100.0, 20.0 ],
                    "text": "param cut"
                }
            },
            {
                "box": {
                    "id": "obj-34",
                    "maxclass": "flonum",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "patching_rect": [ 250.0, 660.0, 60.0, 22.0 ],
                    "outlettype": [ "", "bang" ],
                    "minimum": 200.0,
                    "maximum": 8000.0,
                    "parameter_enable": 0
                }
            },
            {
                "box": {
                    "id": "obj-35",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "patching_rect": [ 250.0, 690.0, 110.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "prepend param cut"
                }
            },
            {
                "box": {
                    "id": "obj-36",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 400.0, 640.0, 100.0, 20.0 ],
                    "text": "param amp"
                }
            },
            {
                "box": {
                    "id": "obj-37",
                    "maxclass": "flonum",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "patching_rect": [ 400.0, 660.0, 60.0, 22.0 ],
                    "outlettype": [ "", "bang" ],
                    "minimum": 0.0,
                    "maximum": 0.5,
                    "parameter_enable": 0
                }
            },
            {
                "box": {
                    "id": "obj-38",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "patching_rect": [ 400.0, 690.0, 110.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "prepend param amp"
                }
            },
            {
                "box": {
                    "id": "obj-39",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 760.0, 640.0, 20.0 ],
                    "text": "Presets: dsp_graph~ is named lead, so autopattr stores its params.",
                    "fontface": 1
                }
            },
            {
                "box": {
                    "id": "obj-40",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 4,
                    "patching_rect": [ 20.0, 785.0, 70.0, 22.0 ],
                    "outlettype": [ "", "", "", "" ],
                    "text": "autopattr"
                }
            },
            {
                "box": {
                    "id": "obj-41",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "patching_rect": [ 100.0, 785.0, 160.0, 22.0 ],
                    "outlettype": [ "", "" ],
                    "text": "pattrstorage demo"
                }
            },
            {
                "box": {
                    "id": "obj-42",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 270.0, 785.0, 62.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "store 1"
                }
            },
            {
                "box": {
                    "id": "obj-43",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 340.0, 785.0, 62.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "store 2"
                }
            },
            {
                "box": {
                    "id": "obj-44",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 410.0, 785.0, 62.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "recall 1"
                }
            },
            {
                "box": {
                    "id": "obj-45",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 480.0, 785.0, 62.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "recall 2"
                }
            },
            {
                "box": {
                    "id": "obj-46",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 20.0, 815.0, 620.0, 20.0 ],
                    "text": "Set cut and amp, store 1; change them, store 2; recall either. Values glide over 10 ms."
                }
            },
            {
                "box": {
                    "id": "obj-47",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 700.0, 40.0, 690.0, 20.0 ],
                    "text": "3. Joy fills buffer~ objects; peek, wave and play read them at audio rate.",
                    "fontface": 1
                }
            },
            {
                "box": {
                    "id": "obj-48",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "patching_rect": [ 700.0, 65.0, 110.0, 22.0 ],
                    "outlettype": [ "float", "bang" ],
                    "text": "buffer~ wt 256"
                }
            },
            {
                "box": {
                    "id": "obj-49",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "patching_rect": [ 820.0, 65.0, 120.0, 22.0 ],
                    "outlettype": [ "float", "bang" ],
                    "text": "buffer~ hit 4410"
                }
            },
            {
                "box": {
                    "id": "obj-50",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "patching_rect": [ 700.0, 250.0, 100.0, 22.0 ],
                    "outlettype": [ "", "" ],
                    "text": "joy"
                }
            },
            {
                "box": {
                    "id": "obj-51",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 810.0, 250.0, 100.0, 22.0 ],
                    "text": "print joy-buf"
                }
            },
            {
                "box": {
                    "id": "obj-52",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 95.0, 420.0, 35.0 ],
                    "outlettype": [ "" ],
                    "text": "0.0 6.283185 256 vlinspace [dup sin swap 3 * sin 0.3 * + 0.7 *] map [wt] putbuf"
                }
            },
            {
                "box": {
                    "id": "obj-53",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 95.0, 250.0, 35.0 ],
                    "text": "wavetable: fundamental + 3rd harmonic"
                }
            },
            {
                "box": {
                    "id": "obj-54",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 138.0, 420.0, 35.0 ],
                    "outlettype": [ "" ],
                    "text": "0.0 6.283185 256 vlinspace [dup sin swap 2 * sin 0.5 * + 0.6 *] map [wt] putbuf"
                }
            },
            {
                "box": {
                    "id": "obj-55",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 138.0, 250.0, 35.0 ],
                    "text": "+ 2nd harmonic instead: click while it plays"
                }
            },
            {
                "box": {
                    "id": "obj-56",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 181.0, 420.0, 35.0 ],
                    "outlettype": [ "" ],
                    "text": "0.0 0.1 4410 vlinspace [dup -30 * exp swap 376.99 * sin *] map [hit] putbuf"
                }
            },
            {
                "box": {
                    "id": "obj-57",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 181.0, 250.0, 35.0 ],
                    "text": "one-shot: a 60 Hz decaying thump"
                }
            },
            {
                "box": {
                    "id": "obj-58",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "patching_rect": [ 700.0, 370.0, 160.0, 22.0 ],
                    "outlettype": [ "signal", "" ],
                    "text": "dsp_graph~ 1 1"
                }
            },
            {
                "box": {
                    "id": "obj-59",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 290.0, 420.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "110 0.2 sinosc 3 * + phasor wave wt 0.2 *"
                }
            },
            {
                "box": {
                    "id": "obj-60",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 290.0, 250.0, 22.0 ],
                    "text": "wavetable oscillator with vibrato"
                }
            },
            {
                "box": {
                    "id": "obj-61",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 320.0, 420.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "2 impulse 1 play hit 0.6 * 110 phasor wave wt 0.1 * +"
                }
            },
            {
                "box": {
                    "id": "obj-62",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 320.0, 250.0, 22.0 ],
                    "text": "the thump twice a second over the drone"
                }
            },
            {
                "box": {
                    "id": "obj-63",
                    "maxclass": "newobj",
                    "numinlets": 2,
                    "numoutlets": 0,
                    "patching_rect": [ 700.0, 400.0, 50.0, 22.0 ],
                    "text": "dac~"
                }
            },
            {
                "box": {
                    "id": "obj-64",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 870.0, 370.0, 40.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "stop"
                }
            },
            {
                "box": {
                    "id": "obj-65",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 700.0, 450.0, 690.0, 20.0 ],
                    "text": "4. @chans 6: six voices, one mc channel each; voice is 0..5 in each copy.",
                    "fontface": 1
                }
            },
            {
                "box": {
                    "id": "obj-66",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "patching_rect": [ 700.0, 560.0, 200.0, 22.0 ],
                    "outlettype": [ "multichannelsignal", "" ],
                    "text": "dsp_graph~ 1 1 @chans 6"
                }
            },
            {
                "box": {
                    "id": "obj-67",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 475.0, 420.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "voice 0.004 * 1 + 110 * sawbl 900 param cut 0.4 ladder 0.03 *"
                }
            },
            {
                "box": {
                    "id": "obj-68",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 475.0, 250.0, 22.0 ],
                    "text": "six detuned saws"
                }
            },
            {
                "box": {
                    "id": "obj-69",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 505.0, 420.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "noise voice 1 + 300 * 12 svfbp 0.15 *"
                }
            },
            {
                "box": {
                    "id": "obj-70",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 505.0, 250.0, 22.0 ],
                    "text": "six noise bands, each its own noise"
                }
            },
            {
                "box": {
                    "id": "obj-71",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 910.0, 560.0, 90.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "param cut 2400"
                }
            },
            {
                "box": {
                    "id": "obj-72",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 1010.0, 560.0, 40.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "stop"
                }
            },
            {
                "box": {
                    "id": "obj-73",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 595.0, 80.0, 22.0 ],
                    "outlettype": [ "multichannelsignal" ],
                    "text": "mc.stereo~"
                }
            },
            {
                "box": {
                    "id": "obj-74",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 700.0, 630.0, 70.0, 22.0 ],
                    "text": "mc.dac~ 1 2"
                }
            },
            {
                "box": {
                    "id": "obj-75",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 700.0, 680.0, 690.0, 20.0 ],
                    "text": "5. joy~ (@lang joy): perform runs Joy. graph compiles a quotation; lists left on the stack loop.",
                    "fontface": 1
                }
            },
            {
                "box": {
                    "id": "obj-76",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 3,
                    "patching_rect": [ 700.0, 905.0, 120.0, 22.0 ],
                    "outlettype": [ "signal", "signal", "" ],
                    "text": "joy~ 1 2"
                }
            },
            {
                "box": {
                    "id": "obj-77",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 705.0, 420.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "perform [220 sinosc 0.1 * 330 sinosc 0.1 *] graph"
                }
            },
            {
                "box": {
                    "id": "obj-78",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 705.0, 250.0, 22.0 ],
                    "text": "a fifth, left and right: graph takes a quotation"
                }
            },
            {
                "box": {
                    "id": "obj-79",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 735.0, 420.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "DEFINE root == 220 ; fifth == root 1.5 * ."
                }
            },
            {
                "box": {
                    "id": "obj-80",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 735.0, 250.0, 22.0 ],
                    "text": "values defined in Joy"
                }
            },
            {
                "box": {
                    "id": "obj-81",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 765.0, 420.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "perform [$root sinosc 0.1 * $fifth sinosc 0.1 *] fill graph"
                }
            },
            {
                "box": {
                    "id": "obj-82",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 765.0, 250.0, 22.0 ],
                    "text": "fill puts their values in place of $root and $fifth"
                }
            },
            {
                "box": {
                    "id": "obj-83",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 795.0, 420.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "perform 0.0 6.283185 100 vlinspace [sin 0.1 *] map dup"
                }
            },
            {
                "box": {
                    "id": "obj-84",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 795.0, 250.0, 22.0 ],
                    "text": "buffer mode: a 100-sample cycle per outlet"
                }
            },
            {
                "box": {
                    "id": "obj-85",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 825.0, 420.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "perform 440 sinosc"
                }
            },
            {
                "box": {
                    "id": "obj-86",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 825.0, 250.0, 22.0 ],
                    "text": "error: sinosc is DSP, not Joy; no fallback"
                }
            },
            {
                "box": {
                    "id": "obj-87",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "patching_rect": [ 700.0, 855.0, 420.0, 22.0 ],
                    "outlettype": [ "" ],
                    "text": "stop"
                }
            },
            {
                "box": {
                    "id": "obj-88",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1130.0, 855.0, 250.0, 22.0 ],
                    "text": "silence"
                }
            },
            {
                "box": {
                    "id": "obj-89",
                    "maxclass": "newobj",
                    "numinlets": 2,
                    "numoutlets": 0,
                    "patching_rect": [ 700.0, 940.0, 50.0, 22.0 ],
                    "text": "dac~"
                }
            },
            {
                "box": {
                    "id": "obj-90",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 830.0, 940.0, 90.0, 22.0 ],
                    "text": "print joy~"
                }
            }
        ],
        "lines": [
            {
                "patchline": {
                    "destination": [ "obj-5", 0 ],
                    "source": [ "obj-4", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-6", 0 ],
                    "source": [ "obj-5", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-7", 0 ],
                    "source": [ "obj-5", 1 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-5", 0 ],
                    "source": [ "obj-8", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-5", 0 ],
                    "source": [ "obj-10", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-5", 0 ],
                    "source": [ "obj-12", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-15", 0 ],
                    "source": [ "obj-14", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-15", 0 ],
                    "source": [ "obj-16", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-17", 0 ],
                    "source": [ "obj-15", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-17", 1 ],
                    "source": [ "obj-15", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-21", 0 ],
                    "source": [ "obj-20", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-22", 0 ],
                    "source": [ "obj-21", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-5", 0 ],
                    "source": [ "obj-22", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-24", 0 ],
                    "source": [ "obj-20", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-25", 0 ],
                    "source": [ "obj-24", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-27", 0 ],
                    "source": [ "obj-26", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-27", 0 ],
                    "source": [ "obj-28", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-28", 0 ],
                    "source": [ "obj-30", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-31", 0 ],
                    "source": [ "obj-27", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-31", 1 ],
                    "source": [ "obj-27", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-32", 0 ],
                    "source": [ "obj-27", 1 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-35", 0 ],
                    "source": [ "obj-34", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-27", 0 ],
                    "source": [ "obj-35", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-38", 0 ],
                    "source": [ "obj-37", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-27", 0 ],
                    "source": [ "obj-38", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-27", 0 ],
                    "source": [ "obj-25", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-41", 0 ],
                    "source": [ "obj-42", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-41", 0 ],
                    "source": [ "obj-43", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-41", 0 ],
                    "source": [ "obj-44", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-41", 0 ],
                    "source": [ "obj-45", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-51", 0 ],
                    "source": [ "obj-50", 1 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-50", 0 ],
                    "source": [ "obj-52", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-50", 0 ],
                    "source": [ "obj-54", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-50", 0 ],
                    "source": [ "obj-56", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-58", 0 ],
                    "source": [ "obj-59", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-58", 0 ],
                    "source": [ "obj-61", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-63", 0 ],
                    "source": [ "obj-58", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-63", 1 ],
                    "source": [ "obj-58", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-58", 0 ],
                    "source": [ "obj-64", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-66", 0 ],
                    "source": [ "obj-67", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-66", 0 ],
                    "source": [ "obj-69", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-66", 0 ],
                    "source": [ "obj-71", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-66", 0 ],
                    "source": [ "obj-72", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-73", 0 ],
                    "source": [ "obj-66", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-74", 0 ],
                    "source": [ "obj-73", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-76", 0 ],
                    "source": [ "obj-77", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-76", 0 ],
                    "source": [ "obj-79", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-76", 0 ],
                    "source": [ "obj-81", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-76", 0 ],
                    "source": [ "obj-83", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-76", 0 ],
                    "source": [ "obj-85", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-76", 0 ],
                    "source": [ "obj-87", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-89", 0 ],
                    "source": [ "obj-76", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-89", 1 ],
                    "source": [ "obj-76", 1 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-90", 0 ],
                    "source": [ "obj-76", 2 ]
                }
            }
        ]
    }
}
