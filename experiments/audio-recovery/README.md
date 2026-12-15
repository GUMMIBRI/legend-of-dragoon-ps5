# Audio recovery r1 and movie framing

This cumulative experiment covers the native PS5 runtime through the December 14 audio r1 test. It includes movie framing, Vulkan lifecycle changes, opt-in texture decoding, the display profile, audio diagnostics and low-queue presentation recovery. It overlaps the separate experimental patches. Apply it directly after the base framework patch, without stacking the other experiments.

## Reproduce the host check

From this repository with the framework at the commit in UPSTREAM.json and LF line endings, run the following on a clean checkout.

```sh
git -C framework apply ../patches/psxrecomp-ps5-dragoon.patch
git -C framework apply ../experiments/audio-recovery/runtime.patch
c++ -std=c++17 -O2 -UNDEBUG -Iframework/runtime/src experiments/audio-recovery/recovery-test.cpp -o recovery-test
./recovery-test
```

The test runs the bridge for 1,800 synthetic updates per case. At 18.5 ms per update it counted 17 depletion events. With 10 ms of modeled work saved per omitted presentation it counted zero. With zero time saved it still counted 17. The real cost saved on PS5 remains unknown. The test checks the bridge and pacing decision only.

## Console observations and limits

The owner confirmed the opening movie framing improved. FMV music and New Game screen audio still stutter on audio r1. The earlier EBOOT is the owner-reported smoother comparison. Its packaging, rendering workload and audio timing need a matched comparison before assigning cause. The preceding frame r1 run started at 1x with FSR off and recorded 37 bridge depletions across nine reporting windows following the movie marker. These are bridge events, not measured device dropouts.

Audio r1 starts with a separate display-audio-r1.cfg profile, initially 1x with FSR off and a 2x test limit. HD replacements default off. L3+R3 opens settings. The menu can request HD textures for the session. Indexing files does not verify that a scene uses them. The owner reported severe slowdown after enabling textures and selecting 8x on the preceding build.

The offline recovery path may omit one presentation in four when a primed bridge falls below 65 percent of target. It stops at 90 percent. The tradeoff is reduced visible smoothness. Compare startup, FMV and New Game at matching settings, logging omitted presents, producer gaps, guest rate, bridge depletion and device demand. Avoid changing rate labels or inferring hardware starvation from input queue size.

This is a partial source export. The native integration also uses an app-local dragoon_report_path implementation, launch and storage glue, and optional LOD_FMV_TRACE sources outside this patch. Leave that trace flag undefined without its implementation. The source-only checkout has not been used to reproduce the full console binary. No game code generated from discs, assets, replacement packs, logs, saves or executables are distributed here.
