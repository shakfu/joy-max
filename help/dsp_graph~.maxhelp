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
        "rect": [ 75.0, 92.0, 1331.0, 774.0 ],
        "showrootpatcherontab": 0,
        "showontab": 0,
        "boxes": [
            {
                "box": {
                    "id": "obj-tab-intro",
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
                        "rect": [ 75.0, 118.0, 1331.0, 748.0 ],
                        "showontab": 1,
                        "visible": 1,
                        "boxes": [
                            {
                                "box": {
                                    "fontface": 1,
                                    "fontsize": 16.0,
                                    "id": "obj-title",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 15.0, 444.0, 24.0 ],
                                    "text": "dsp_graph~ - Compiled DSP graph external for Max/MSP"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-desc",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 45.0, 653.0, 20.0 ],
                                    "text": "Compiles stack-based RPN expressions to a native DSP graph. No Joy dependency. Any message is a DSP expression."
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
                                    "id": "obj-cycle",
                                    "maxclass": "newobj",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "signal" ],
                                    "patching_rect": [ 620.0, 99.0, 66.0, 22.0 ],
                                    "text": "cycle~ 220"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-dg",
                                    "maxclass": "newobj",
                                    "numinlets": 1,
                                    "numoutlets": 3,
                                    "outlettype": [ "signal", "signal", "" ],
                                    "patching_rect": [ 620.0, 134.0, 92.0, 22.0 ],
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
                                    "outlettype": [ "signal", "" ],
                                    "parameter_enable": 0,
                                    "patching_rect": [ 620.0, 169.0, 29.0, 110.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-gain2",
                                    "maxclass": "gain~",
                                    "multichannelvariant": 0,
                                    "numinlets": 1,
                                    "numoutlets": 2,
                                    "outlettype": [ "signal", "" ],
                                    "parameter_enable": 0,
                                    "patching_rect": [ 660.0, 169.0, 29.0, 110.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-dac",
                                    "maxclass": "ezdac~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 620.0, 299.0, 45.0, 45.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-1",
                                    "maxclass": "scope~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 780.0, 99.0, 151.0, 134.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-stop",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 945.0, 99.0, 50.0, 22.0 ],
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
                                    "patching_rect": [ 1005.0, 99.0, 55.0, 22.0 ],
                                    "text": "status"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-info-label",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 945.0, 134.0, 100.0, 20.0 ],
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
                                    "patching_rect": [ 945.0, 159.0, 200.0, 22.0 ]
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-gen",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 100.0, 79.0, 20.0 ],
                                    "text": "Generators"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-sinosc",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 125.0, 103.0, 22.0 ],
                                    "text": "440 sinosc 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-tri",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 155.0, 76.0, 22.0 ],
                                    "text": "440 tri 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-saw",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 185.0, 93.0, 22.0 ],
                                    "text": "440 saw 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-pulse",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 215.0, 120.0, 22.0 ],
                                    "text": "440 0.5 pulse 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-noise",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 245.0, 73.0, 22.0 ],
                                    "text": "noise 0.2 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-pink",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 275.0, 73.0, 22.0 ],
                                    "text": "pink 0.2 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-phasor",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 305.0, 135.0, 22.0 ],
                                    "text": "100 phasor 2 * 1 - abs"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-dust",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 335.0, 114.0, 22.0 ],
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
                                    "patching_rect": [ 15.0, 378.0, 118.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 403.0, 137.0, 22.0 ],
                                    "text": "440 sinosc dup * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-mtof",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 433.0, 114.0, 22.0 ],
                                    "text": "69 mtof sinosc 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-mix",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 463.0, 177.0, 22.0 ],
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
                                    "patching_rect": [ 300.0, 125.0, 129.0, 22.0 ],
                                    "text": "noise 5000 onepole"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-hp1",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 300.0, 155.0, 97.0, 22.0 ],
                                    "text": "noise 200 hp1"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-lag",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 300.0, 185.0, 96.0, 22.0 ],
                                    "text": "noise 0.01 lag"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-svflp",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 300.0, 215.0, 138.0, 22.0 ],
                                    "text": "noise 2000 0.707 svflp"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-svfhp",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 300.0, 245.0, 147.0, 22.0 ],
                                    "text": "noise 2000 0.707 svfhp"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-svfbp",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 300.0, 275.0, 115.0, 22.0 ],
                                    "text": "noise 1000 5 svfbp"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-slew",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 300.0, 305.0, 173.0, 22.0 ],
                                    "text": "noise sign 0.001 0.01 slew"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-biquad",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 300.0, 335.0, 270.0, 22.0 ],
                                    "text": "noise 0.0675 0.135 0.0675 -1.143 0.413 biquad"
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
                                    "patching_rect": [ 300.0, 403.0, 61.0, 22.0 ],
                                    "text": "in1 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-input2",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 300.0, 433.0, 127.0, 22.0 ],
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
                                    "patching_rect": [ 15.0, 500.0, 365.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 525.0, 129.0, 22.0 ],
                                    "text": "440 sinosc dup 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-stereo-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 154.0, 526.0, 410.5, 20.0 ],
                                    "text": "2 values on stack -> output 1: full sine, output 2: 0.3x sine"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-stereo-detune",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 555.0, 185.0, 22.0 ],
                                    "text": "440 sinosc 0.3 * 443 sinosc 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-stereo-detune-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 210.0, 556.0, 332.5, 20.0 ],
                                    "text": "stereo detuned pair -- L and R slightly different"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-macro",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 598.0, 254.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 623.0, 151.0, 22.0 ],
                                    "text": "440 sinosc let | s | s s 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-macro1-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 176.0, 624.0, 293.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 653.0, 305.0, 22.0 ],
                                    "text": "440 110 200 let | d m c | m sinosc d * c + sinosc 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-multilet-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 330.0, 654.0, 254.5, 20.0 ],
                                    "text": "multi-name let: bind 3 values at once"
                                }
                            }
                        ],
                        "lines": [
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-biquad", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "source": [ "obj-cycle", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-1", 0 ],
                                    "order": 0,
                                    "source": [ "obj-dg", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-gain", 0 ],
                                    "order": 1,
                                    "source": [ "obj-dg", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-gain2", 0 ],
                                    "source": [ "obj-dg", 1 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-info", 1 ],
                                    "source": [ "obj-dg", 2 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-dup", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-dust", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dac", 0 ],
                                    "source": [ "obj-gain", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dac", 1 ],
                                    "source": [ "obj-gain2", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-hp1", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-input1", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-input2", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-lag", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-macro1", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-mix", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-mtof", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-multilet", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-noise", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-onepole", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-phasor", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-pink", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-pulse", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-saw", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-sinosc", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-slew", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-status", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-stereo", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-stereo-detune", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-stop", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-svfbp", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-svfhp", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-svflp", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-tri", 0 ]
                                }
                            }
                        ]
                    },
                    "patching_rect": [ 51.0, 61.0, 80.0, 22.0 ],
                    "text": "p intro"
                }
            },
            {
                "box": {
                    "id": "obj-tab-advanced",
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
                        "rect": [ 0.0, 26.0, 1331.0, 748.0 ],
                        "showontab": 1,
                        "visible": 1,
                        "boxes": [
                            {
                                "box": {
                                    "fontface": 1,
                                    "fontsize": 16.0,
                                    "id": "obj-title",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 15.0, 534.0, 24.0 ],
                                    "text": "dsp_graph~ advanced -- envelopes, oscillators, delays, feedback, EQ"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-cycle",
                                    "maxclass": "newobj",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "signal" ],
                                    "patching_rect": [ 900.0, 15.0, 66.0, 22.0 ],
                                    "text": "cycle~ 220"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-dg",
                                    "maxclass": "newobj",
                                    "numinlets": 1,
                                    "numoutlets": 3,
                                    "outlettype": [ "signal", "signal", "" ],
                                    "patching_rect": [ 900.0, 50.0, 92.0, 22.0 ],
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
                                    "outlettype": [ "signal", "" ],
                                    "parameter_enable": 0,
                                    "patching_rect": [ 900.0, 85.0, 29.0, 110.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-gain2",
                                    "maxclass": "gain~",
                                    "multichannelvariant": 0,
                                    "numinlets": 1,
                                    "numoutlets": 2,
                                    "outlettype": [ "signal", "" ],
                                    "parameter_enable": 0,
                                    "patching_rect": [ 940.0, 85.0, 29.0, 110.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-dac",
                                    "maxclass": "ezdac~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 985.0, 85.0, 45.0, 45.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-1",
                                    "maxclass": "scope~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 1060.0, 15.0, 151.0, 134.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-stop",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 1225.0, 15.0, 50.0, 22.0 ],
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
                                    "patching_rect": [ 1285.0, 15.0, 55.0, 22.0 ],
                                    "text": "status"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-info-label",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 1225.0, 50.0, 100.0, 20.0 ],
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
                                    "patching_rect": [ 1225.0, 75.0, 200.0, 22.0 ]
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
                                    "patching_rect": [ 15.0, 80.0, 175.0, 22.0 ],
                                    "text": "440 sinosc 1 0.5 line * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-line-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 200.0, 81.0, 196.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 110.0, 191.0, 22.0 ],
                                    "text": "440 sinosc 1 0.01 0.2 ar * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-ar-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 216.0, 111.0, 209.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 140.0, 371.5, 22.0 ],
                                    "text": "2 phasor 0.5 lt 0.01 0.1 0.6 0.3 adsr 220 sawbl * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note8",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 396.5, 141.0, 287.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 170.0, 144.0, 22.0 ],
                                    "text": "in1 0.005 0.2 follow"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note9",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 169.0, 171.0, 144.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 238.0, 111.5, 22.0 ],
                                    "text": "440 sawbl 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note2",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 136.5, 239.0, 326.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 268.0, 150.5, 22.0 ],
                                    "text": "440 0.3 pulsebl 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note3",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 175.5, 269.0, 170.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 298.0, 274.0, 22.0 ],
                                    "text": "330 110 impulse syncphasor 2 * 1 - 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note4",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 299.0, 299.0, 254.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 328.0, 267.5, 22.0 ],
                                    "text": "4 impulse 0.05 decay 880 sinosc * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note5",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 292.5, 329.0, 196.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 358.0, 85.5, 22.0 ],
                                    "text": "brown 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note6",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 110.5, 359.0, 293.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 426.0, 397.5, 22.0 ],
                                    "text": "2 impulse 0.002 decay noise * sr 220 / 0.995 0.3 comb 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note11",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 422.5, 427.0, 209.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 456.0, 430.0, 22.0 ],
                                    "text": "10 dust 0.05 decay noise * 113 0.6 allpass 337 0.6 allpass 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note12",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 455.0, 457.0, 228.5, 20.0 ],
                                    "text": "allpass diffusion of noise bursts"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-msg13",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 486.0, 345.5, 22.0 ],
                                    "text": "noise 0.1 * 0.3 sinosc 40 * 60 + 0.9 0.2 comb 0.2 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note13",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 370.5, 487.0, 196.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 554.0, 182.0, 22.0 ],
                                    "text": "440 sinosc let | s | s 0 gt s * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-cmp1-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 207.0, 555.0, 313.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 622.0, 280.5, 22.0 ],
                                    "text": "440 sinosc let s s s 250 ms delay + 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note27",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 305.5, 623.0, 235.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 652.0, 306.5, 22.0 ],
                                    "text": "4 impulse 4 counter 5 * 57 + mtof sawbl 0.2 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note28",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 331.5, 653.0, 170.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 682.0, 248.0, 22.0 ],
                                    "text": "440 sinosc 660 sinosc tuck * + 0.2 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note29",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 273.0, 683.0, 131.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 210.0, 124.5, 20.0 ],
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
                                    "patching_rect": [ 730.0, 235.0, 151.0, 22.0 ],
                                    "text": "440 sinosc 22050 delay"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-decay",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 730.0, 265.0, 183.0, 22.0 ],
                                    "text": "noise 10 dust 0.1 decay * 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-section-newdelay",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 308.0, 215.5, 20.0 ],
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
                                    "patching_rect": [ 730.0, 333.0, 340.0, 22.0 ],
                                    "text": "440 sinosc let s s s 0.3 sinosc 20 * 40 + delayf + 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-delayf-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 1080.0, 334.0, 280.5, 20.0 ],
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
                                    "patching_rect": [ 730.0, 363.0, 175.0, 22.0 ],
                                    "text": "noise 1000 5 svfnotch 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-svfnotch-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 915.0, 364.0, 248.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 406.0, 300.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 431.0, 200.0, 22.0 ],
                                    "text": "440 fbread1 + sinosc dup fbwrite1"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-fb1-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 940.0, 432.0, 332.5, 20.0 ],
                                    "text": "feedback FM -- fbread1 modulates sinosc frequency"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-new-sec14",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 474.0, 144.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 499.0, 176.5, 22.0 ],
                                    "text": "noise 0.2 * 1000 2 12 peq"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note15",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 916.5, 500.0, 189.5, 20.0 ],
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
                                    "patching_rect": [ 730.0, 529.0, 235.0, 22.0 ],
                                    "text": "noise 0.2 * 300 0.707 -18 lowshelf"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note16",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 975.0, 530.0, 209.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 559.0, 241.5, 22.0 ],
                                    "text": "noise 0.1 * 4000 0.707 12 highshelf"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note17",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 981.5, 560.0, 209.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 589.0, 345.5, 22.0 ],
                                    "text": "110 sawbl 0.2 sinosc 1500 * 2000 + 0.8 ladder 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note18",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 1085.5, 590.0, 209.0, 20.0 ],
                                    "text": "ladder lowpass, swept, res 0.8"
                                }
                            }
                        ],
                        "lines": [
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-ar", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-cmp1", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "source": [ "obj-cycle", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-decay", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-delay", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-delayf", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-1", 0 ],
                                    "order": 0,
                                    "source": [ "obj-dg", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-gain", 0 ],
                                    "order": 1,
                                    "source": [ "obj-dg", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-gain2", 0 ],
                                    "source": [ "obj-dg", 1 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-info", 1 ],
                                    "source": [ "obj-dg", 2 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-fb1", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dac", 0 ],
                                    "source": [ "obj-gain", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dac", 1 ],
                                    "source": [ "obj-gain2", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-line", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg11", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg12", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg13", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg15", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg16", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg17", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg18", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg2", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg27", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg28", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg29", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg3", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg4", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg5", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg6", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg8", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg9", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-status", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-stop", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-svfnotch", 0 ]
                                }
                            }
                        ]
                    },
                    "patching_rect": [ 51.0, 97.0, 80.0, 22.0 ],
                    "text": "p advanced"
                }
            },
            {
                "box": {
                    "id": "obj-tab-defs",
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
                        "rect": [ 0.0, 26.0, 1331.0, 748.0 ],
                        "showontab": 1,
                        "visible": 1,
                        "boxes": [
                            {
                                "box": {
                                    "fontface": 1,
                                    "fontsize": 16.0,
                                    "id": "obj-title",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 15.0, 352.0, 24.0 ],
                                    "text": "dsp_graph~ defs -- functions, params, drums"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-cycle",
                                    "maxclass": "newobj",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "signal" ],
                                    "patching_rect": [ 737.0, 15.0, 66.0, 22.0 ],
                                    "text": "cycle~ 220"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-dg",
                                    "maxclass": "newobj",
                                    "numinlets": 1,
                                    "numoutlets": 3,
                                    "outlettype": [ "signal", "signal", "" ],
                                    "patching_rect": [ 737.0, 50.0, 92.0, 22.0 ],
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
                                    "outlettype": [ "signal", "" ],
                                    "parameter_enable": 0,
                                    "patching_rect": [ 737.0, 85.0, 29.0, 110.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-gain2",
                                    "maxclass": "gain~",
                                    "multichannelvariant": 0,
                                    "numinlets": 1,
                                    "numoutlets": 2,
                                    "outlettype": [ "signal", "" ],
                                    "parameter_enable": 0,
                                    "patching_rect": [ 777.0, 85.0, 29.0, 110.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-dac",
                                    "maxclass": "ezdac~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 822.0, 85.0, 45.0, 45.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-1",
                                    "maxclass": "scope~",
                                    "numinlets": 2,
                                    "numoutlets": 0,
                                    "patching_rect": [ 897.0, 15.0, 151.0, 134.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-stop",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 1062.0, 15.0, 50.0, 22.0 ],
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
                                    "patching_rect": [ 1122.0, 15.0, 55.0, 22.0 ],
                                    "text": "status"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-info-label",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 1062.0, 50.0, 100.0, 20.0 ],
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
                                    "patching_rect": [ 1062.0, 75.0, 200.0, 22.0 ]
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
                                    "patching_rect": [ 15.0, 80.0, 275.0, 22.0 ],
                                    "text": "def osc2 dup 1.003 * sinosc swap sinosc + 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-func-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 300.0, 81.0, 339.0, 20.0 ],
                                    "text": "def persists -- define once, use in any expression"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-func-use",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 15.0, 110.0, 92.0, 22.0 ],
                                    "text": "440 osc2 0.3 *"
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
                                    "patching_rect": [ 15.0, 178.0, 103.0, 22.0 ],
                                    "text": "load prelude.dsp"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-load-comment",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 128.0, 179.0, 560.0, 20.0 ],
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
                                    "id": "obj-hp-sec",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 319.0, 430.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 344.0, 131.0, 22.0 ],
                                    "text": "def param freq 440"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-hp-note0",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 156.0, 345.0, 319.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 374.0, 287.0, 22.0 ],
                                    "text": "def voice freq sawbl 1500 0.7 ladder 0.3 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-hp-note1",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 312.0, 375.0, 202.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 404.0, 46.5, 22.0 ],
                                    "text": "voice"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-hp-note2",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 71.5, 405.0, 417.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 434.0, 79.0, 22.0 ],
                                    "text": "undef freq"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-hp-note3",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 104.0, 435.0, 326.0, 20.0 ],
                                    "text": "remove it (cleardef removes all defs and params)"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-new-sec19",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 210.0, 293.5, 20.0 ],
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
                                    "patching_rect": [ 730.0, 235.0, 417.0, 22.0 ],
                                    "text": "440 param freq sawbl 2000 param cut 0.7 ladder 0.3 param amp *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note20",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 1157.0, 236.0, 196.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 265.0, 105.0, 22.0 ],
                                    "text": "param freq 220"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note21",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 845.0, 266.0, 241.5, 20.0 ],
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
                                    "patching_rect": [ 730.0, 295.0, 98.5, 22.0 ],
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
                                    "patching_rect": [ 838.5, 295.0, 85.5, 22.0 ],
                                    "text": "resetparams"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rp-note",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 934.0, 296.0, 306.5, 20.0 ],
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
                                    "patching_rect": [ 730.0, 325.0, 60.0, 22.0 ]
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-pd-msg",
                                    "maxclass": "message",
                                    "numinlets": 2,
                                    "numoutlets": 1,
                                    "outlettype": [ "" ],
                                    "patching_rect": [ 800.0, 325.0, 131.0, 22.0 ],
                                    "text": "param freq default"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-pd-note",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 941.0, 326.0, 222.0, 20.0 ],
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
                                    "patching_rect": [ 730.0, 355.0, 92.0, 22.0 ],
                                    "text": "param cut $1"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note24",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 832.0, 356.0, 215.5, 20.0 ],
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
                                    "patching_rect": [ 730.0, 385.0, 53.0, 22.0 ],
                                    "text": "params"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note25",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 793.0, 386.0, 287.0, 20.0 ],
                                    "text": "list params -> info outlet and Max console"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-new-sec33",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 477.0, 365.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 502.0, 105.0, 22.0 ],
                                    "text": "load drums.dsp"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note34",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 130.0, 503.0, 378.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 532.0, 144.0, 22.0 ],
                                    "text": "2 impulse kick 0.8 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note35",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 169.0, 533.0, 404.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 562.0, 163.5, 22.0 ],
                                    "text": "2 impulse 140 tom 0.8 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note36",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 188.5, 563.0, 189.5, 20.0 ],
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
                                    "patching_rect": [ 15.0, 592.0, 645.0, 22.0 ],
                                    "text": "120 4 clock let c c 16 4 0 euclid kick c 16 2 4 euclid snare + c 16 11 0 euclid hat 0.5 * + c 16 3 2 euclid clap 0.5 * + 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note37",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 667.0, 593.0, 355.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 622.0, 537.0, 22.0 ],
                                    "text": "120 4 clock let c c 16 5 0 euclid kick c 12 7 0 euclid hat 0.5 * + c 10 3 0 euclid 180 tom 0.6 * + 0.5 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note38",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 563.0, 623.0, 278.0, 20.0 ],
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
                                    "patching_rect": [ 15.0, 652.0, 261.0, 22.0 ],
                                    "text": "150 4 clock 8 5 6 euclid cowbell 0.6 *"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-new-note39",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 286.0, 653.0, 189.5, 20.0 ],
                                    "text": "cinquillo E(5,8) at 150 BPM"
                                }
                            }
                        ],
                        "lines": [
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "source": [ "obj-cycle", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-1", 0 ],
                                    "order": 0,
                                    "source": [ "obj-dg", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-gain", 0 ],
                                    "order": 1,
                                    "source": [ "obj-dg", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-gain2", 0 ],
                                    "source": [ "obj-dg", 1 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-info", 1 ],
                                    "source": [ "obj-dg", 2 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-func-def", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-func-use", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dac", 0 ],
                                    "source": [ "obj-gain", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dac", 1 ],
                                    "source": [ "obj-gain2", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-hp-msg0", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-hp-msg1", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-hp-msg2", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-hp-msg3", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-load", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg20", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg21", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg22", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg24", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg25", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg31", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg32", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg34", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg35", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg36", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg37", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-new-msg38", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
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
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-pd-msg", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-rp-msg", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-status", 0 ]
                                }
                            },
                            {
                                "patchline": {
                                    "destination": [ "obj-dg", 0 ],
                                    "hidden": 1,
                                    "source": [ "obj-stop", 0 ]
                                }
                            }
                        ]
                    },
                    "patching_rect": [ 51.0, 133.0, 80.0, 22.0 ],
                    "text": "p defs"
                }
            },
            {
                "box": {
                    "id": "obj-tab-reference",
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
                        "rect": [ 0.0, 26.0, 1331.0, 748.0 ],
                        "showontab": 1,
                        "visible": 1,
                        "boxes": [
                            {
                                "box": {
                                    "fontface": 1,
                                    "fontsize": 16.0,
                                    "id": "obj-title",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 15.0, 176.0, 24.0 ],
                                    "text": "dsp_graph~ reference"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh0",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 50.0, 85.5, 20.0 ],
                                    "text": "Expressions"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl1",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 73.0, 462.5, 20.0 ],
                                    "text": "<expr> - any other message compiles an RPN DSP expression and runs it"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl2",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 93.0, 274.0, 20.0 ],
                                    "text": "stop - silence output and free the graph"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl3",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 113.0, 488.5, 20.0 ],
                                    "text": "status - post state; send status <sr> <vs> <in> <out> out the info outlet"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh4",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 145.0, 53.0, 20.0 ],
                                    "text": "Params"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl5",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 168.0, 384.5, 20.0 ],
                                    "text": "param <name> <value> - set one param, smoothed over 10 ms"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl6",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 188.0, 371.5, 20.0 ],
                                    "text": "param <name> default - restore one param to its default"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl7",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 208.0, 430.0, 20.0 ],
                                    "text": "params - send param <name> <value> per param out the info outlet"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl8",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 228.0, 430.0, 20.0 ],
                                    "text": "resetparams - restore every param to its default, then list them"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh9",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 260.0, 72.5, 20.0 ],
                                    "text": "Functions"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl10",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 283.0, 417.0, 20.0 ],
                                    "text": "def <name> <body> - define a function, inlined at compile time"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl11",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 303.0, 475.5, 20.0 ],
                                    "text": "def param <name> <number> - declare a header param, readable by any def"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl12",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 323.0, 326.0, 20.0 ],
                                    "text": "undef <name> - remove a function or header param"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl13",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 343.0, 332.5, 20.0 ],
                                    "text": "cleardef - remove all functions and header params"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl14",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 363.0, 449.5, 20.0 ],
                                    "text": "load <file.dsp> - load def lines from a file on the Max search path"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh15",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 720.0, 50.0, 170.0, 20.0 ],
                                    "text": "Arguments and attributes"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl16",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 73.0, 527.5, 20.0 ],
                                    "text": "dsp_graph~ <inputs> <outputs> [file.dsp] - default 1 1, max 8; file as for load"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl17",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 93.0, 228.5, 20.0 ],
                                    "text": "@verbose 1 - post compile details"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh18",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 720.0, 125.0, 131.0, 20.0 ],
                                    "text": "Inlets and outlets"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl19",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 148.0, 449.5, 20.0 ],
                                    "text": "inlet 1: signal in1 and all messages; inlets 2..N: signals in2..inN"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl20",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 168.0, 475.5, 20.0 ],
                                    "text": "outlets 1..N: signals; last outlet: info (status, param <name> <value>)"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh21",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 720.0, 200.0, 183.0, 20.0 ],
                                    "text": "Name lookup in expressions"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl22",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 223.0, 469.0, 20.0 ],
                                    "text": "keywords, then let names, then defs, then builtins, then header params"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl23",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 243.0, 521.0, 20.0 ],
                                    "text": "keywords cannot be rebound: let param sr ms, stack words, inN fbreadN fbwriteN"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl24",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 730.0, 263.0, 501.5, 20.0 ],
                                    "text": "a def body sees its own let names and header params, not its caller's names"
                                }
                            },
                            {
                                "box": {
                                    "fontface": 1,
                                    "id": "obj-rh25",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 15.0, 395.0, 241.5, 20.0 ],
                                    "text": "DSP tokens -- inputs in stack order"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl26",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 418.0, 742.0, 20.0 ],
                                    "text": "math (a b): + add  - sub  * mul  / div  pow  min  max  mod  atan2  hypot   |   clip (a lo hi)   mix lerp (a b t)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl27",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 438.0, 1067.0, 20.0 ],
                                    "text": "compare (a b), output 1 or 0: gt lt gte lte eq neq   |   unary (a): neg abs sin cos tan atan tanh exp log sqrt wrap fold floor ceil round sign db2a a2db mtof ftom"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl28",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 458.0, 995.5, 20.0 ],
                                    "text": "generators: sinosc phasor tri saw sawbl impulse (freq)  |  pulse pulsebl (freq duty)  |  syncphasor (freq trig)  |  dust (density)  |  noise pink brown"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl29",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 478.0, 917.5, 20.0 ],
                                    "text": "envelopes, times in seconds: decay line (trig time)  |  ar (trig attack release)  |  adsr (gate a d s r)  |  follow (signal attack release)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl30",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 498.0, 1054.0, 20.0 ],
                                    "text": "filters: onepole hp1 (signal freq)  |  lag (signal time)  |  slew (signal rise fall)  |  svflp svfhp svfbp svfnotch (signal freq Q)  |  ladder (signal freq res)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl31",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 518.0, 566.5, 20.0 ],
                                    "text": "EQ: peq lowshelf highshelf (signal freq Q gain_db)  |  biquad (signal b0 b1 b2 a1 a2)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl32",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 538.0, 833.0, 20.0 ],
                                    "text": "delays, lengths in samples: delay delayf delayc (signal delay)  |  comb (signal delay fb damp)  |  allpass (signal delay gain)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl33",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 558.0, 664.0, 20.0 ],
                                    "text": "utilities: sah (signal trig)  |  latch (signal): holds the last nonzero value  |  counter (trig max)"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl34",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 578.0, 657.5, 20.0 ],
                                    "text": "stack: dup swap pop drop over rot nip tuck dup2  |  feedback: fbread1-4 fbwrite1-4, one-block delay"
                                }
                            },
                            {
                                "box": {
                                    "id": "obj-rl35",
                                    "maxclass": "comment",
                                    "numinlets": 1,
                                    "numoutlets": 0,
                                    "patching_rect": [ 25.0, 598.0, 924.0, 20.0 ],
                                    "text": "inputs: in1..in8  |  units: sr, <x> ms  |  bind: let <name>, let | n1 n2 |  |  params: <number> param <name>  |  N stack values -> N outlets"
                                }
                            }
                        ],
                        "lines": []
                    },
                    "patching_rect": [ 51.0, 169.0, 80.0, 22.0 ],
                    "text": "p reference"
                }
            }
        ],
        "lines": [],
        "autosave": 0
    }
}