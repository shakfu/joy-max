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
        "rect": [ 100.0, 100.0, 800.0, 660.0 ],
        "boxes": [
            {
                "box": {
                    "id": "obj-help6",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 30.0, 477.0, 500.0, 20.0 ],
                    "text": "load <file> - run a Joy file found by Max's file search"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section3",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 507.0, 300.0, 20.0 ],
                    "text": "Attributes:"
                }
            },
            {
                "box": {
                    "id": "obj-attr1",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 30.0, 532.0, 560.0, 20.0 ],
                    "text": "@timeout <ms> - stop one evaluation after ms (default 1000, 0 = no limit)"
                }
            },
            {
                "box": {
                    "id": "obj-attr2",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 30.0, 552.0, 560.0, 20.0 ],
                    "text": "@stdlib none|ini|basic - load inilib; basic adds agglib, seqlib and numlib"
                }
            },
            {
                "box": {
                    "id": "obj-attr3",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 30.0, 572.0, 560.0, 20.0 ],
                    "text": "include and libload also search the patcher's folder, examples/ and the Joy library"
                }
            },
            {
                "box": {
                    "id": "obj-7",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 317.0, 103.0, 109.0, 22.0 ],
                    "text": "1 put . 2 put . 3 put"
                }
            },
            {
                "box": {
                    "id": "obj-5",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 150.0, 103.0, 150.0, 22.0 ],
                    "text": "DEFINE sq == dup * . 7 sq"
                }
            },
            {
                "box": {
                    "id": "obj-2",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 75.0, 103.0, 67.0, 22.0 ],
                    "text": "1 2 + . 10 *"
                }
            },
            {
                "box": {
                    "id": "obj-3",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 30.0, 249.0, 79.0, 22.0 ],
                    "text": "loadmess set"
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
                    "patching_rect": [ 15.0, 15.0, 300.0, 24.0 ],
                    "text": "joy - Joy language interpreter for Max"
                }
            },
            {
                "box": {
                    "id": "obj-desc",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 45.0, 500.0, 20.0 ],
                    "text": "Evaluate Joy code and output results as Max messages"
                }
            },
            {
                "box": {
                    "id": "obj-msg1",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 30.0, 137.0, 43.0, 22.0 ],
                    "text": "2 3 +"
                }
            },
            {
                "box": {
                    "id": "obj-msg2",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 150.0, 137.0, 120.0, 22.0 ],
                    "text": "[1 2 3] [4 5 6] concat"
                }
            },
            {
                "box": {
                    "id": "obj-msg3",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 290.0, 137.0, 120.0, 22.0 ],
                    "text": "[1 2 3 4 5] 0 [+] fold"
                }
            },
            {
                "box": {
                    "id": "obj-bang",
                    "maxclass": "button",
                    "numinlets": 1,
                    "numoutlets": 1,
                    "outlettype": [ "bang" ],
                    "parameter_enable": 0,
                    "patching_rect": [ 430.0, 137.0, 24.0, 24.0 ]
                }
            },
            {
                "box": {
                    "id": "obj-clear",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 470.0, 137.0, 50.0, 22.0 ],
                    "text": "clear"
                }
            },
            {
                "box": {
                    "id": "obj-stack",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 530.0, 137.0, 50.0, 22.0 ],
                    "text": "stack"
                }
            },
            {
                "box": {
                    "id": "obj-reset",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 590.0, 137.0, 50.0, 22.0 ],
                    "text": "reset"
                }
            },
            {
                "box": {
                    "id": "obj-joy",
                    "maxclass": "newobj",
                    "numinlets": 1,
                    "numoutlets": 2,
                    "outlettype": [ "", "" ],
                    "patching_rect": [ 30.0, 197.0, 420.0, 22.0 ],
                    "text": "joy"
                }
            },
            {
                "box": {
                    "id": "obj-result",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 30.0, 287.0, 200.0, 22.0 ]
                }
            },
            {
                "box": {
                    "id": "obj-error",
                    "maxclass": "message",
                    "numinlets": 2,
                    "numoutlets": 1,
                    "outlettype": [ "" ],
                    "patching_rect": [ 250.0, 287.0, 200.0, 22.0 ]
                }
            },
            {
                "box": {
                    "id": "obj-result-label",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 30.0, 312.0, 100.0, 20.0 ],
                    "text": "result outlet"
                }
            },
            {
                "box": {
                    "id": "obj-error-label",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 250.0, 312.0, 100.0, 20.0 ],
                    "text": "error outlet"
                }
            },
            {
                "box": {
                    "fontface": 1,
                    "id": "obj-section2",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 15.0, 352.0, 300.0, 20.0 ],
                    "text": "Messages:"
                }
            },
            {
                "box": {
                    "id": "obj-help1",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 30.0, 377.0, 500.0, 20.0 ],
                    "text": "anything - evaluate Joy code (e.g. '2 3 +' or '[1 2 3] rest')"
                }
            },
            {
                "box": {
                    "id": "obj-help2",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 30.0, 397.0, 500.0, 20.0 ],
                    "text": "bang - re-evaluate the last code"
                }
            },
            {
                "box": {
                    "id": "obj-help3",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 30.0, 417.0, 500.0, 20.0 ],
                    "text": "clear - clear the Joy stack"
                }
            },
            {
                "box": {
                    "id": "obj-help4",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 30.0, 437.0, 500.0, 20.0 ],
                    "text": "stack - output all stack contents from the result outlet"
                }
            },
            {
                "box": {
                    "id": "obj-help5",
                    "maxclass": "comment",
                    "numinlets": 1,
                    "numoutlets": 0,
                    "patching_rect": [ 30.0, 457.0, 500.0, 20.0 ],
                    "text": "reset - destroy and recreate the Joy interpreter context"
                }
            }
        ],
        "lines": [
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-2", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-error", 0 ],
                    "order": 0,
                    "source": [ "obj-3", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-result", 0 ],
                    "order": 1,
                    "source": [ "obj-3", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-5", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-7", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-bang", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-clear", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-error", 1 ],
                    "source": [ "obj-joy", 1 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-result", 1 ],
                    "source": [ "obj-joy", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-msg1", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-msg2", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-msg3", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-reset", 0 ]
                }
            },
            {
                "patchline": {
                    "destination": [ "obj-joy", 0 ],
                    "source": [ "obj-stack", 0 ]
                }
            }
        ],
        "autosave": 0
    }
}