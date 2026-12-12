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
        "rect": [ 381.0, 115.0, 1329.0, 774.0 ],
        "showrootpatcherontab": 0,
        "showontab": 0,
        "boxes": [
            {
                "box": {
                    "id": "obj-6",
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
                        "rect": [ 381.0, 141.0, 1329.0, 748.0 ],
                        "showontab": 1,
                        "boxes": [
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
                                    "id": "obj-tabs-hint",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 68.0, 501.5, 20.0 ],
                                    "text": "More tabs: advanced (DSP nodes), defs (functions, params, drums), reference"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-3",
                                    "maxclass": "newobj",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "signal" ],
                                    "patching_rect": [ 660.0, 15.0, 66.0, 22.0 ],
                                    "text": "cycle~ 220"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-joy",
                                    "maxclass": "newobj",
                                    "numinlets": 1,
                                    "numoutlets": 3,
                                    "outlettype": [ "signal", "signal", "" ],
                                    "patching_rect": [ 660.0, 50.0, 51.0, 22.0 ],
                                    "text": "joy~ 1 2"
                                }
                            },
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
                                    "patching_rect": [ 660.0, 85.0, 147.0, 47.0 ],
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
                                    "id": "obj-1",
                                    "maxclass": "ezdac~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 660.0, 140.0, 45.0, 45.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-2",
                                    "maxclass": "scope~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 820.0, 15.0, 151.0, 134.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-stop",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 985.0, 15.0, 50.0, 22.0 ],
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
                                    "patching_rect": [ 1045.0, 15.0, 55.0, 22.0 ],
                                    "text": "status"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-info-label",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 985.0, 50.0, 100.0, 20.0 ],
                                    "text": "info outlet"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-info",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 985.0, 75.0, 200.0, 22.0 ],
                                    "text": "status 48000. 512 1 2"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-dsp",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 100.0, 79.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 125.0, 118.0, 22.0 ],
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
                                    "patching_rect": [ 15.0, 155.0, 152.0, 22.0 ],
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
                                    "patching_rect": [ 15.0, 185.0, 94.0, 22.0 ],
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
                                    "patching_rect": [ 15.0, 215.0, 126.0, 22.0 ],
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
                                    "patching_rect": [ 15.0, 245.0, 158.0, 22.0 ],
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
                                    "patching_rect": [ 15.0, 275.0, 113.0, 22.0 ],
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
                                    "patching_rect": [ 15.0, 305.0, 104.0, 22.0 ],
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
                                    "patching_rect": [ 15.0, 348.0, 118.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 373.0, 170.0, 22.0 ],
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
                                    "patching_rect": [ 15.0, 403.0, 132.0, 22.0 ],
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
                                    "patching_rect": [ 15.0, 433.0, 180.0, 22.0 ],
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
                                    "patching_rect": [ 300.0, 100.0, 59.5, 20.0 ],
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
                                    "patching_rect": [ 300.0, 125.0, 170.0, 22.0 ],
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
                                    "patching_rect": [ 300.0, 155.0, 131.0, 22.0 ],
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
                                    "patching_rect": [ 300.0, 185.0, 131.0, 22.0 ],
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
                                    "patching_rect": [ 300.0, 215.0, 180.0, 22.0 ],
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
                                    "patching_rect": [ 300.0, 245.0, 177.0, 22.0 ],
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
                                    "patching_rect": [ 300.0, 275.0, 160.0, 22.0 ],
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
                                    "patching_rect": [ 300.0, 305.0, 200.0, 22.0 ],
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
                                    "patching_rect": [ 300.0, 335.0, 310.0, 22.0 ],
                                    "text": "perform noise 0.0675 0.135 0.0675 -1.143 0.413 biquad"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-input",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 300.0, 378.0, 163.5, 20.0 ],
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
                                    "patching_rect": [ 300.0, 403.0, 75.0, 22.0 ],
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
                                    "patching_rect": [ 300.0, 433.0, 67.0, 22.0 ],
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
                                    "patching_rect": [ 660.0, 210.0, 365.0, 20.0 ],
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
                                    "patching_rect": [ 660.0, 235.0, 145.0, 22.0 ],
                                    "text": "dsp 440 sinosc dup 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-stereo-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 815.0, 236.0, 313.0, 20.0 ],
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
                                    "patching_rect": [ 660.0, 265.0, 210.0, 22.0 ],
                                    "text": "dsp 440 sinosc 0.3 * 443 sinosc 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-macro",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 660.0, 308.0, 254.5, 20.0 ],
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
                                    "patching_rect": [ 660.0, 333.0, 166.0, 22.0 ],
                                    "text": "dsp 440 sinosc let s s s 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-macro1-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 836.0, 334.0, 293.5, 20.0 ],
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
                                    "patching_rect": [ 660.0, 363.0, 319.0, 22.0 ],
                                    "text": "dsp 440 110 200 let | d m c | m sinosc d * c + sinosc 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-multilet-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 989.0, 364.0, 254.5, 20.0 ],
                                    "text": "multi-name let: bind 3 values at once"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-buf",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 660.0, 406.0, 183.0, 20.0 ],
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
                                    "patching_rect": [ 660.0, 431.0, 245.0, 22.0 ],
                                    "text": "perform 0. 6.283185 512 vlinspace [sin] map"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-perform1-note",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 915.0, 432.0, 287.0, 20.0 ],
                                    "text": "one sine cycle, looped: 93.75 Hz at 48 kHz"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-perform2",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 660.0, 461.0, 258.0, 22.0 ],
                                    "text": "perform 0. 6.283185 1024 vlinspace [sin] map"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-perform2-note",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 928.0, 462.0, 215.5, 20.0 ],
                                    "text": "1024 samples: 46.9 Hz at 48 kHz"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-buf-sec",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 660.0, 496.0, 183.0, 20.0 ],
                                    "text": "buffer~ access (Joy stack)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-obj",
                                    "maxclass": "newobj",
                                    "numinlets": 1,
                                    "numoutlets": 2,
                                    "outlettype": [ "float", "bang" ],
                                    "patching_rect": [ 660.0, 521.0, 161.0, 22.0 ],
                                    "text": "buffer~ joyhelp drumLoop.aif"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-objnote",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 830.0, 522.0, 205.0, 20.0 ],
                                    "text": "double-click to view; putbuf resizes it"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-msg0",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 660.0, 551.0, 241.5, 22.0 ],
                                    "text": "0. 6.283185 512 vlinspace [sin] map"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-note0",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 911.5, 552.0, 248.0, 20.0 ],
                                    "text": "leave a 512-sample sine on the stack"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-msg1",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 660.0, 581.0, 105.0, 22.0 ],
                                    "text": "putbuf joyhelp"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-note1",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 775.0, 582.0, 189.5, 20.0 ],
                                    "text": "pop it into buffer~ joyhelp"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-msg2",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 660.0, 611.0, 105.0, 22.0 ],
                                    "text": "getbuf joyhelp"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-note2",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 775.0, 612.0, 209.0, 20.0 ],
                                    "text": "push the buffer back as a list"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-msg3",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 660.0, 641.0, 85.5, 22.0 ],
                                    "text": "[0.5 *] map"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-note3",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 755.5, 642.0, 235.0, 20.0 ],
                                    "text": "halve it in Joy, then putbuf again"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-msg4",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 660.0, 671.0, 46.5, 22.0 ],
                                    "text": "clear"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-buf-note4",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 716.5, 672.0, 137.5, 20.0 ],
                                    "text": "clear the Joy stack"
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
                                    "source": [ "obj-biquad", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-joy", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-buf-msg0", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-joy", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-buf-msg1", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-joy", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-buf-msg2", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-joy", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-buf-msg3", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-joy", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-buf-msg4", 0 ]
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
                                    "source": [ "obj-onepole", 0 ]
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
                                    "source": [ "obj-wrap", 0 ]
                                }
                            }
                        ]
                    },
                    "patching_rect": [ 51.0, 61.0, 42.0, 22.0 ],
                    "text": "p intro"
                }
            },
            {
                "box": {
                    "id": "obj-7",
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
                        "rect": [ 0.0, 26.0, 1329.0, 748.0 ],
                        "showontab": 1,
                        "boxes": [
                            {
                                "box": {
                                    "fontface": 1,
                                    "fontsize": 16.0,
                                    "id": "obj-title",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 15.0, 475.0, 24.0 ],
                                    "text": "joy~ advanced -- envelopes, oscillators, delays, feedback, EQ"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-3",
                                    "maxclass": "newobj",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "signal" ],
                                    "patching_rect": [ 663.0, 15.0, 66.0, 22.0 ],
                                    "text": "cycle~ 220"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-joy",
                                    "maxclass": "newobj",
                                    "numinlets": 1,
                                    "numoutlets": 3,
                                    "outlettype": [ "signal", "signal", "" ],
                                    "patching_rect": [ 663.0, 50.0, 51.0, 22.0 ],
                                    "text": "joy~ 1 2"
                                }
                            },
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
                                    "patching_rect": [ 663.0, 85.0, 147.0, 47.0 ],
                                    "prototypename": "M4L.live.gain~.H.extended",
                                    "saved_attribute_attributes": {
                                        "valueof": {
                                            "parameter_initial": [ 0.0 ],
                                            "parameter_initial_enable": 1,
                                            "parameter_linknames": 1,
                                            "parameter_longname": "live.gain~[1]",
                                            "parameter_mmax": 30.0,
                                            "parameter_mmin": -70.0,
                                            "parameter_modmode": 0,
                                            "parameter_shortname": "Gain",
                                            "parameter_type": 0,
                                            "parameter_unitstyle": 4
                                        }
                                    },
                                    "varname": "live.gain~[1]"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-1",
                                    "maxclass": "ezdac~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 663.0, 140.0, 45.0, 45.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-2",
                                    "maxclass": "scope~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 828.0, 15.0, 151.0, 134.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-stop",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 993.0, 15.0, 50.0, 22.0 ],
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
                                    "patching_rect": [ 1053.0, 15.0, 55.0, 22.0 ],
                                    "text": "status"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-info-label",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 993.0, 50.0, 100.0, 20.0 ],
                                    "text": "info outlet"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-info",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 993.0, 75.0, 133.0, 22.0 ],
                                    "text": "status 48000. 512 1 2"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-env",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 55.0, 241.5, 20.0 ],
                                    "text": "Envelopes -- line, ar, adsr, follow"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-line",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 80.0, 180.0, 22.0 ],
                                    "text": "dsp 440 sinosc 1 0.5 line * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-line-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 205.0, 81.0, 196.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 110.0, 197.0, 22.0 ],
                                    "text": "dsp 440 sinosc 1 0.01 0.2 ar * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-ar-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 222.0, 111.0, 209.0, 20.0 ],
                                    "text": "ar: 10ms attack, 200ms release"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-msg8",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 140.0, 318.0, 22.0 ],
                                    "text": "dsp 2 phasor 0.5 lt 0.01 0.1 0.6 0.3 adsr 220 sawbl * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note8",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 341.0, 141.0, 246.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 170.0, 137.5, 22.0 ],
                                    "text": "dsp in1 0.005 0.2 follow"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note9",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 195.0, 171.0, 144.0, 20.0 ],
                                    "text": "peak envelope of in1"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-new-sec1",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 213.0, 241.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 238.0, 114.0, 22.0 ],
                                    "text": "dsp 440 sawbl 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note2",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 139.0, 239.0, 326.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 268.0, 143.0, 22.0 ],
                                    "text": "dsp 440 0.3 pulsebl 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note3",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 178.0, 269.0, 170.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 298.0, 254.0, 22.0 ],
                                    "text": "dsp 330 110 impulse syncphasor 2 * 1 - 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note4",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 281.0, 299.0, 215.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 328.0, 247.0, 22.0 ],
                                    "text": "dsp 4 impulse 0.05 decay 880 sinosc * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note5",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 275.0, 329.0, 159.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 358.0, 97.0, 22.0 ],
                                    "text": "dsp brown 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note6",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 136.5, 359.0, 293.5, 20.0 ],
                                    "text": "brown noise (-6 dB/oct); pink now -3 dB/oct"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-new-sec10",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 401.0, 280.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 426.0, 350.0, 22.0 ],
                                    "text": "dsp 2 impulse 0.002 decay noise * sr 220 / 0.995 0.3 comb 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note11",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 371.0, 427.0, 179.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 456.0, 374.0, 22.0 ],
                                    "text": "dsp 10 dust 0.05 decay noise * 113 0.6 allpass 337 0.6 allpass 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note12",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 403.0, 457.0, 94.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 486.0, 298.0, 22.0 ],
                                    "text": "dsp noise 0.1 * 0.3 sinosc 40 * 60 + 0.9 0.2 comb 0.2 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note13",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 319.0, 487.0, 166.0, 20.0 ],
                                    "text": "swept comb: fb 0.9, damp 0.2"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-cmp",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 529.0, 183.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 554.0, 197.0, 22.0 ],
                                    "text": "dsp 440 sinosc let s s 0 gt s * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-cmp1-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 222.0, 555.0, 249.0, 20.0 ],
                                    "text": "half-wave rectifier: zero out negative samples"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-new-sec26",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 597.0, 189.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 622.0, 254.0, 22.0 ],
                                    "text": "dsp 440 sinosc let s s s 250 ms delay + 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note27",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 272.0, 623.0, 206.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 652.0, 272.0, 22.0 ],
                                    "text": "dsp 4 impulse 4 counter 5 * 57 + mtof sawbl 0.2 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note28",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 298.0, 653.0, 139.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 682.0, 222.0, 22.0 ],
                                    "text": "dsp 440 sinosc 660 sinosc tuck * + 0.2 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note29",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 239.0, 683.0, 131.0, 20.0 ],
                                    "text": "tuck: a b -> b a b"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-delay",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 663.0, 205.0, 124.5, 20.0 ],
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
                                    "patching_rect": [ 663.0, 230.0, 180.0, 22.0 ],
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
                                    "patching_rect": [ 663.0, 260.0, 219.0, 22.0 ],
                                    "text": "perform noise 10 dust 0.1 decay * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-newdelay",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 663.0, 303.0, 215.5, 20.0 ],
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
                                    "patching_rect": [ 663.0, 328.0, 324.0, 22.0 ],
                                    "text": "dsp 440 sinosc let s s s 0.3 sinosc 20 * 40 + delayf + 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-delayf-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 997.0, 329.0, 213.0, 20.0 ],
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
                                    "patching_rect": [ 663.0, 358.0, 201.0, 22.0 ],
                                    "text": "perform noise 1000 5 svfnotch 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-svfnotch-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 874.0, 359.0, 248.0, 20.0 ],
                                    "text": "svfnotch: band-reject (notch) filter"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-fb",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 663.0, 401.0, 300.0, 20.0 ],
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
                                    "patching_rect": [ 663.0, 426.0, 214.0, 22.0 ],
                                    "text": "dsp 440 fbread1 + sinosc dup fbwrite1"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-fb1-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 887.0, 427.0, 150.5, 20.0 ],
                                    "text": "feedback FM synthesis"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-new-sec14",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 663.0, 469.0, 144.0, 20.0 ],
                                    "text": "EQ and ladder filter"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-msg15",
                                    "linecount": 2,
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 663.0, 494.0, 155.0, 35.0 ],
                                    "text": "dsp noise 0.2 * 1000 2 12 peq"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note15",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 827.0, 495.0, 189.5, 20.0 ],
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
                                    "patching_rect": [ 663.0, 524.0, 214.0, 22.0 ],
                                    "text": "dsp noise 0.2 * 300 0.707 -18 lowshelf"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note16",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 885.0, 525.0, 209.0, 20.0 ],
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
                                    "patching_rect": [ 663.0, 554.0, 220.0, 22.0 ],
                                    "text": "dsp noise 0.1 * 4000 0.707 12 highshelf"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note17",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 892.0, 555.0, 209.0, 20.0 ],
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
                                    "patching_rect": [ 663.0, 584.0, 324.0, 22.0 ],
                                    "text": "dsp 110 sawbl 0.2 sinosc 1500 * 2000 + 0.8 ladder 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note18",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 996.0, 585.0, 209.0, 20.0 ],
                                    "text": "ladder lowpass, swept, res 0.8"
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
                                    "source": [ "obj-fb1", 0 ]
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
                                    "source": [ "obj-line", 0 ]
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
                                    "destination": [ "obj-joy", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-status", 0 ]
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
                                    "source": [ "obj-svfnotch", 0 ]
                                }
                            }
                        ]
                    },
                    "patching_rect": [ 51.0, 97.0, 71.0, 22.0 ],
                    "text": "p advanced"
                }
            },
            {
                "box": {
                    "id": "obj-8",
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
                        "rect": [ 0.0, 26.0, 1329.0, 748.0 ],
                        "showontab": 1,
                        "boxes": [
                            {
                                "box": {
                                    "fontface": 1,
                                    "fontsize": 16.0,
                                    "id": "obj-title",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 15.0, 293.0, 24.0 ],
                                    "text": "joy~ defs -- functions, params, drums"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-3",
                                    "maxclass": "newobj",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "signal" ],
                                    "patching_rect": [ 733.0, 15.0, 66.0, 22.0 ],
                                    "text": "cycle~ 220"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-joy",
                                    "maxclass": "newobj",
                                    "numinlets": 1,
                                    "numoutlets": 3,
                                    "outlettype": [ "signal", "signal", "" ],
                                    "patching_rect": [ 733.0, 50.0, 51.0, 22.0 ],
                                    "text": "joy~ 1 2"
                                }
                            },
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
                                    "patching_rect": [ 733.0, 85.0, 147.0, 47.0 ],
                                    "prototypename": "M4L.live.gain~.H.extended",
                                    "saved_attribute_attributes": {
                                        "valueof": {
                                            "parameter_initial": [ 0.0 ],
                                            "parameter_initial_enable": 1,
                                            "parameter_linknames": 1,
                                            "parameter_longname": "live.gain~[2]",
                                            "parameter_mmax": 30.0,
                                            "parameter_mmin": -70.0,
                                            "parameter_modmode": 0,
                                            "parameter_shortname": "Gain",
                                            "parameter_type": 0,
                                            "parameter_unitstyle": 4
                                        }
                                    },
                                    "varname": "live.gain~[2]"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-1",
                                    "maxclass": "ezdac~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 733.0, 140.0, 45.0, 45.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-2",
                                    "maxclass": "scope~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 893.0, 15.0, 151.0, 134.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-stop",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 1058.0, 15.0, 50.0, 22.0 ],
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
                                    "patching_rect": [ 1118.0, 15.0, 55.0, 22.0 ],
                                    "text": "status"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-info-label",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 1058.0, 50.0, 100.0, 20.0 ],
                                    "text": "info outlet"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-info",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 1058.0, 75.0, 200.0, 22.0 ],
                                    "text": "status 48000. 512 1 2"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-func",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 55.0, 410.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 80.0, 272.0, 22.0 ],
                                    "text": "def osc2 dup 1.003 * sinosc swap sinosc + 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-func-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 297.0, 81.0, 241.5, 20.0 ],
                                    "text": "def -- define once, use in any expr"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-func-use",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 110.0, 137.0, 22.0 ],
                                    "text": "perform 440 osc2 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-load",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 153.0, 365.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 178.0, 102.0, 22.0 ],
                                    "text": "load prelude.dsp"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-load-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 127.0, 179.0, 456.0, 20.0 ],
                                    "text": "load file of def statements from Max search path (also works as 3rd constructor arg)"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-new-sec30",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 221.0, 131.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 246.0, 98.5, 22.0 ],
                                    "text": "def saw sawbl"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note31",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 123.5, 247.0, 306.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 276.0, 72.5, 22.0 ],
                                    "text": "undef saw"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note32",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 97.5, 277.0, 163.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 319.0, 365.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 344.0, 105.0, 22.0 ],
                                    "text": "load drums.dsp"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note34",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 130.0, 345.0, 309.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 374.0, 170.0, 22.0 ],
                                    "text": "dsp 2 impulse kick 0.8 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note35",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 195.0, 375.0, 318.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 404.0, 189.5, 22.0 ],
                                    "text": "dsp 2 impulse 140 tom 0.8 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note36",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 214.5, 405.0, 189.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 434.0, 664.0, 22.0 ],
                                    "text": "dsp 120 4 clock let c c 16 4 0 euclid kick c 16 2 4 euclid snare + c 16 11 0 euclid hat 0.5 * + c 16 3 2 euclid clap 0.5 * + 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note37",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 35.0, 465.0, 443.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 494.0, 560.0, 22.0 ],
                                    "text": "dsp 120 4 clock let c c 16 5 0 euclid kick c 12 7 0 euclid hat 0.5 * + c 10 3 0 euclid 180 tom 0.6 * + 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note38",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 35.0, 525.0, 332.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 554.0, 287.0, 22.0 ],
                                    "text": "dsp 150 4 clock 8 5 6 euclid cowbell 0.6 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note39",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 312.0, 555.0, 189.5, 20.0 ],
                                    "text": "cinquillo E(5,8) at 150 BPM"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-new-sec19",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 205.0, 293.5, 20.0 ],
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
                                    "patching_rect": [ 730.0, 230.0, 390.0, 22.0 ],
                                    "text": "dsp 440 param freq sawbl 2000 param cut 0.7 ladder 0.3 param amp *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note20",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 1125.0, 231.0, 162.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 260.0, 105.0, 22.0 ],
                                    "text": "param freq 220"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note21",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 845.0, 261.0, 241.5, 20.0 ],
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
                                    "patching_rect": [ 730.0, 290.0, 98.5, 22.0 ],
                                    "text": "param amp 0.1"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rp-msg",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 838.5, 290.0, 85.5, 22.0 ],
                                    "text": "resetparams"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rp-note",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 934.0, 291.0, 249.0, 20.0 ],
                                    "text": "restore every param to its default (smoothed)"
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
                                    "patching_rect": [ 730.0, 320.0, 60.0, 22.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-pd-msg",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 800.0, 320.0, 131.0, 22.0 ],
                                    "text": "param freq default"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-pd-note",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 941.0, 321.0, 179.0, 20.0 ],
                                    "text": "restore one param to its default"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-msg24",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 730.0, 350.0, 92.0, 22.0 ],
                                    "text": "param cut $1"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note24",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 832.0, 351.0, 191.5, 20.0 ],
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
                                    "patching_rect": [ 730.0, 380.0, 53.0, 22.0 ],
                                    "text": "params"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note25",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 793.0, 381.0, 239.0, 20.0 ],
                                    "text": "list params -> info outlet and Max console"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-hp-sec",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 423.0, 371.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 448.0, 131.0, 22.0 ],
                                    "text": "def param freq 440"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-hp-note0",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 871.0, 449.0, 271.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 478.0, 234.0, 22.0 ],
                                    "text": "def voice freq sawbl 1500 0.7 ladder 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-hp-note1",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 1027.0, 479.0, 177.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 508.0, 72.5, 22.0 ],
                                    "text": "dsp voice"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-hp-note2",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 812.5, 509.0, 325.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 538.0, 79.0, 22.0 ],
                                    "text": "undef freq"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-hp-note3",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 819.0, 539.0, 273.0, 20.0 ],
                                    "text": "remove it (cleardef removes all defs and params)"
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
                                    "source": [ "obj-load", 0 ]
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
                                    "destination": [ "obj-new-msg24", 0 ],
                                    "source": [ "obj-new-num23", 0 ]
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
                                    "source": [ "obj-rp-msg", 0 ]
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
                                    "source": [ "obj-stop", 0 ]
                                }
                            }
                        ]
                    },
                    "patching_rect": [ 51.0, 133.0, 45.0, 22.0 ],
                    "text": "p defs"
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
                        "rect": [ 0.0, 26.0, 1329.0, 748.0 ],
                        "showontab": 1,
                        "boxes": [
                            {
                                "box": {
                                    "id": "obj-rl21a",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 113.0, 480.0, 20.0 ],
                                    "text": "@timeout <ms> - stop one Joy evaluation after ms (default 1000, 0 = no limit)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl21b",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 133.0, 520.0, 20.0 ],
                                    "text": "@stdlib none|ini|basic - load the Joy library; include also searches the patcher's folder and examples/"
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
                                    "patching_rect": [ 15.0, 15.0, 117.0, 24.0 ],
                                    "text": "joy~ reference"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh0",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 50.0, 47.0, 20.0 ],
                                    "text": "Modes"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl1",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 73.0, 514.5, 20.0 ],
                                    "text": "perform <expr> - compile as DSP; if that fails, run as Joy and loop the stack"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl2",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 93.0, 339.0, 20.0 ],
                                    "text": "dsp <expr> - compile as DSP only, reporting errors"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl3",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 113.0, 462.5, 20.0 ],
                                    "text": "<joy code> - any other message runs as Joy; results stay on the stack"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl4",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 133.0, 365.0, 20.0 ],
                                    "text": "bang - re-run the last perform code (buffer mode only)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl5",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 153.0, 332.5, 20.0 ],
                                    "text": "stop - silence output and forget the perform code"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl6",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 173.0, 189.5, 20.0 ],
                                    "text": "clear - clear the Joy stack"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl7",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 193.0, 488.5, 20.0 ],
                                    "text": "status - post state; send status <sr> <vs> <in> <out> out the info outlet"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh8",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 225.0, 53.0, 20.0 ],
                                    "text": "Params"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl9",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 248.0, 384.5, 20.0 ],
                                    "text": "param <name> <value> - set one param, smoothed over 10 ms"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl10",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 268.0, 371.5, 20.0 ],
                                    "text": "param <name> default - restore one param to its default"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl11",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 288.0, 430.0, 20.0 ],
                                    "text": "params - send param <name> <value> per param out the info outlet"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl12",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 308.0, 430.0, 20.0 ],
                                    "text": "resetparams - restore every param to its default, then list them"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh13",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 340.0, 72.5, 20.0 ],
                                    "text": "Functions"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl14",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 363.0, 417.0, 20.0 ],
                                    "text": "def <name> <body> - define a function, inlined at compile time"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl15",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 383.0, 475.5, 20.0 ],
                                    "text": "def param <name> <number> - declare a header param, readable by any def"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl16",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 403.0, 326.0, 20.0 ],
                                    "text": "undef <name> - remove a function or header param"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl17",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 423.0, 332.5, 20.0 ],
                                    "text": "cleardef - remove all functions and header params"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl18",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 443.0, 449.5, 20.0 ],
                                    "text": "load <file.dsp> - load def lines from a file on the Max search path"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh19",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 720.0, 50.0, 170.0, 20.0 ],
                                    "text": "Arguments and attributes"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl20",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 73.0, 488.5, 20.0 ],
                                    "text": "joy~ <inputs> <outputs> [file.dsp] - default 1 1, max 8; file as for load"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl21",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 93.0, 326.0, 20.0 ],
                                    "text": "@verbose 1 - post compile and evaluation details"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh22",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 720.0, 165.0, 131.0, 20.0 ],
                                    "text": "Inlets and outlets"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl23",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 188.0, 449.5, 20.0 ],
                                    "text": "inlet 1: signal in1 and all messages; inlets 2..N: signals in2..inN"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl24",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 208.0, 475.5, 20.0 ],
                                    "text": "outlets 1..N: signals; last outlet: info (status, param <name> <value>)"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh25",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 720.0, 240.0, 183.0, 20.0 ],
                                    "text": "Name lookup in expressions"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl26",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 263.0, 469.0, 20.0 ],
                                    "text": "keywords, then let names, then defs, then builtins, then header params"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl27",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 283.0, 521.0, 20.0 ],
                                    "text": "keywords cannot be rebound: let param sr ms, stack words, inN fbreadN fbwriteN"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl28",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 303.0, 501.5, 20.0 ],
                                    "text": "a def body sees its own let names and header params, not its caller's names"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh29",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 720.0, 335.0, 124.5, 20.0 ],
                                    "text": "Buffer mode (Joy)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl30",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 358.0, 501.5, 20.0 ],
                                    "text": "each stack value fills one outlet from the left; missing outlets are silent"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl31",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 378.0, 527.5, 20.0 ],
                                    "text": "lists and vectors loop; a number is constant; channels share the longest length"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh32",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 475.0, 241.5, 20.0 ],
                                    "text": "DSP tokens -- inputs in stack order"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl33",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 498.0, 742.0, 20.0 ],
                                    "text": "math (a b): + add  - sub  * mul  / div  pow  min  max  mod  atan2  hypot   |   clip (a lo hi)   mix lerp (a b t)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl34",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 518.0, 1067.0, 20.0 ],
                                    "text": "compare (a b), output 1 or 0: gt lt gte lte eq neq   |   unary (a): neg abs sin cos tan atan tanh exp log sqrt wrap fold floor ceil round sign db2a a2db mtof ftom"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl35",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 538.0, 995.5, 20.0 ],
                                    "text": "generators: sinosc phasor tri saw sawbl impulse (freq)  |  pulse pulsebl (freq duty)  |  syncphasor (freq trig)  |  dust (density)  |  noise pink brown"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl36",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 558.0, 917.5, 20.0 ],
                                    "text": "envelopes, times in seconds: decay line (trig time)  |  ar (trig attack release)  |  adsr (gate a d s r)  |  follow (signal attack release)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl37",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 578.0, 1054.0, 20.0 ],
                                    "text": "filters: onepole hp1 (signal freq)  |  lag (signal time)  |  slew (signal rise fall)  |  svflp svfhp svfbp svfnotch (signal freq Q)  |  ladder (signal freq res)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl38",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 598.0, 566.5, 20.0 ],
                                    "text": "EQ: peq lowshelf highshelf (signal freq Q gain_db)  |  biquad (signal b0 b1 b2 a1 a2)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl39",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 618.0, 833.0, 20.0 ],
                                    "text": "delays, lengths in samples: delay delayf delayc (signal delay)  |  comb (signal delay fb damp)  |  allpass (signal delay gain)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl40",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 638.0, 664.0, 20.0 ],
                                    "text": "utilities: sah (signal trig)  |  latch (signal): holds the last nonzero value  |  counter (trig max)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl41",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 658.0, 657.5, 20.0 ],
                                    "text": "stack: dup swap pop drop over rot nip tuck dup2  |  feedback: fbread1-4 fbwrite1-4, one-block delay"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl42",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 678.0, 924.0, 20.0 ],
                                    "text": "inputs: in1..in8  |  units: sr, <x> ms  |  bind: let <name>, let | n1 n2 |  |  params: <number> param <name>  |  N stack values -> N outlets"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh-buf",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 720.0, 410.0, 105.0, 20.0 ],
                                    "text": "buffer~ access"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl-buf0",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 433.0, 482.0, 20.0 ],
                                    "text": "getbuf <name> - push each channel as a list of floats, channel 1 deepest"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl-buf1",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 453.0, 488.5, 20.0 ],
                                    "text": "putbuf <name> - pop one list per channel, top = last; resizes the buffer~"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl-buf2",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 473.0, 436.5, 20.0 ],
                                    "text": "getbuf then putbuf leaves the buffer unchanged; at most 1M frames"
                                }
                            }
                        ],
                        "lines": []
                    },
                    "patching_rect": [ 52.0, 169.0, 69.0, 22.0 ],
                    "text": "p reference"
                }
            }
        ],
        "lines": [],
        "parameters": {
            "obj-6::obj-5": [ "live.gain~", "Gain", 0 ],
            "obj-7::obj-5": [ "live.gain~[1]", "Gain", 0 ],
            "obj-8::obj-5": [ "live.gain~[2]", "Gain", 0 ],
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