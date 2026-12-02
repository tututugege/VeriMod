// Round 40: reference observation of BOOM timing without touching the generated RTL. Bound into Rob, it
// writes one line per event with the cycle number to the file given by +boomlog=<path>:
//   E cycle rob_idx pc_lob ftq_idx?      (enqueue/dispatch into the ROB)
//   C cycle rob_head arch ldst pdst stale ldq stq ftq   (commit)
//   R cycle            (rollback)
//   F cycle typ ftq pc_lob   (flush)    X cycle cause   (exception)
// A modified BOOM is timing-equivalent iff it produces the identical file for every test.
module BoomRobMonitor(
    input clock, input reset,
    input enq_valid, input [4:0] enq_rob_idx, input [5:0] enq_pc_lob,
    input commit_valid, input commit_arch, input [4:0] head, input [5:0] ldst, input [5:0] pdst, input [5:0] stale,
    input ldq, input stq, input [3:0] ftq,
    input rollback, input flush_valid, input [2:0] flush_typ, input [3:0] flush_ftq, input [5:0] flush_pc_lob,
    input xcpt_valid, input [63:0] xcpt_cause
);
    integer fd = 0;
    longint cycle = 0;
    string path;
    initial if ($value$plusargs("boomlog=%s", path)) fd = $fopen(path, "w");
    always @(posedge clock) begin
        if (reset) cycle <= 0;
        else begin
            cycle <= cycle + 1;
            if (fd != 0) begin
                if (enq_valid) $fwrite(fd, "E %0d %0d %0d\n", cycle, enq_rob_idx, enq_pc_lob);
                if (commit_valid) $fwrite(fd, "C %0d %0d %0d %0d %0d %0d %0d %0d %0d\n", cycle, head, commit_arch, ldst, pdst, stale, ldq, stq, ftq);
                if (rollback) $fwrite(fd, "R %0d\n", cycle);
                if (flush_valid) $fwrite(fd, "F %0d %0d %0d %0d\n", cycle, flush_typ, flush_ftq, flush_pc_lob);
                if (xcpt_valid) $fwrite(fd, "X %0d %0h\n", cycle, xcpt_cause);
            end
        end
    end
    final if (fd != 0) begin $fwrite(fd, "END %0d\n", cycle); $fclose(fd); end
endmodule

bind Rob BoomRobMonitor boomRobMonitor (
    .clock(clock), .reset(reset),
    .enq_valid(io_enq_valids_0), .enq_rob_idx(io_enq_uops_0_rob_idx), .enq_pc_lob(io_enq_uops_0_pc_lob),
    .commit_valid(io_commit_valids_0), .commit_arch(io_commit_arch_valids_0), .head(io_rob_head_idx),
    .ldst(io_commit_uops_0_ldst), .pdst(io_commit_uops_0_pdst), .stale(io_commit_uops_0_stale_pdst),
    .ldq(io_commit_uops_0_uses_ldq), .stq(io_commit_uops_0_uses_stq), .ftq(io_commit_uops_0_ftq_idx),
    .rollback(io_commit_rollback), .flush_valid(io_flush_valid), .flush_typ(io_flush_bits_flush_typ), .flush_ftq(io_flush_bits_ftq_idx),
    .flush_pc_lob(io_flush_bits_pc_lob), .xcpt_valid(io_com_xcpt_valid), .xcpt_cause(io_com_xcpt_bits_cause)
);
