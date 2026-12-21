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
        "rect": [ 100.0, 99.0, 1230.0, 430.0 ],
        "boxes": [
            {
                "box": {
                    "id": "obj-4",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 531.0, 317.0, 31.0, 22.0 ],
                    "text": "stop"
                }
            },
            {
                "box": {
                    "id": "obj-2",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 950.0, 312.0, 38.0, 22.0 ],
                    "text": "stop"
                }
            },
            {
                "box": {
                    "fontsize": 14.0,
                    "id": "obj-title",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 24.0, 8.0, 420.0, 22.0 ],
                    "text": "joy_code: a Joy and DSP editor in Max"
                }
            },
            {
                "box": {
                    "id": "obj-note",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 24.0, 34.0, 760.0, 20.0 ],
                    "text": "Each evaluation sends `code <text>`. [joy] runs every statement; [dsp_graph~] and [joy~] define the def lines and compile the rest."
                }
            },
            {
                "box": {
                    "attr": "theme",
                    "id": "obj-attr1",
                    "maxclass": "attrui",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "parameter_enable": 0,
                    "patching_rect": [ 24.0, 62.0, 380.0, 22.0 ]
                }
            },
            {
                "box": {
                    "file": "",
                    "id": "obj-ed1",
                    "joy_code_caret": 116,
                    "joy_code_scroll": 0.0,
                    "joy_code_text": "# Cmd-Return evaluates the unit under the caret: the run of\n# items up to its '.'. Shift-Return: the line. Shift-Cmd-Return: all.\nDEFINE\n    sq == dup *;\n    cube == dup sq * .\n\n[1 2 3 4] [cube] map .\n",
                    "maxclass": "joy_code",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 24.0, 90.0, 380.0, 220.0 ],
                    "snippets": ""
                }
            },
            {
                "box": {
                    "id": "obj-joy",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "outlettype": [ "", "" ],
                    "patching_rect": [ 24.0, 322.0, 40.0, 22.0 ],
                    "text": "joy"
                }
            },
            {
                "box": {
                    "id": "obj-print",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 24.0, 356.0, 60.0, 22.0 ],
                    "text": "print joy"
                }
            },
            {
                "box": {
                    "id": "obj-print-err",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 100.0, 356.0, 85.0, 22.0 ],
                    "text": "print joy-err"
                }
            },
            {
                "box": {
                    "attr": "dialect",
                    "id": "obj-attr2",
                    "maxclass": "attrui",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "parameter_enable": 0,
                    "patching_rect": [ 424.0, 62.0, 380.0, 22.0 ]
                }
            },
            {
                "box": {
                    "dialect": "dsp",
                    "file": "",
                    "id": "obj-ed2",
                    "joy_code_caret": 154,
                    "joy_code_scroll": 0.0,
                    "joy_code_text": "# @dialect dsp: def lines define, the other lines\n# of a paragraph compile as one expression.\ndef voice 220 sawbl 1200 0.6 ladder\n\nvoice 0.5 param gain *\n",
                    "maxclass": "joy_code",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 424.0, 90.0, 380.0, 220.0 ],
                    "snippets": ""
                }
            },
            {
                "box": {
                    "id": "obj-dg",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "outlettype": [ "signal", "" ],
                    "patching_rect": [ 424.0, 322.0, 100.0, 22.0 ],
                    "saved_object_attributes": {
                        "parameter_enable": 0,
                        "parameter_mappable": 0
                    },
                    "text": "dsp_graph~ 1 1"
                }
            },
            {
                "box": {
                    "id": "obj-dac",
                    "maxclass": "ezdac~",
                    "numinlets": 2,
                    "numoutlets": 0,
                    "patching_rect": [ 424.0, 356.0, 45.0, 45.0 ]
                }
            },
            {
                "box": {
                    "id": "obj-print-dg",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 540.0, 356.0, 70.0, 22.0 ],
                    "text": "print dsp"
                }
            },
            {
                "box": {
                    "id": "obj-note3",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 824.0, 62.0, 380.0, 20.0 ],
                    "text": "[joy~]: DSP first, else Joy into a looped sample buffer."
                }
            },
            {
                "box": {
                    "file": "",
                    "id": "obj-ed3",
                    "joy_code_caret": 134,
                    "joy_code_scroll": 0.0,
                    "joy_code_text": "# [joy~] tries DSP first. This block is\n# not DSP, so it runs as Joy. The list\n# left on the stack loops as a wavetable:\n# 100 samples of a falling saw.\n# Cmd-Shift-Return sends the block.\nDEFINE\n    saw == dup size 0.004 * 0.2 - swons .\n\n[] 100 [saw] times .\n\n\n",
                    "maxclass": "joy_code",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 824.0, 90.0, 380.0, 220.0 ],
                    "snippets": ""
                }
            },
            {
                "box": {
                    "id": "obj-jt",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "outlettype": [ "signal", "" ],
                    "patching_rect": [ 824.0, 322.0, 70.0, 22.0 ],
                    "saved_object_attributes": {
                        "parameter_enable": 0,
                        "parameter_mappable": 0
                    },
                    "text": "joy~ 1 1"
                }
            },
            {
                "box": {
                    "id": "obj-dac3",
                    "maxclass": "ezdac~",
                    "numinlets": 2,
                    "numoutlets": 0,
                    "patching_rect": [ 824.0, 356.0, 45.0, 45.0 ]
                }
            },
            {
                "box": {
                    "id": "obj-print-jt",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 940.0, 356.0, 70.0, 22.0 ],
                    "text": "print joy~"
                }
            }
        ],
        "lines": [
            {
                "patchline": {
                    "destination": [ "obj-jt", 0 ],
                    "source": [ "obj-2", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-dg", 0 ],
                    "source": [ "obj-4", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-ed1", 0 ],
                    "source": [ "obj-attr1", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-ed2", 0 ],
                    "source": [ "obj-attr2", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-dac", 1 ],
                    "order": 0,
                    "source": [ "obj-dg", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-dac", 0 ],
                    "order": 1,
                    "source": [ "obj-dg", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-print-dg", 0 ],
                    "source": [ "obj-dg", 1 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-ed1", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-dg", 0 ],
                    "source": [ "obj-ed2", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-jt", 0 ],
                    "source": [ "obj-ed3", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-print", 0 ],
                    "source": [ "obj-joy", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-print-err", 0 ],
                    "source": [ "obj-joy", 1 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-dac3", 1 ],
                    "order": 0,
                    "source": [ "obj-jt", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-dac3", 0 ],
                    "order": 1,
                    "source": [ "obj-jt", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-print-jt", 0 ],
                    "source": [ "obj-jt", 1 ]
                }
            }
        ],
        "autosave": 0
    }
}