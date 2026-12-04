// Architectural input assumptions for BOOM FpPipeline_glue:
// Exclude the 12 non-FP / undefined uopc holes (16..23 int R-type ALU, 30/31/41/86 undefined holes)
// where Chisel's Espresso RegisterReadDecode minimized don't-care ctrl_imm_sel / ctrl_op2_sel / ctrl_op_fcn bits.
#define FPP_VALID_UOPC(u) (!(((u) >= 16u && (u) <= 23u) || (u) == 30u || (u) == 31u || (u) == 41u || (u) == 86u))
if (in.io_dis_uops_0_valid) FORMAL_ASSUME(FPP_VALID_UOPC(in.io_dis_uops_0_bits_uopc & 0x7fu));
if (in.io_dis_uops_1_valid) FORMAL_ASSUME(FPP_VALID_UOPC(in.io_dis_uops_1_bits_uopc & 0x7fu));
#undef FPP_VALID_UOPC
