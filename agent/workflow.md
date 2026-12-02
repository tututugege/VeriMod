## Workflow

1. The task text holds your unit's source and the design facts of this configuration. Read docs/AGENT_GUIDE.md
   (rules A-D and R) and your skeleton `<Name>.h` once, and the shared headers it includes (listed in
   model_includes.txt). `gen/<Name>_ports.h` is large: grep it for what you need.
2. Write the model from the source, readable next to it (rule R): source names, one helper per source section with its
   source line, the shared library instead of hand-written copies or bit tricks. The SystemVerilog under rtl/ is the
   elaborated result of the same source: `grep -n` it to settle a detail, do not page through it.
3. Start writing within about 10 commands. Write each region's code to a file under `scratch/` and put it in place with
   `python3 scripts/fill_region3.py <Name> registers|tmp|helpers|state|ph0|ph1|...|next scratch/<file>`; a long region
   in two or three pieces.
4. Run the checks named in the task, one at a time (a short run first on one trace: `bash check.sh <Name> <test>` with a test from `ls dump`); fix
   what they report; repeat until every check reports 0 failing. Use only this workspace; no network or git commands.
5. Then finish with `echo COMPLETE_TASK_AND_SUBMIT_FINAL_OUTPUT`.
