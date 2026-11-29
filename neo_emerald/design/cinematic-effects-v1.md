# Cinematic effects V1
Approved direction: Emerald visual identity; FFTA inspiration restricted to original cinematic effects. No extracted third-party graphics in runtime without permission.
## Runtime contract
Use map-script specials and a bounded task; validate sprite/palette registration, allocate only available resources, release all owned sprites and palettes on completion or map transition. Preserve camera, palette, input and weather state. On allocation failure skip effect and complete script normally. No save layout changes. Never gate progression on visual success. Avoid rapid full-screen flashes.
## First effects (30 fps logical animation, translate to engine frames)
- Electric arc: 8 frames, 32x32, 4bpp, 2 logical ticks/frame, local transformer overlay.
- Lightning: 6 frames, 32x64, 4bpp, 2 ticks/frame; single restrained palette pulse.
- Steam: 8 frames, 32x32, 4bpp, 3 ticks/frame; rise and disperse.
- Shockwave: 8 frames, 32x32, 4bpp, 2 ticks/frame; local ring, optional bounded camera shake.
- Embers: 8 frames, 16x16, 4bpp, 3 ticks/frame; max four concurrent particles.
## Scene hooks
Mauville: arc at damaged transformer, lightning before emergency encounter, stop effects before battle.
Mt Chimney: steam and shockwave during faction confrontation, no changes to approved Volcanion reveal.
Relicrest: shockwave at existing fossil incident, never replay reward.
Littleroot: embers only if consistent with existing scene; no campaign expansion.
## Acceptance
Check dimensions, indexed palette <=16 entries, frame count, registered graphics ID and palette, valid animation references, allocation failure, repeated playback, cleanup, warp and battle transitions. Compile and test copied Build 25 battery save. Preserve latest Build 26 regression checkpoint and existing validators. This document is a design contract, not implemented runtime.
