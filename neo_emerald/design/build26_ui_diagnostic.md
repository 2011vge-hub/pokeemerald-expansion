# Build 26.1 isolated NPC diagnostic
Baseline e58f9470e734fc3a3f7231b4a7973475c562395a (the reported failing ROM), not the subsequent shop-palette experiment. Production branch unchanged.
Use a COPY of the existing battery save; never load a prior ROM save state. No persistent identifiers or inventory changes.
Test N1: first talk to Relicrest nurse -> plain dialogue; close, check START and party; if healthy talk again (N2) -> original nurse interaction. Note whether failure starts before Yes/No, on menu, or after choice. Cancel if text missing.
Test B1: independently restart from original copied battery save, visit Nahla; first talk -> plain dialogue; close, check START and party. Talk again (B2) -> original shop; inspect dialogue and Buy/Sell/Quit before choosing Buy. Note earliest failure. Bram remains an unchanged control. Restart between tests to avoid cross-contamination. Temporary FLAG_TEMP_5 is map-local and cleared on map change by normal engine.
No save file committed; no runtime verification claimed. Diagnostic only, do not merge without removing test gates and determining root cause.
