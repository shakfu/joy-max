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