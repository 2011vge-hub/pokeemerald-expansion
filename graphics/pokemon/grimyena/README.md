# Isolated Grimyena native-art prototype
Converted from recovered Grimyena Pixel Sprite Sheet.png, two physical heads. Indexed 4bpp front (64x128, duplicate frames until animation is authored), back (64x64), icon (32x64, duplicate frames, exact Mightyena icon palette index 2), 16-color RGB5 normal palette. Shiny maroon and blue proposals conflict in reference sheets; maroon used for prototype only, no production canon decision. Cry, footprint, follower and Dex allocation remain placeholders. No species ID, stats, typing or learnset changes. Do not merge until compile, normal/shiny/icon render checks and art approval.

Session 12: second battle frame is a one-pixel vertical lift of the recovered pose, not a fully redrawn animation. Strict format/palette/index/frame check is a required compile job step. In-game battle render acceptance remains pending.

Session 13: added a focused Neo engine regression that resolves the real species loaders, decompresses front and back battle graphics, checks distinct frames and Mightyena separation, and verifies normal/shiny/icon pointer selection and current mechanics. This does not establish on-screen battle acceptance.

Session 13 corrective follow-up: run 47725093743 compiled the production-style ROM and passed the strict asset validator and smoke harness, but test ELF link overflowed IWRAM by 6120 bytes due to the three static test buffers. Changed only the test to allocate/free the existing engine heap as in upstream test/compression/smol.c; no production memory or artwork changes. New CI required.
