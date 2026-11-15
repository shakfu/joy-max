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
        "rect": [ 551.0, 215.0, 640.0, 480.0 ],
        "boxes": [
            {
                "box": {
                    "id": "obj-34",
                    "maxclass": "incdec",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "outlettype": [ "float" ],
                    "parameter_enable": 0,
                    "patching_rect": [ 84.0, 5.5, 48.0, 36.0 ]
                }
            },
            {
                "box": {
                    "id": "obj-28",
                    "maxclass": "newobj",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "signal" ],
                    "patching_rect": [ 101.0, 402.0, 66.0, 22.0 ],
                    "text": "cycle~ 220"
                }
            },
            {
                "box": {
                    "id": "obj-27",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 542.0, 388.0, 62.0, 22.0 ],
                    "text": "readagain"
                }
            },
            {
                "box": {
                    "id": "obj-25",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 535.0, 361.0, 63.0, 22.0 ],
                    "text": "writeagain"
                }
            },
            {
                "box": {
                    "id": "obj-21",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 144.0, 310.0, 57.0, 20.0 ],
                    "text": "running:"
                }
            },
            {
                "box": {
                    "id": "obj-19",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 203.0, 309.0, 320.0, 22.0 ],
                    "text": "440 sinosc 1 0.01 0.2 ar * 0.3 *"
                }
            },
            {
                "box": {
                    "id": "obj-17",
                    "maxclass": "scope~",
                    "numinlets": 2,
                    "numoutlets": 0,
                    "patching_rect": [ 203.0, 344.0, 320.0, 123.0 ]
                }
            },
            {
                "box": {
                    "id": "obj-16",
                    "maxclass": "number",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "outlettype": [ "", "bang" ],
                    "parameter_enable": 0,
                    "patching_rect": [ 20.0, 11.0, 50.0, 22.0 ]
                }
            },
            {
                "box": {
                    "id": "obj-14",
                    "maxclass": "ezdac~",
                    "numinlets": 2,
                    "numoutlets": 0,
                    "patching_rect": [ 20.0, 422.0, 45.0, 45.0 ]
                }
            },
            {
                "box": {
                    "annotation": "",
                    "clip_size": 1,
                    "display_range": [ -70.0, 30.0 ],
                    "id": "obj-10",
                    "lastchannelcount": 0,
                    "maxclass": "live.gain~",
                    "numinlets": 2,
                    "numoutlets": 5,
                    "orientation": 1,
                    "outlettype": [ "signal", "signal", "", "float", "list" ],
                    "parameter_enable": 1,
                    "patching_rect": [ 20.0, 351.0, 147.0, 49.0 ],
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
                    "id": "obj-5",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 3,
                    "outlettype": [ "signal", "signal", "" ],
                    "patching_rect": [ 20.0, 309.0, 92.0, 22.0 ],
                    "text": "dsp_graph~ 1 2"
                }
            },
            {
                "box": {
                    "code": "1, 440 sinosc 0.3 *;\r2, 440 tri 0.3 *;\r3, 440 saw 0.3 *;\r4, 440 0.5 pulse 0.3 *;\r5, noise 0.2 *;\r6, 100 phasor 2 * 1 - abs;\r7, pink 0.2 *;\r8, 10 dust 0.1 decay;\r9, 440 sinosc dup * 0.3 *;\r10, 69 mtof sinosc 0.3 *;\r11, 440 sinosc 880 tri 0.5 mix 0.3 *;\r12, noise 5000 onepole;\r13, noise 200 hp1;\r14, noise 0.01 lag;\r15, noise 2000 0.707 svflp;\r16, noise 1000 5 svfbp;\r17, noise sign 0.001 0.01 slew;\r18, noise 0.0675 0.135 0.0675 -1.143 0.413 biquad;\r19, 440 sinosc 22050 delay;\r20, noise 10 dust 0.1 decay * 0.3 *;\r21, in1 0.5 *;\r22, in1 2000 0.707 svflp;\r23, 440 sinosc dup 0.3 *;\r24, 440 sinosc 0.3 * 443 sinosc 0.3 *;\r25, 440 fbread1 + sinosc dup fbwrite1;\r26, def osc2 dup 1.003 * sinosc swap sinosc + 0.5 *;\r27, 440 osc2 0.3 *;\r28, load prelude.dsp;\r29, 440 sinosc let | s | s s 0.3 *;\r30, 440 110 200 let | d m c | m sinosc d * c + sinosc 0.3 *;\r31, 440 sinosc let | s | s 0 gt s * 0.3 *;\r32, 440 sinosc 1 0.5 line * 0.3 *;\r33, 440 sinosc 1 0.01 0.2 ar * 0.3 *;\r34, 440 sinosc let s s s 0.3 sinosc 20 * 40 + delayf + 0.5 *;\r35, noise 1000 5 svfnotch 0.3 *;\r",
                    "fontface": 0,
                    "fontname": "<Monospaced>",
                    "fontsize": 12.0,
                    "id": "obj-4",
                    "maxclass": "coll.codebox",
                    "numinlets": 1,
                    "numoutlets": 4,
                    "outlettype": [ "", "", "", "" ],
                    "patching_rect": [ 20.0, 49.0, 567.0, 234.0 ],
                    "saved_object_attributes": {
                        "name": "dsp_cmds",
                        "precision": 6
                    }
                }
            },
            {
                "box": {
                    "id": "obj-3",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 4,
                    "outlettype": [ "", "", "", "" ],
                    "patching_rect": [ 535.0, 440.0, 85.0, 22.0 ],
                    "saved_object_attributes": {
                        "embed": 0,
                        "precision": 6
                    },
                    "text": "coll dsp_cmds"
                }
            }
        ],
        "lines": [
            {
                "patchline": {
                    "destination": [ "obj-14", 1 ],
                    "source": [ "obj-10", 1 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-14", 0 ],
                    "source": [ "obj-10", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-4", 0 ],
                    "source": [ "obj-16", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-3", 0 ],
                    "source": [ "obj-25", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-3", 0 ],
                    "source": [ "obj-27", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-5", 0 ],
                    "source": [ "obj-28", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-16", 0 ],
                    "source": [ "obj-34", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-19", 1 ],
                    "order": 0,
                    "source": [ "obj-4", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-5", 0 ],
                    "order": 1,
                    "source": [ "obj-4", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-10", 1 ],
                    "source": [ "obj-5", 1 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-10", 0 ],
                    "order": 1,
                    "source": [ "obj-5", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-17", 0 ],
                    "order": 0,
                    "source": [ "obj-5", 0 ]
                }
            }
        ],
        "parameters": {
            "obj-10": [ "live.gain~", "Gain", 0 ],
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