# Guide to Algorithms

## Generators
1, 440 sinosc 0.3 *;
2, 440 tri 0.3 *;
3, 440 saw 0.3 *;
4, 440 0.5 pulse 0.3 *;
5, noise 0.2 *;
6, 100 phasor 2 * 1 - abs;
7, pink 0.2 *;
8, 10 dust 0.1 decay;

## Stack ops
9, 440 sinosc dup * 0.3 *;
10, 69 mtof sinosc 0.3 *;
11, 440 sinosc 880 tri 0.5 mix 0.3 *;

## Filters
12, noise 5000 onepole;
13, noise 200 hp1;
14, noise 0.01 lag;
15, noise 2000 0.707 svflp;
16, noise 1000 5 svfbp;
17, noise sign 0.001 0.01 slew;
18, noise 0.0675 0.135 0.0675 -1.143 0.413 biquad;

## Delay & utilities
19, 440 sinosc 22050 delay;
20, noise 10 dust 0.1 decay * 0.3 *;

## Signal input processing
21, in1 0.5 *;
22, in1 2000 0.707 svflp;

## Multi-output -- leave N values on stack for N channels
23, 440 sinosc dup 0.3 *;
24, 440 sinosc 0.3 * 443 sinosc 0.3 *;

## Feedback (fbread/fbwrite) -- one-block delay
25, 440 fbread1 + sinosc dup fbwrite1;

## Functions (def/undef/cleardef) -- reusable operation patterns
26, def osc2 dup 1.003 * sinosc swap sinosc + 0.5 *;
27, 440 osc2 0.3 *;

## File loading -- batch load definitions from .dsp files
28, load prelude.dsp;

## Let bindings -- name values for reuse
29, 440 sinosc let | s | s s 0.3 *;
30, 440 110 200 let | d m c | m sinosc d * c + sinosc 0.3 *;

## Comparisons & conditionals
31, 440 sinosc let | s | s 0 gt s * 0.3 *;

## Envelopes -- line (ramp 0->1), ar (attack/release)
32, 440 sinosc 1 0.5 line * 0.3 *;
33, 440 sinosc 1 0.01 0.2 ar * 0.3 *;

## Fractional delay & notch filter
34, 440 sinosc let s s s 0.3 sinosc 20 * 40 + delayf + 0.5 *;
35, noise 1000 5 svfnotch 0.3 *;

## Band-limited and synced oscillators
36, 440 sawbl 0.3 *;
37, 440 0.3 pulsebl 0.3 *;
38, 330 110 impulse syncphasor 2 * 1 - 0.3 *;
39, 4 impulse 0.05 decay 880 sinosc * 0.3 *;
40, brown 0.5 *;

## Envelopes -- adsr (gated), follow (envelope follower)
41, 2 phasor 0.5 lt 0.01 0.1 0.6 0.3 adsr 220 sawbl * 0.3 *;
42, in1 0.005 0.2 follow;

## Sample-accurate feedback -- comb, allpass
43, 2 impulse 0.002 decay noise * sr 220 / 0.995 0.3 comb 0.5 *;
44, 10 dust 0.05 decay noise * 113 0.6 allpass 337 0.6 allpass 0.5 *;
45, noise 0.1 * 0.3 sinosc 40 * 60 + 0.9 0.2 comb 0.2 *;

## EQ and ladder filter
46, noise 0.2 * 1000 2 12 peq;
47, noise 0.2 * 300 0.707 -18 lowshelf;
48, noise 0.1 * 4000 0.707 12 highshelf;
49, 110 sawbl 0.2 sinosc 1500 * 2000 + 0.8 ladder 0.5 *;

## Params -- change values without recompiling
50, 440 param freq sawbl 2000 param cut 0.7 ladder 0.3 param amp *;
51, param freq 220;
52, param cut 600;
53, params;

## Units, counter, stack words
54, 440 sinosc let s s s 250 ms delay + 0.3 *;
55, 4 impulse 4 counter 5 * 57 + mtof sawbl 0.2 *;
56, 440 sinosc 660 sinosc tuck * + 0.2 *;

## Drums and Euclidean sequencing -- load drums.dsp first
57, load drums.dsp;
58, 2 impulse kick 0.8 *;
59, 2 impulse snare 0.8 *;
60, 4 impulse hat 0.8 *;
61, 1 impulse openhat 0.8 *;
62, 2 impulse clap 0.8 *;
63, 2 impulse 140 tom 0.8 *;
64, 2 impulse cowbell 0.8 *;
65, 4 impulse rim 0.8 *;
66, 120 4 clock let c c 16 4 0 euclid kick c 16 2 4 euclid snare + c 16 11 0 euclid hat 0.5 * + c 16 3 2 euclid clap 0.5 * + 0.5 *;
67, 120 4 clock let c c 16 5 0 euclid kick c 12 7 0 euclid hat 0.5 * + c 10 3 0 euclid 180 tom 0.6 * + 0.5 *;
68, 150 4 clock 8 5 6 euclid cowbell 0.6 *;
