## Workflow

1. **Understand first, model behaviorally — NEVER copy/transcribe SV.**
   Your task text already includes the unit's structural summary (`gen/<Name>_summary.txt`), design facts, and Scala/Chisel
   source. Read `docs/AGENT_GUIDE.md` (rules A–D and R) and the shared headers (`model_includes.txt`) concisely once, then
   design a clean, fast behavioral C++ model from the source architecture (bitmasks + `LLMCPP_FOR_EACH_BIT`,
   `llmcpp::DArr` with `set`/`update` for queues/tables, `llmcpp::Sram` for large SRAMs `N > 64`, compile-time bounded
   loops, concise `LLMCPP_HELPER` functions). **Do NOT transcribe CIRCT-unrolled `.sv` lines or `_GEN_*` chains.**
2. **Use the provided query tools instead of paging `.sv` or `ports.h`.**
   - `python3 scripts/rtl_query.py <Name> ports [regex]` — collapsed ports by phase with widths & `[dc]` markers.
   - `python3 scripts/rtl_query.py <Name> sig <regex>` — declaration, reset, `always` updates, and 2-level expanded `_GEN_*`
     wires in ONE call. Only query `.sv` to settle a specific detail (exact reset value, folded port, no-source RAM).
3. **Start writing early (within 5–8 commands).**
   Always put draft files under `scratch/<Name>_*.txt` (unit-name prefix is mandatory: parallel workers share `scratch/`).
   You can fill multiple regions in a single call:
   `python3 scripts/fill_region3.py <Name> registers scratch/<Name>_reg.txt tmp scratch/<Name>_tmp.txt helpers scratch/<Name>_hlp.txt state scratch/<Name>_st.txt ph0 scratch/<Name>_ph0.txt next scratch/<Name>_nxt.txt`.
4. **Iterate fast with `diff_cycle.py`.**
   Compile and run a short trace first (`bash check.sh <Name> <test> 500`). On any mismatch, run
   `python3 scripts/diff_cycle.py <Name> <test>` to inspect the exact first failing cycle's active inputs (at `C-1` and `C`)
   and mismatched outputs in one step — do NOT write custom C++ debug harnesses.
5. **Final verification:** run all 4 required checks (`check.sh`, `rtl_skel3.py --check`, `lint3.py`, `viewcheck3.py`) until
   every one prints `0 failing`. Use only this workspace; no network or git commands.
6. Then finish with `echo COMPLETE_TASK_AND_SUBMIT_FINAL_OUTPUT`.
