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
        "rect": [ 100.0, 92.0, 1620.0, 774.0 ],
        "boxes": [
            {
                "box": {
                    "annotation": "",
                    "clip_size": 1,
                    "display_range": [ -70.0, 30.0 ],
                    "id": "obj-5",
                    "lastchannelcount": 0,
                    "maxclass": "live.gain~",
                    "numinlets": 2,
                    "numoutlets": 5,
                    "orientation": 1,
                    "outlettype": [ "signal", "signal", "", "float", "list" ],
                    "parameter_enable": 1,
                    "patching_rect": [ 636.0, 530.5, 147.0, 49.0 ],
                    "prototypename": "M4L.live.gain~.H.extended",
                    "saved_attribute_attributes": {
                        "valueof": {
                            "parameter_initial": [ 0.0 ],
                            "parameter_initial_enable": 1,
                            "parameter_linknames": 1,
                            "parameter_longname": "live.gain~",
                            "parameter_mmax": 30.0,
                            "parameter_mmin": -70.0,
                            "parameter_modmode": 0,
                            "parameter_shortname": "Gain",
                            "parameter_type": 0,
                            "parameter_unitstyle": 4
                        }
                    },
                    "varname": "live.gain~"
                }
            },
            {
                "box": {
                    "id": "obj-4",
                    "maxclass": "newobj",
                    "numinlets": 0,
                    "numoutlets": 0,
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
                        "rect": [ 319.0, 206.0, 1200.0, 334.0 ],
                        "boxes": [
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-ref",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 9.0, 17.0, 300.0, 20.0 ],
                                    "text": "Reference:"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-ref0",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 24.0, 40.0, 477.0, 20.0 ],
                                    "text": "perform <expr> - tries DSP compile first, falls back to Joy eval"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-ref1",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 24.0, 62.0, 477.0, 20.0 ],
                                    "text": "dsp <expr> - compile RPN expression to native DSP graph (no fallback, reports errors)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-ref-load",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 24.0, 82.0, 477.0, 20.0 ],
                                    "text": "load <filename> - load .dsp file of def statements (also as 3rd constructor arg)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-ref2",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 24.0, 102.0, 477.0, 20.0 ],
                                    "text": "bang - re-evaluate last perform code (no-op in dsp graph mode)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-ref3",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 24.0, 122.0, 477.0, 20.0 ],
                                    "text": "stop - silence output, clear both modes"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-dspref",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 9.0, 187.0, 400.0, 20.0 ],
                                    "text": "DSP expression tokens:"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-dspref0",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 24.0, 210.0, 1150.0, 20.0 ],
                                    "text": "math: + - * / pow min max mod clip mix/lerp atan2 hypot | cmp: gt lt gte lte eq neq | unary: neg abs sin cos tan atan tanh exp log sqrt wrap fold floor ceil round sign db2a a2db mtof ftom"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-dspref1",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 24.0, 233.0, 1150.0, 20.0 ],
                                    "text": "gen: sinosc phasor syncphasor impulse noise pink brown dust tri saw pulse sawbl pulsebl | env: decay line ar adsr follow | filt: onepole hp1 lag slew svflp svfhp svfbp svfnotch biquad peq lowshelf highshelf ladder"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-dspref2",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 24.0, 255.0, 1150.0, 20.0 ],
                                    "text": "delay: delay delayf delayc comb allpass | util: sah latch counter | stack: dup swap pop over rot nip tuck dup2 | fb: fbread1-4 fbwrite1-4 | bind: let <name> or let | n1 n2 | | func: def undef cleardef"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-dspref3",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 24.0, 278.0, 1350.0, 20.0 ],
                                    "text": "inputs: in1..in8, numbers | params: <number> param <name>, def param <name> <number> | units: sr, <x> ms | Multi-output: N stack values -> N outlets | Args: joy~ <num_in> <num_out> [file.dsp] (default 1 1, max 8)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-ref0",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 24.0, 142.0, 477.0, 20.0 ],
                                    "text": "param <name> <value> | default - set or restore one param"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-ref1",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 24.0, 162.0, 703.0, 20.0 ],
                                    "text": "params - list param names and values on the info outlet | resetparams - restore every param to its default"
                                }
                            }
                        ],
                        "lines": []
                    },
                    "patching_rect": [ 637.0, 44.0, 69.0, 22.0 ],
                    "text": "p reference"
                }
            },
            {
                "box": {
                    "id": "obj-3",
                    "maxclass": "newobj",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "signal" ],
                    "patching_rect": [ 636.0, 417.0, 66.0, 22.0 ],
                    "text": "cycle~ 220"
                }
            },
            {
                "box": {
                    "id": "obj-2",
                    "maxclass": "scope~",
                    "numinlets": 2,
                    "numoutlets": 0,
                    "patching_rect": [ 803.0, 433.0, 151.0, 134.0 ]
                }
            },
            {
                "box": {
                    "id": "obj-1",
                    "maxclass": "ezdac~",
                    "numinlets": 2,
                    "numoutlets": 0,
                    "patching_rect": [ 636.0, 607.0, 45.0, 45.0 ]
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
                    "patching_rect": [ 15.0, 15.0, 600.0, 24.0 ],
                    "text": "joy~ - Joy language DSP external for Max/MSP"
                }
            },
            {
                "box": {
                    "id": "obj-desc",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 45.0, 620.0, 20.0 ],
                    "text": "'perform' tries DSP compile first, falls back to Joy eval. 'dsp' compiles RPN to a real-time DSP graph (no fallback)."
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section-dsp",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 82.0, 158.0, 20.0 ],
                    "text": "Generators"
                }
            },
            {
                "box": {
                    "id": "obj-dsp1",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 107.0, 118.0, 22.0 ],
                    "text": "perform 440 sinosc"
                }
            },
            {
                "box": {
                    "id": "obj-dsp2",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 136.0, 152.0, 22.0 ],
                    "text": "perform 440 sinosc 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-dsp3",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 166.0, 94.0, 22.0 ],
                    "text": "perform 440 tri"
                }
            },
            {
                "box": {
                    "id": "obj-dsp4",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 196.0, 126.0, 22.0 ],
                    "text": "perform 440 saw 0.5 *"
                }
            },
            {
                "box": {
                    "id": "obj-dsp5",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 225.0, 158.0, 22.0 ],
                    "text": "perform 440 0.5 pulse 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-dsp6",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 255.0, 113.0, 22.0 ],
                    "text": "perform noise 0.2 *"
                }
            },
            {
                "box": {
                    "id": "obj-pink",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 285.0, 104.0, 22.0 ],
                    "text": "perform pink 0.2 *"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section-stack",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 288.0, 82.0, 201.0, 20.0 ],
                    "text": "Stack ops & math"
                }
            },
            {
                "box": {
                    "id": "obj-dup",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 288.0, 111.0, 170.0, 22.0 ],
                    "text": "perform 440 sinosc dup * 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-mtof",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 288.0, 143.0, 132.0, 22.0 ],
                    "text": "perform 69 mtof sinosc"
                }
            },
            {
                "box": {
                    "id": "obj-wrap",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 288.0, 175.0, 180.0, 22.0 ],
                    "text": "perform 200 phasor wrap 2 * 1 -"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section-filter",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 288.0, 226.0, 170.0, 20.0 ],
                    "text": "Filters"
                }
            },
            {
                "box": {
                    "id": "obj-onepole",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 288.0, 256.0, 170.0, 22.0 ],
                    "text": "perform noise 5000 onepole"
                }
            },
            {
                "box": {
                    "id": "obj-hp1",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 288.0, 288.0, 131.0, 22.0 ],
                    "text": "perform noise 200 hp1"
                }
            },
            {
                "box": {
                    "id": "obj-lag",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 288.0, 320.0, 131.0, 22.0 ],
                    "text": "perform noise 0.01 lag"
                }
            },
            {
                "box": {
                    "id": "obj-svflp",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 288.0, 352.0, 180.0, 22.0 ],
                    "text": "perform noise 2000 0.707 svflp"
                }
            },
            {
                "box": {
                    "id": "obj-svfhp",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 288.0, 385.0, 177.0, 22.0 ],
                    "text": "perform noise 2000 0.707 svfhp"
                }
            },
            {
                "box": {
                    "id": "obj-svfbp",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 288.0, 417.0, 160.0, 22.0 ],
                    "text": "perform noise 1000 5 svfbp"
                }
            },
            {
                "box": {
                    "id": "obj-slew",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 288.0, 449.0, 200.0, 22.0 ],
                    "text": "perform noise sign 0.001 0.01 slew"
                }
            },
            {
                "box": {
                    "id": "obj-biquad",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 288.0, 481.0, 310.0, 22.0 ],
                    "text": "perform noise 0.0675 0.135 0.0675 -1.143 0.413 biquad"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section-delay",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 336.0, 214.0, 20.0 ],
                    "text": "Delay & utilities"
                }
            },
            {
                "box": {
                    "id": "obj-delay",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 366.0, 180.0, 22.0 ],
                    "text": "perform 440 sinosc 22050 delay"
                }
            },
            {
                "box": {
                    "id": "obj-decay",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 395.0, 219.0, 22.0 ],
                    "text": "perform noise 10 dust 0.1 decay * 0.3 *"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section-buf",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 433.0, 258.0, 20.0 ],
                    "text": "Joy fallback (buffer mode)"
                }
            },
            {
                "box": {
                    "id": "obj-perform1",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 458.0, 245.0, 22.0 ],
                    "text": "perform 0. 6.283185 512 vlinspace [sin] map"
                }
            },
            {
                "box": {
                    "id": "obj-perform2",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 482.0, 258.0, 22.0 ],
                    "text": "perform 0. 6.283185 1024 vlinspace [sin] map"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section-input",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 542.0, 82.0, 149.0, 20.0 ],
                    "text": "Signal input processing"
                }
            },
            {
                "box": {
                    "id": "obj-input1",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 542.0, 115.0, 75.0, 22.0 ],
                    "text": "dsp in1 0.5 *"
                }
            },
            {
                "box": {
                    "id": "obj-input2",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 542.0, 144.0, 67.0, 22.0 ],
                    "text": "dsp in1 sin"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section-multi",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 542.0, 187.0, 384.0, 20.0 ],
                    "text": "Multi-output -- leave N values on stack for N channels"
                }
            },
            {
                "box": {
                    "id": "obj-stereo",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 542.0, 217.0, 145.0, 22.0 ],
                    "text": "dsp 440 sinosc dup 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-stereo-comment",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 694.0, 218.0, 238.0, 20.0 ],
                    "text": "2 values -> out 1: full sine, out 2: 0.3x sine"
                }
            },
            {
                "box": {
                    "id": "obj-stereo-detune",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 542.0, 244.0, 210.0, 22.0 ],
                    "text": "dsp 440 sinosc 0.3 * 443 sinosc 0.3 *"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section-fb",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 542.0, 289.0, 346.0, 20.0 ],
                    "text": "Feedback (fbread/fbwrite) -- one-block delay"
                }
            },
            {
                "box": {
                    "id": "obj-fb1",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 542.0, 313.0, 214.0, 22.0 ],
                    "text": "dsp 440 fbread1 + sinosc dup fbwrite1"
                }
            },
            {
                "box": {
                    "id": "obj-fb1-comment",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 758.0, 315.0, 135.0, 20.0 ],
                    "text": "feedback FM synthesis"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section-func",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 520.0, 400.0, 20.0 ],
                    "text": "Functions (def/undef/cleardef) -- reusable operation patterns"
                }
            },
            {
                "box": {
                    "id": "obj-func-def",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 544.0, 272.0, 22.0 ],
                    "text": "def osc2 dup 1.003 * sinosc swap sinosc + 0.5 *"
                }
            },
            {
                "box": {
                    "id": "obj-func-use",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 570.0, 137.0, 22.0 ],
                    "text": "perform 440 osc2 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-func-comment",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 296.0, 545.0, 273.0, 20.0 ],
                    "text": "def -- define once, use in any expr"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section-load",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 607.0, 400.0, 20.0 ],
                    "text": "File loading -- batch load definitions from .dsp files"
                }
            },
            {
                "box": {
                    "id": "obj-load",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 632.0, 102.0, 22.0 ],
                    "text": "load prelude.dsp"
                }
            },
            {
                "box": {
                    "id": "obj-load-comment",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 130.0, 633.0, 500.0, 20.0 ],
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
                    "patching_rect": [ 15.0, 667.0, 400.0, 20.0 ],
                    "text": "Let bindings -- name values for reuse"
                }
            },
            {
                "box": {
                    "id": "obj-macro1",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 692.0, 166.0, 22.0 ],
                    "text": "dsp 440 sinosc let s s s 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-macro1-comment",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 193.0, 693.0, 400.0, 20.0 ],
                    "text": "let binding: s = sinosc, output full + 0.3x"
                }
            },
            {
                "box": {
                    "id": "obj-multilet",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 722.0, 319.0, 22.0 ],
                    "text": "dsp 440 110 200 let | d m c | m sinosc d * c + sinosc 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-multilet-comment",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 343.0, 723.0, 250.0, 20.0 ],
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
                    "patching_rect": [ 15.0, 757.0, 400.0, 20.0 ],
                    "text": "Comparisons & conditionals"
                }
            },
            {
                "box": {
                    "id": "obj-cmp1",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 782.0, 197.0, 22.0 ],
                    "text": "dsp 440 sinosc let s s 0 gt s * 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-cmp1-comment",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 214.0, 783.0, 280.0, 20.0 ],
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
                    "patching_rect": [ 15.0, 817.0, 400.0, 20.0 ],
                    "text": "Envelopes -- line (ramp 0->1), ar (attack/release)"
                }
            },
            {
                "box": {
                    "id": "obj-line",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 842.0, 180.0, 22.0 ],
                    "text": "dsp 440 sinosc 1 0.5 line * 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-line-comment",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 205.0, 843.0, 280.0, 20.0 ],
                    "text": "line: triggered 0.5s fade-in"
                }
            },
            {
                "box": {
                    "id": "obj-ar",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 872.0, 197.0, 22.0 ],
                    "text": "dsp 440 sinosc 1 0.01 0.2 ar * 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-ar-comment",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 226.0, 873.0, 280.0, 20.0 ],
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
                    "patching_rect": [ 15.0, 907.0, 400.0, 20.0 ],
                    "text": "Fractional delay & notch filter"
                }
            },
            {
                "box": {
                    "id": "obj-delayf",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 932.0, 324.0, 22.0 ],
                    "text": "dsp 440 sinosc let s s s 0.3 sinosc 20 * 40 + delayf + 0.5 *"
                }
            },
            {
                "box": {
                    "id": "obj-delayf-comment",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 349.0, 933.0, 216.0, 20.0 ],
                    "text": "delayf: flanger effect (fractional delay)"
                }
            },
            {
                "box": {
                    "id": "obj-svfnotch",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 15.0, 962.0, 201.0, 22.0 ],
                    "text": "perform noise 1000 5 svfnotch 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-svfnotch-comment",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 226.0, 963.0, 280.0, 20.0 ],
                    "text": "svfnotch: band-reject (notch) filter"
                }
            },
            {
                "box": {
                    "id": "obj-stop",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 719.5, 385.0, 50.0, 22.0 ],
                    "text": "stop"
                }
            },
            {
                "box": {
                    "id": "obj-status",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 717.0, 417.0, 55.0, 22.0 ],
                    "text": "status"
                }
            },
            {
                "box": {
                    "id": "obj-joy",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 3,
                    "outlettype": [ "signal", "signal", "" ],
                    "patching_rect": [ 636.0, 473.0, 51.0, 22.0 ],
                    "text": "joy~ 1 2"
                }
            },
            {
                "box": {
                    "id": "obj-info",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 713.0, 623.0, 200.0, 22.0 ],
                    "text": "status 48000. 512 1 2"
                }
            },
            {
                "box": {
                    "id": "obj-info-label",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 713.0, 593.0, 100.0, 20.0 ],
                    "text": "info outlet"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-new-sec1",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 980.0, 82.0, 600.0, 20.0 ],
                    "text": "Band-limited and synced oscillators"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg2",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 107.0, 137.5, 22.0 ],
                    "text": "dsp 440 sawbl 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note2",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1127.5, 108.0, 462.5, 20.0 ],
                    "text": "PolyBLEP saw: compare with 440 saw at high pitch"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg3",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 137.0, 176.5, 22.0 ],
                    "text": "dsp 440 0.3 pulsebl 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note3",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1166.5, 138.0, 423.5, 20.0 ],
                    "text": "PolyBLEP pulse, 30% duty"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg4",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 167.0, 300.0, 22.0 ],
                    "text": "dsp 330 110 impulse syncphasor 2 * 1 - 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note4",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1290.0, 168.0, 300.0, 20.0 ],
                    "text": "hard sync: 330 Hz saw reset at 110 Hz"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg5",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 197.0, 293.5, 22.0 ],
                    "text": "dsp 4 impulse 0.05 decay 880 sinosc * 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note5",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1283.5, 198.0, 306.5, 20.0 ],
                    "text": "impulse: 4 clicks per second"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg6",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 227.0, 111.5, 22.0 ],
                    "text": "dsp brown 0.5 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note6",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1101.5, 228.0, 488.5, 20.0 ],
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
                    "patching_rect": [ 980.0, 265.0, 600.0, 20.0 ],
                    "text": "Envelopes -- adsr (gated), follow (envelope follower)"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg8",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 290.0, 397.5, 22.0 ],
                    "text": "dsp 2 phasor 0.5 lt 0.01 0.1 0.6 0.3 adsr 220 sawbl * 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note8",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1387.5, 291.0, 245.0, 20.0 ],
                    "text": "gate at 2 Hz: a 10ms d 100ms s 0.6 r 300ms"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg9",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 320.0, 170.0, 22.0 ],
                    "text": "dsp in1 0.005 0.2 follow"
                }
            },
            {
                "box": {
                    "id": "obj-new-note9",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1160.0, 321.0, 430.0, 20.0 ],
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
                    "patching_rect": [ 980.0, 358.0, 600.0, 20.0 ],
                    "text": "Sample-accurate feedback -- comb, allpass"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg11",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 383.0, 423.5, 22.0 ],
                    "text": "dsp 2 impulse 0.002 decay noise * sr 220 / 0.995 0.3 comb 0.5 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note11",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1413.5, 384.0, 176.5, 20.0 ],
                    "text": "Karplus-Strong pluck at 220 Hz"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg12",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 413.0, 456.0, 22.0 ],
                    "text": "dsp 10 dust 0.05 decay noise * 113 0.6 allpass 337 0.6 allpass 0.5 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note12",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1446.0, 414.0, 144.0, 20.0 ],
                    "text": "allpass diffusion"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg13",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 443.0, 371.5, 22.0 ],
                    "text": "dsp noise 0.1 * 0.3 sinosc 40 * 60 + 0.9 0.2 comb 0.2 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note13",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1361.5, 444.0, 228.5, 20.0 ],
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
                    "patching_rect": [ 980.0, 481.0, 600.0, 20.0 ],
                    "text": "EQ and ladder filter"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg15",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 506.0, 202.5, 22.0 ],
                    "text": "dsp noise 0.2 * 1000 2 12 peq"
                }
            },
            {
                "box": {
                    "id": "obj-new-note15",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1192.5, 507.0, 397.5, 20.0 ],
                    "text": "peaking EQ: +12 dB at 1 kHz"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg16",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 536.0, 261.0, 22.0 ],
                    "text": "dsp noise 0.2 * 300 0.707 -18 lowshelf"
                }
            },
            {
                "box": {
                    "id": "obj-new-note16",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1251.0, 537.0, 339.0, 20.0 ],
                    "text": "low shelf: -18 dB below 300 Hz"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg17",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 566.0, 267.5, 22.0 ],
                    "text": "dsp noise 0.1 * 4000 0.707 12 highshelf"
                }
            },
            {
                "box": {
                    "id": "obj-new-note17",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1257.5, 567.0, 332.5, 20.0 ],
                    "text": "high shelf: +12 dB above 4 kHz"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg18",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 596.0, 371.5, 22.0 ],
                    "text": "dsp 110 sawbl 0.2 sinosc 1500 * 2000 + 0.8 ladder 0.5 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note18",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1361.5, 597.0, 228.5, 20.0 ],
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
                    "patching_rect": [ 980.0, 634.0, 600.0, 20.0 ],
                    "text": "Params -- change values without recompiling"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg20",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 659.0, 443.0, 22.0 ],
                    "text": "dsp 440 param freq sawbl 2000 param cut 0.7 ladder 0.3 param amp *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note20",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1433.0, 660.0, 161.0, 20.0 ],
                    "text": "declare params with defaults"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg21",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 689.0, 105.0, 22.0 ],
                    "text": "param freq 220"
                }
            },
            {
                "box": {
                    "id": "obj-new-note21",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1095.0, 690.0, 495.0, 20.0 ],
                    "text": "set one param (smoothed over 10 ms)"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg22",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 719.0, 98.5, 22.0 ],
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
                    "outlettype": [ "", "bang" ],
                    "parameter_enable": 0,
                    "patching_rect": [ 980.0, 749.0, 60.0, 22.0 ]
                }
            },
            {
                "box": {
                    "id": "obj-new-msg24",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 779.0, 92.0, 22.0 ],
                    "text": "param cut $1"
                }
            },
            {
                "box": {
                    "id": "obj-new-note24",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1082.0, 780.0, 508.0, 20.0 ],
                    "text": "drive a param from a number box"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg25",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 809.0, 53.0, 22.0 ],
                    "text": "params"
                }
            },
            {
                "box": {
                    "id": "obj-new-note25",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1043.0, 810.0, 547.0, 20.0 ],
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
                    "patching_rect": [ 980.0, 847.0, 600.0, 20.0 ],
                    "text": "Units, counter, stack words"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg27",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 872.0, 306.5, 22.0 ],
                    "text": "dsp 440 sinosc let s s s 250 ms delay + 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note27",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1296.5, 873.0, 293.5, 20.0 ],
                    "text": "ms: 250 ms echo at any sample rate"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg28",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 902.0, 332.5, 22.0 ],
                    "text": "dsp 4 impulse 4 counter 5 * 57 + mtof sawbl 0.2 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note28",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1322.5, 903.0, 267.5, 20.0 ],
                    "text": "counter: 4-step arpeggio"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg29",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 932.0, 274.0, 22.0 ],
                    "text": "dsp 440 sinosc 660 sinosc tuck * + 0.2 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note29",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1264.0, 933.0, 326.0, 20.0 ],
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
                    "patching_rect": [ 980.0, 970.0, 600.0, 20.0 ],
                    "text": "Shadowing builtins"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg31",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 995.0, 98.5, 22.0 ],
                    "text": "def saw sawbl"
                }
            },
            {
                "box": {
                    "id": "obj-new-note31",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1088.5, 996.0, 501.5, 20.0 ],
                    "text": "defs shadow builtins: saw is now band-limited"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg32",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 1025.0, 72.5, 22.0 ],
                    "text": "undef saw"
                }
            },
            {
                "box": {
                    "id": "obj-new-note32",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1062.5, 1026.0, 527.5, 20.0 ],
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
                    "patching_rect": [ 980.0, 1216.0, 600.0, 20.0 ],
                    "text": "Drums and Euclidean sequencing -- load drums.dsp first"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg34",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 1241.0, 105.0, 22.0 ],
                    "text": "load drums.dsp"
                }
            },
            {
                "box": {
                    "id": "obj-new-note34",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1095.0, 1242.0, 495.0, 20.0 ],
                    "text": "clock euclid kick snare hat openhat clap tom cowbell rim"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg35",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 1271.0, 170.0, 22.0 ],
                    "text": "dsp 2 impulse kick 0.8 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note35",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1160.0, 1272.0, 430.0, 20.0 ],
                    "text": "one voice: trigger -> audio (try snare hat clap cowbell rim)"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg36",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 1301.0, 189.5, 22.0 ],
                    "text": "dsp 2 impulse 140 tom 0.8 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note36",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1179.5, 1302.0, 410.5, 20.0 ],
                    "text": "tom takes trigger and pitch"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg37",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 1331.0, 664.0, 22.0 ],
                    "text": "dsp 120 4 clock let c c 16 4 0 euclid kick c 16 2 4 euclid snare + c 16 11 0 euclid hat 0.5 * + c 16 3 2 euclid clap 0.5 * + 0.5 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note37",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1545.0, 1362.0, 360.0, 20.0 ],
                    "text": "kick E(4,16), snare E(2,16) rotated 4, hats E(11,16), clap E(3,16)"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg38",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 1361.0, 560.0, 22.0 ],
                    "text": "dsp 120 4 clock let c c 16 5 0 euclid kick c 12 7 0 euclid hat 0.5 * + c 10 3 0 euclid 180 tom 0.6 * + 0.5 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note38",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1653.0, 1332.0, 283.0, 20.0 ],
                    "text": "polymeter: 16, 12 and 10 step cycles on one clock"
                }
            },
            {
                "box": {
                    "id": "obj-new-msg39",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 1391.0, 287.0, 22.0 ],
                    "text": "dsp 150 4 clock 8 5 6 euclid cowbell 0.6 *"
                }
            },
            {
                "box": {
                    "id": "obj-new-note39",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1277.0, 1392.0, 313.0, 20.0 ],
                    "text": "cinquillo E(5,8) at 150 BPM"
                }
            },
            {
                "box": {
                    "id": "obj-hp-sec",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 980.0, 1063.0, 600.0, 20.0 ],
                    "text": "Header params (def param) -- declared once, read by any def body"
                }
            },
            {
                "box": {
                    "id": "obj-hp-msg0",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 1088.0, 131.0, 22.0 ],
                    "text": "def param freq 440"
                }
            },
            {
                "box": {
                    "id": "obj-hp-note0",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1121.0, 1089.0, 469.0, 20.0 ],
                    "text": "declare a header param: every expression has it"
                }
            },
            {
                "box": {
                    "id": "obj-hp-msg1",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 1118.0, 287.0, 22.0 ],
                    "text": "def voice freq sawbl 1500 0.7 ladder 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-hp-note1",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1277.0, 1119.0, 313.0, 20.0 ],
                    "text": "a def body reads freq by name"
                }
            },
            {
                "box": {
                    "id": "obj-hp-msg2",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 1148.0, 72.5, 22.0 ],
                    "text": "dsp voice"
                }
            },
            {
                "box": {
                    "id": "obj-hp-note2",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1062.5, 1149.0, 527.5, 20.0 ],
                    "text": "no declaration in the expression; param freq 220 still sets it"
                }
            },
            {
                "box": {
                    "id": "obj-hp-msg3",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 980.0, 1178.0, 79.0, 22.0 ],
                    "text": "undef freq"
                }
            },
            {
                "box": {
                    "id": "obj-hp-note3",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1069.0, 1179.0, 521.0, 20.0 ],
                    "text": "remove it (cleardef removes all defs and params)"
                }
            },
            {
                "box": {
                    "id": "obj-rp-msg",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 1098.5, 719.0, 85.5, 22.0 ],
                    "text": "resetparams"
                }
            },
            {
                "box": {
                    "id": "obj-rp-note",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1194.0, 720.0, 396.0, 20.0 ],
                    "text": "restore every param to its default (smoothed)"
                }
            },
            {
                "box": {
                    "id": "obj-pd-msg",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 1060.0, 749.0, 131.0, 22.0 ],
                    "text": "param freq default"
                }
            },
            {
                "box": {
                    "id": "obj-pd-note",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 1201.0, 750.0, 389.0, 20.0 ],
                    "text": "restore one param to its default"
                }
            }
        ],
        "lines": [
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-3", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-1", 1 ],
                    "source": [ "obj-5", 1 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-1", 0 ],
                    "source": [ "obj-5", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-ar", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-biquad", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-cmp1", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-decay", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-delay", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-delayf", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-dsp1", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-dsp2", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-dsp3", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-dsp4", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-dsp5", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-dsp6", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-dup", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-fb1", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-func-def", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-func-use", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-hp-msg0", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-hp-msg1", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-hp-msg2", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-hp-msg3", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-hp1", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-input1", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-input2", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-2", 0 ],
                    "order": 0,
                    "source": [ "obj-joy", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-5", 1 ],
                    "source": [ "obj-joy", 1 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-5", 0 ],
                    "order": 1,
                    "source": [ "obj-joy", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-info", 1 ],
                    "source": [ "obj-joy", 2 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-lag", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-line", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-load", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-macro1", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-mtof", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-multilet", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg11", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg12", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg13", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg15", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg16", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg17", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg18", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg2", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg20", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg21", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg22", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg24", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg25", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg27", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg28", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg29", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg3", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg31", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg32", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg34", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg35", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg36", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg37", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg38", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg39", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg4", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg5", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg6", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg8", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-new-msg9", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-new-msg24", 0 ],
                    "source": [ "obj-new-num23", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-onepole", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-pd-msg", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-perform1", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-perform2", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-pink", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-rp-msg", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-slew", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-status", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-stereo", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-stereo-detune", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-stop", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-svfbp", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-svfhp", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-svflp", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-svfnotch", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "hidden": 1,
                    "source": [ "obj-wrap", 0 ]
                }
            }
        ],
        "parameters": {
            "obj-5": [ "live.gain~", "Gain", 0 ],
            "parameterbanks": {
                "0": {
                    "index": 0,
                    "name": "",
                    "parameters": [ "-", "-", "-", "-", "-", "-", "-", "-" ],
                    "buttons": [ "-", "-", "-", "-", "-", "-", "-", "-" ]
                }
            },
            "inherited_shortname": 1
        },
        "autosave": 0
    }
}