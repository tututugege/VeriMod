#!/usr/bin/env python3
"""
Generate 100%-coverage COI-sliced formal miters for the ENTIRE XiangShan Rob
(173,014 SV lines, 7,410 FFs, 724 inputs, 302 outputs).

Usage:
  python3 gen_slices_xs_rob.py --audit-only
  python3 gen_slices_xs_rob.py --slices out_commits,st_snapshots
  python3 gen_slices_xs_rob.py --all --jobs 16
"""
import argparse
import concurrent.futures
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path("/home/houruyao/LLM-RTL2Model")
PROBE = Path("/tmp/xs_rob_formal_probe")
WORK = Path("/tmp/xs_rob_full_formal")
SLICE_DIR = WORK / "slices"
RTL_TO_C = ROOT / "r2m/formal/rtl_to_c.py"


def parse_rtl_state_and_ports():
    rtl_h = (PROBE / "out/rtl_Rob.h").read_text()
    regs = {}
    for m in re.finditer(r"static inline\s+(\S+)\s+(reg_\w+)\{\};\s*//.*\((\d+)b\)", rtl_h):
        ty, nm, w = m.groups()
        regs[nm] = (ty, int(w))

    ports_h = (WORK / "ws/gen/Rob_ports.h").read_text()
    in_fields = []
    out_s_fields = []
    out_0_fields = []
    cur = None
    for line in ports_h.splitlines():
        if "struct Rob_In_0" in line or "struct Rob_In :" in line:
            cur = "in0"
        elif "struct Rob_Out_S" in line:
            cur = "outs"
        elif "struct Rob_Out_0" in line:
            cur = "out0"
        elif line.strip() == "};":
            cur = None
        elif cur:
            m = re.match(r"\s*(uint\d+_t|bool|int\d+_t)\s+(\w+)\s*(?:\{\}|=\s*0)\s*;", line)
            if m:
                ty, nm = m.groups()
                if cur == "in0":
                    in_fields.append((ty, nm))
                elif cur == "outs":
                    out_s_fields.append((ty, nm))
                elif cur == "out0":
                    out_0_fields.append((ty, nm))

    # Extract exact input bit-widths from Rob.yosys.json
    yjson = json.loads((PROBE / "out/Rob.yosys.json").read_text())
    ports_meta = yjson["modules"]["Rob"]["ports"]
    in_widths = {nm: len(ports_meta[nm]["bits"]) for _, nm in in_fields if nm in ports_meta}
    return regs, in_fields, in_widths, out_s_fields, out_0_fields


def build_reg_map(all_regs):
    """Map EVERY ONE of the 7,410 RTL reg_* fields to a C++ expression in terms of `Q` (prefix `{Q}`)."""
    mp = {}

    def add(name, expr):
        if name in all_regs:
            mp[name] = expr

    # 1. Scalars & control
    add("reg_REG", "{Q}.wfiPrevious")
    add("reg_REG_1", "{Q}.wfiEvent")
    add("reg_REG_2", "{Q}.wfiEventDelayed")
    add("reg_REG_3", "(({Q}.mmioMask >> 0) & 1u)")
    add("reg_REG_4", "(({Q}.mmioMask >> 1) & 1u)")
    add("reg_REG_5", "(({Q}.mmioMask >> 2) & 1u)")
    add("reg_REG_6", "(({Q}.mmioMask >> 3) & 1u)")
    add("reg_REG_7", "{Q}.redirectDelayed")
    add("reg_REG_8", "{Q}.redirectDelayed")
    add("reg_state_next_REG", "{Q}.redirectDelayed")
    add("reg_redirectValidReg", "{Q}.redirectDelayed")
    add("reg_allowEnqueue", "(!{Q}.enqFull)")
    add("reg_allowEnqueueForDispatch", "(!{Q}.dispatchFull)")
    add("reg_commitStuckCounter_count", "{Q}.stuck")
    add("reg_commit_w_delay", "{Q}.readyDelay")
    add("reg_deqFlushBlockCounter", "{Q}.flushBlock")
    add("reg_deqHasFlushed", "{Q}.flushed")
    add("reg_deqHitRedirectReg_REG", "(({Q}.redirectHit >> 0) & 1u)")
    add("reg_deqHitRedirectReg_REG_1", "(({Q}.redirectHit >> 0) & 1u)")
    add("reg_deqHitRedirectReg_REG_2", "(({Q}.redirectHit >> 1) & 1u)")
    add("reg_deqVlsCanCommit", "{Q}.vectorReady")
    add("reg_deqVlsCanCommit_REG", "(({Q}.vectorReadyPipe >> 0) & 1u)")
    add("reg_deqVlsCanCommit_REG_1", "(({Q}.vectorReadyPipe >> 1) & 1u)")
    add("reg_deqVlsExceptionCommitSize", "{Q}.vectorCommitSize")
    add("reg_deqVlsExceptionNeedCommit", "{Q}.vectorCommit")
    add("reg_deqVlsExcpLock", "{Q}.vectorLock")
    add("reg_hasBlockBackward", "{Q}.blockBackward")
    add("reg_hasWFI", "{Q}.wfi")
    add("reg_hasWaitForward", "{Q}.waitForward")
    add("reg_intrBitSetReg", "{Q}.intr")
    add("reg_isCommitReg_last_REG", "{Q}.isCommitReg")
    add("reg_isVsetFlushPipeReg", "{Q}.vsetDelay")
    add("reg_isVsetFlushPipeReg2", "{Q}.vsetDelay2")
    add("reg_lastCycleFlush", "{Q}.lastFlush")
    add("reg_lastWalkPtr_flag", "Rob::flag({Q}.lastWalk)")
    add("reg_lastWalkPtr_value", "Rob::index({Q}.lastWalk)")
    add("reg_misPredBlockCounter", "{Q}.mispredBlock")
    add("reg_redirectAll", "{Q}.redirectAll")
    add("reg_redirectBegin", "{Q}.redirectBegin")
    add("reg_redirectEnd", "{Q}.redirectEnd")
    add("reg_robBanksRaddrThisLine", "(1ull << ({Q}.bank >> 3))")
    add("reg_state", "{Q}.walkingState")
    add("reg_trueCommitCnt_r", "{Q}.trueCommitCnt")
    add("reg_walkPtrLowBits", "{Q}.walkLow")
    add("reg_walkPtrTrue_flag", "Rob::flag({Q}.walkTrue)")
    add("reg_walkPtrTrue_value", "Rob::index({Q}.walkTrue)")
    add("reg_wfi_cycles", "{Q}.wfiCycles")

    for i in range(8):
        add(f"reg_donotNeedWalk_{i}", f"(({{Q}}.skipWalk >> {i}) & 1u)")
        add(f"reg_hasCommitted_{i}", f"(({{Q}}.committed >> {i}) & 1u)")
        add(f"reg_deqPtrGenModule_deqPtrVec_{i}_flag", f"Rob::flag(Rob::advance({{Q}}.deq, {i}))")
        add(f"reg_deqPtrGenModule_deqPtrVec_{i}_value", f"Rob::index(Rob::advance({{Q}}.deq, {i}))")
        add(f"reg_walkPtrVec_{i}_flag", f"Rob::flag(Rob::advance({{Q}}.walk, {i}))")
        add(f"reg_walkPtrVec_{i}_value",
            "Rob::index({Q}.walk)" if i == 0 else f"({{Q}}.walkInit ? Rob::index(Rob::advance({{Q}}.walk, {i})) : 0u)")
        add(f"reg_walkingPtrVec_{i}_flag", f"Rob::flag(Rob::advance({{Q}}.walking, {i}))")
        add(f"reg_walkingPtrVec_{i}_value",
            "Rob::index({Q}.walking)" if i == 0 else f"({{Q}}.walkingInit ? Rob::index(Rob::advance({{Q}}.walking, {i})) : 0u)")
        add("reg_fuseCommitCnt_r" if i == 0 else f"reg_fuseCommitCnt_r_{i}", f"(({{Q}}.perfFuseMask >> {i}) & 1u)")
        add(f"reg_perfEvents_r_{i}", f"(({{Q}}.perfLoadMask >> {i}) & 1u)")
        add(f"reg_perfEvents_r_1_{i}", f"(({{Q}}.perfBranchMask >> {i}) & 1u)")
        add(f"reg_perfEvents_r_2_{i}", f"(({{Q}}.perfStoreMask >> {i}) & 1u)")

    add("reg_enqPtrGenModule_enqPtrVec_0_flag", "Rob::flag({Q}.enq)")
    for i in range(6):
        add(f"reg_enqPtrGenModule_enqPtrVec_{i}_value", f"Rob::index(Rob::advance({{Q}}.enq, {i}))")

    # IO output pipeline regs
    add("reg_io_csr_dirty_fs_last_REG", "{Q}.csrDirtyFs")
    add("reg_io_csr_dirty_vs_last_REG", "{Q}.csrDirtyVs")
    add("reg_io_csr_fflags_next_bits_r", "{Q}.csrFflags")
    add("reg_io_csr_fflags_next_valid_last_REG", "{Q}.csrFflagsValid")
    add("reg_io_csr_vstart_bits_REG", "{Q}.csrVstart")
    add("reg_io_csr_vstart_valid_REG", "{Q}.csrVstartValid")
    add("reg_io_csr_vxsat_next_bits_r", "{Q}.csrVxsat")
    add("reg_io_csr_vxsat_next_valid_last_REG", "{Q}.csrVxsatValid")
    add("reg_io_enq_isEmpty_REG", "{Q}.empty")
    add("reg_io_error_0_REG", "{Q}.errorStage")
    add("reg_io_error_0_REG_1", "{Q}.errorOut")
    add("reg_io_exception_bits_commitType_r", "{Q}.exceptionCommitType")
    add("reg_io_exception_bits_crossPageIPFFix_r", "{Q}.exceptionOut.crossPageIPFFix")
    add("reg_io_exception_bits_isFetchMalAddr_r", "{Q}.exceptionOut.isFetchMalAddr")
    add("reg_io_exception_bits_isHls_r", "{Q}.exceptionHls")
    add("reg_io_exception_bits_isInterrupt_r", "{Q}.exceptionInterrupt")
    add("reg_io_exception_bits_isPcBkpt_r", "{Q}.exceptionPcBkpt")
    add("reg_io_exception_bits_satpFlushFirstFetchFault_r", "{Q}.exceptionOut.satpFlushFirstFetchFault")
    add("reg_io_exception_bits_singleStep_r", "{Q}.exceptionOut.singleStep")
    add("reg_io_exception_bits_trigger_r", "{Q}.exceptionOut.trigger")
    add("reg_io_exception_valid_REG", "{Q}.exceptionValid")
    for b in range(24):
        add(f"reg_r_4_{b}", f"(({{Q}}.exceptionOut.vector >> {b}) & 1u)")
    add("reg_r_value", "{Q}.mmio0")
    add("reg_r_1_value", "{Q}.mmio1")
    add("reg_r_2_value", "{Q}.mmio2")
    add("reg_r_3_value", "{Q}.mmio3")
    add("reg_io_lsq_pendingMMIOld_REG", "{Q}.pendingMMIOld")
    add("reg_io_lsq_pendingPtr_REG_flag", "Rob::flag({Q}.pendingPtr)")
    add("reg_io_lsq_pendingPtr_REG_value", "Rob::index({Q}.pendingPtr)")
    add("reg_io_lsq_pendingst_REG", "{Q}.pendingst")
    add("reg_io_lsq_scommit_REG", "{Q}.storeCommit")
    for i in range(19):
        add(f"reg_io_perf_{i}_value_REG", f"{{Q}}.perf0.event[{i}]")
        add(f"reg_io_perf_{i}_value_REG_1", f"{{Q}}.perf1.event[{i}]")

    # vecExcpInfo
    add("reg_vecExcpInfo_valid", "{Q}.vecException.valid")
    add("reg_vecExcpInfo_bits_isIndexed", "{Q}.vecException.isIndexed")
    add("reg_vecExcpInfo_bits_isStride", "{Q}.vecException.isStride")
    add("reg_vecExcpInfo_bits_isVlm", "{Q}.vecException.isVlm")
    add("reg_vecExcpInfo_bits_isWhole", "{Q}.vecException.isWhole")
    add("reg_vecExcpInfo_bits_nf", "{Q}.vecException.nf")
    add("reg_vecExcpInfo_bits_veew", "{Q}.vecException.veew")
    add("reg_vecExcpInfo_bits_vlmul", "{Q}.vecException.vlmul")
    add("reg_vecExcpInfo_bits_vsew", "{Q}.vecException.vsew")
    add("reg_vecExcpInfo_bits_vstart", "({Q}.vecException.vstart & 127u)")

    # ROB snapshots
    add("reg_snapshots_snapshotGen_snptDeqPtr_flag", "(({Q}.snapDeq >> 2) & 1u)")
    add("reg_snapshots_snapshotGen_snptDeqPtr_value", "({Q}.snapDeq & 3u)")
    add("reg_snapshots_snapshotGen_snptEnqPtr_flag", "(({Q}.snapEnq >> 2) & 1u)")
    add("reg_snapshots_snapshotGen_snptEnqPtr_value", "({Q}.snapEnq & 3u)")
    for i in range(4):
        add(f"reg_snapshots_snapshotGen_snptValids_{i}", f"(({{Q}}.snapValid >> {i}) & 1u)")
        add(f"reg_snapshots_snapshotGen_snapshots_{i}_0_flag", f"Rob::flag({{Q}}.snapshots.get_c<{i}>().rob)")
        add(f"reg_snapshots_snapshotGen_snapshots_{i}_0_value", f"Rob::index({{Q}}.snapshots.get_c<{i}>().rob)")

    # ExceptionGen
    def map_exc(prefix, obj, has_vec=range(24)):
        add(f"{prefix}crossPageIPFFix", f"{obj}.crossPageIPFFix")
        add(f"{prefix}flushPipe", f"{obj}.flushPipe")
        add(f"{prefix}ftqOffset", f"{obj}.ftqOffset")
        add(f"{prefix}ftqPtr_value", f"({obj}.ftq & 63u)")
        add(f"{prefix}hasException", f"{obj}.hasException")
        add(f"{prefix}isEnqExcp", f"{obj}.isEnq")
        add(f"{prefix}isFetchMalAddr", f"{obj}.isFetchMalAddr")
        add(f"{prefix}isIndexed", f"{obj}.isIndexed")
        add(f"{prefix}isStrided", f"{obj}.isStride")
        add(f"{prefix}isVecLoad", f"{obj}.isVecLoad")
        add(f"{prefix}isVlm", f"{obj}.isVlm")
        add(f"{prefix}isVset", f"{obj}.isVset")
        add(f"{prefix}isWhole", f"{obj}.isWhole")
        add(f"{prefix}nf", f"{obj}.nf")
        add(f"{prefix}replayInst", f"{obj}.replay")
        add(f"{prefix}robIdx_flag", f"Rob::flag({obj}.ptr)")
        add(f"{prefix}robIdx_value", f"Rob::index({obj}.ptr)")
        add(f"{prefix}satpFlushFirstFetchFault", f"{obj}.satpFlushFirstFetchFault")
        add(f"{prefix}satpFlushPipe", f"{obj}.satp")
        add(f"{prefix}singleStep", f"{obj}.singleStep")
        add(f"{prefix}trigger", f"{obj}.trigger")
        add(f"{prefix}veew", f"{obj}.veew")
        add(f"{prefix}vlmul", f"{obj}.vlmul")
        add(f"{prefix}vsew", f"{obj}.vsew")
        add(f"{prefix}vstart", f"{obj}.vstart")
        add(f"{prefix}vstartEn", f"{obj}.vstartEn")
        add(f"{prefix}vuopIdx", f"{obj}.vuop")
        for b in has_vec:
            add(f"{prefix}exceptionVec_{b}", f"(({obj}.vector >> {b}) & 1u)")

    add("reg_exceptionGen_currentValid", "{Q}.exception.valid")
    add("reg_exceptionGen_lastCycleFlush", "{Q}.lastFlush")
    map_exc("reg_exceptionGen_current_", "{Q}.exception")
    add("reg_exceptionGen_enq_s1_valid", "{Q}.enqException.valid")
    map_exc("reg_exceptionGen_enq_s1_bits_", "{Q}.enqException")
    add("reg_exceptionGen_s1_out_valid", "{Q}.wb1.valid")
    map_exc("reg_exceptionGen_s1_out_bits_", "{Q}.wb1")
    for i in range(5):
        add(f"reg_exceptionGen_s0_out_valid_{i}", f"{{Q}}.wb0.get_c<{i}>().valid")
        map_exc(f"reg_exceptionGen_s0_out_bits_{i}_", f"{{Q}}.wb0.get_c<{i}>()")

    # robDeqGroup_0..7
    for i in range(8):
        g = f"{{Q}}.group.get_c<{i}>()"
        add(f"reg_robDeqGroup_{i}_commitType", f"{g}.commitType")
        add(f"reg_robDeqGroup_{i}_commit_v", f"{g}.valid")
        add(f"reg_robDeqGroup_{i}_commit_w", f"Rob::ready({g})")
        add(f"reg_robDeqGroup_{i}_dirtyFs", f"{g}.dirtyFs")
        add(f"reg_robDeqGroup_{i}_dirtyVs", f"{g}.dirtyVs")
        add(f"reg_robDeqGroup_{i}_ftqIdx_flag", f"(({g}.ftq >> 6) & 1u)")
        add(f"reg_robDeqGroup_{i}_ftqIdx_value", f"({g}.ftq & 63u)")
        add(f"reg_robDeqGroup_{i}_ftqOffset", f"{g}.ftqOffset")
        add(f"reg_robDeqGroup_{i}_instrSize", f"{g}.instrSize")
        add(f"reg_robDeqGroup_{i}_interrupt_safe", f"{g}.interruptSafe")
        add(f"reg_robDeqGroup_{i}_isHls", f"{g}.isHls")
        add(f"reg_robDeqGroup_{i}_isRVC", f"{g}.isRVC")
        add(f"reg_robDeqGroup_{i}_isVls", f"{g}.vls")
        add(f"reg_robDeqGroup_{i}_isVset", f"{g}.isVset")
        add(f"reg_robDeqGroup_{i}_mmio", f"{g}.mmio")
        add(f"reg_robDeqGroup_{i}_needFlush", f"{g}.needFlush")
        add(f"reg_robDeqGroup_{i}_realDestSize", f"{g}.realDestSize")
        add(f"reg_robDeqGroup_{i}_traceBlockInPipe_ilastsize", f"{g}.ilastsize")
        add(f"reg_robDeqGroup_{i}_traceBlockInPipe_iretire", f"{g}.iretire")
        add(f"reg_robDeqGroup_{i}_traceBlockInPipe_itype", f"{g}.itype")
        add(f"reg_robDeqGroup_{i}_wflags", f"{g}.wflags")

    # robEntries_0..159 (8 banks x 20 rows)
    for slot in range(160):
        b = slot & 7
        r = slot >> 3
        c = f"{{Q}}.cold{b}[{r}]"
        h = f"{{Q}}.hot{b}.get_c<{r}>()"
        add(f"reg_robEntries_{slot}_valid", f"(({{Q}}.entry_valid[{b}] >> {r}) & 1u)")
        add(f"reg_robEntries_{slot}_commitType", f"{c}.commitType")
        add(f"reg_robEntries_{slot}_dirtyVs", f"{c}.dirtyVs")
        add(f"reg_robEntries_{slot}_fpWen", f"{c}.dirtyFs")
        add(f"reg_robEntries_{slot}_ftqIdx_flag", f"(({c}.ftq >> 6) & 1u)")
        add(f"reg_robEntries_{slot}_ftqIdx_value", f"({c}.ftq & 63u)")
        add(f"reg_robEntries_{slot}_ftqOffset", f"{c}.ftqOffset")
        add(f"reg_robEntries_{slot}_instrSize", f"{c}.instrSize")
        add(f"reg_robEntries_{slot}_interrupt_safe", f"{c}.interruptSafe")
        add(f"reg_robEntries_{slot}_isHls", f"{c}.isHls")
        add(f"reg_robEntries_{slot}_isRVC", f"{c}.isRVC")
        add(f"reg_robEntries_{slot}_isVset", f"{c}.isVset")
        add(f"reg_robEntries_{slot}_vls", f"(({{Q}}.entry_vls[{b}] >> {r}) & 1u)")
        add(f"reg_robEntries_{slot}_wflags", f"{c}.wflags")
        add(f"reg_robEntries_{slot}_traceBlockInPipe_ilastsize", f"{c}.ilastsize")
        add(f"reg_robEntries_{slot}_traceBlockInPipe_iretire", f"{c}.iretire")
        # Hot fields
        add(f"reg_robEntries_{slot}_fflags", f"Rob::entryFflags({{Q}}, {b}, {r})")
        add(f"reg_robEntries_{slot}_mmio", f"(({{Q}}.entry_mmio[{b}] >> {r}) & 1u)")
        add(f"reg_robEntries_{slot}_needFlush", f"(({{Q}}.entry_needFlush[{b}] >> {r}) & 1u)")
        add(f"reg_robEntries_{slot}_realDestSize", f"{h}.realDestSize")
        add(f"reg_robEntries_{slot}_stdWritebacked", f"{h}.stdDone")
        add(f"reg_robEntries_{slot}_traceBlockInPipe_itype", f"{h}.itype")
        add(f"reg_robEntries_{slot}_uopNum", f"{h}.uops")
        add(f"reg_robEntries_{slot}_vxsat", f"(({{Q}}.entry_vxsat[{b}] >> {r}) & 1u)")

    # RAB (RenameBuffer)
    add("reg_io_rabCommits_REG_isCommit", "{Q}.renameCommit")
    add("reg_io_rabCommits_REG_isWalk", "{Q}.renameWalk")
    for i in range(6):
        add(f"reg_io_rabCommits_REG_commitValid_{i}", f"(({{Q}}.renameCommitMask >> {i}) & 1u)")
        add(f"reg_io_rabCommits_REG_walkValid_{i}", f"(({{Q}}.renameWalkMask >> {i}) & 1u)")
        ro = f"{{Q}}.renameOut.get_c<{i}>()"
        for fld in ["fpWen", "isMove", "ldest", "pdest", "rfWen", "v0Wen", "vecWen", "vlWen"]:
            add(f"reg_io_rabCommits_REG_info_{i}_{fld}", f"{ro}.{fld}")
        mo = f"{{Q}}.mapOut.get_c<{i}>()"
        add(f"reg_rab_io_toVecExcpMod_logicPhyRegMap_{i}_valid_REG", f"(({{Q}}.mapMask >> {i}) & 1u)")
        add(f"reg_rab_io_toVecExcpMod_logicPhyRegMap_{i}_bits_lreg_r", f"{mo}.ldest")
        add(f"reg_rab_io_toVecExcpMod_logicPhyRegMap_{i}_bits_preg_r", f"{mo}.pdest")

    add("reg_rab_allowEnqueue_last_REG", "(!{Q}.rab.full)")
    add("reg_rab_allowEnqueueForDispatch_last_REG", "(!{Q}.rab.dispatchFull)")
    add("reg_rab_commitSize", "{Q}.rab.commitSize")
    add("reg_rab_specialWalkSize", "{Q}.rab.specialSize")
    add("reg_rab_walkSize", "{Q}.rab.walkSize")
    add("reg_rab_state", "{Q}.rab.state")
    add("reg_rab_robWalkEndReg", "{Q}.rab.robWalkEnd")
    add("reg_rab_deqPtrVec_0_flag", "(({Q}.rab.deq >> 8) & 1u)")
    add("reg_rab_shiftAmount", "({Q}.rab.deq & 255u)")
    add("reg_rab_deqPtrOH", "rabDeqPtrOH({Q}.rab.deq & 255u)")
    add("reg_rab_enqPtrVec_0_flag", "(({Q}.rab.enq >> 8) & 1u)")
    for i in range(6):
        add(f"reg_rab_enqPtrVec_{i}_value", f"(({{Q}}.rab.enq + {i}) & 255u)")
    add("reg_rab_walkPtr_flag", "(({Q}.rab.walk >> 8) & 1u)")
    add("reg_rab_walkPtr_value", "({Q}.rab.walk & 255u)")
    add("reg_rab_io_fromRob_vecLoadExcp_valid_REG", "{Q}.vectorLoadException")
    add("reg_rab_vecLoadExcp_valid", "{Q}.rabVecException")
    add("reg_rab_walkPtrSnapshots_snapshotGen_snptDeqPtr_flag", "(({Q}.snapDeq >> 2) & 1u)")
    add("reg_rab_walkPtrSnapshots_snapshotGen_snptDeqPtr_value", "({Q}.snapDeq & 3u)")
    add("reg_rab_walkPtrSnapshots_snapshotGen_snptEnqPtr_flag", "(({Q}.snapEnq >> 2) & 1u)")
    add("reg_rab_walkPtrSnapshots_snapshotGen_snptEnqPtr_value", "({Q}.snapEnq & 3u)")
    for i in range(4):
        add(f"reg_rab_walkPtrSnapshots_snapshotGen_snptValids_{i}", f"(({{Q}}.snapValid >> {i}) & 1u)")
        add(f"reg_rab_walkPtrSnapshots_snapshotGen_snapshots_{i}_flag", f"(({{Q}}.snapshots.get_c<{i}>().rab >> 8) & 1u)")
        add(f"reg_rab_walkPtrSnapshots_snapshotGen_snapshots_{i}_value", f"({{Q}}.snapshots.get_c<{i}>().rab & 255u)")

    for idx in range(256):
        b = idx & 7
        r = idx >> 3
        ren = f"{{Q}}.ren{b}[{r}]"
        for fld in ["fpWen", "isMove", "ldest", "pdest", "rfWen", "v0Wen", "vecWen", "vlWen"]:
            add(f"reg_rab_renameBuffer_{idx}_info_{fld}", f"{ren}.{fld}")

    # VTypeBuffer
    add("reg_vtypeBuffer_allowEnqueue_last_REG", "(!{Q}.vt.full)")
    add("reg_vtypeBuffer_allowEnqueueForDispatch_last_REG", "(!{Q}.vt.dispatchFull)")
    add("reg_vtypeBuffer_commitSize", "{Q}.vt.commitSize")
    add("reg_vtypeBuffer_spclWalkSize", "{Q}.vt.specialSize")
    add("reg_vtypeBuffer_walkSize", "{Q}.vt.walkSize")
    add("reg_vtypeBuffer_state", "{Q}.vt.state")
    add("reg_vtypeBuffer_stateLastCycle", "{Q}.vtPrevious")
    add("reg_vtypeBuffer_robWalkEndReg", "{Q}.vt.robWalkEnd")
    add("reg_vtypeBuffer_deqPtrVec_0_flag", "(({Q}.vt.deq >> 6) & 1u)")
    add("reg_vtypeBuffer_shiftAmount", "({Q}.vt.deq & 63u)")
    add("reg_vtypeBuffer_enqPtrVec_0_flag", "(({Q}.vt.enq >> 6) & 1u)")
    for i in range(6):
        add(f"reg_vtypeBuffer_enqPtrVec_{i}_value", f"(({{Q}}.vt.enq + {i}) & 63u)")
    add("reg_vtypeBuffer_walkPtr_flag", "(({Q}.vt.walk >> 6) & 1u)")
    add("reg_vtypeBuffer_walkPtr_value", "({Q}.vt.walk & 63u)")
    add("reg_vtypeBuffer_useSnapshot", "{Q}.useSnapshot")
    add("reg_vtypeBuffer_walkToArchVType", "{Q}.walkToArch")
    add("reg_vtypeBuffer_decodeResumeVType_valid", "{Q}.resumeValid")
    for f_rtl, f_cpp in [("illegal", "illegal"), ("vlmul", "vlmul"), ("vma", "vma"), ("vsew", "vsew"), ("vta", "vta")]:
        add(f"reg_vtypeBuffer_decodeResumeVType_bits_{f_rtl}", f"{{Q}}.resumeType.{f_cpp}")
        add(f"reg_vtypeBuffer_snapshotVType_{f_rtl}", f"{{Q}}.snapshotType.{f_cpp}")
    for sg in ["walkPtrSnapshots", "walkVTypeSnapshots"]:
        add(f"reg_vtypeBuffer_{sg}_snapshotGen_snptDeqPtr_flag", "(({Q}.snapDeq >> 2) & 1u)")
        add(f"reg_vtypeBuffer_{sg}_snapshotGen_snptDeqPtr_value", "({Q}.snapDeq & 3u)")
        add(f"reg_vtypeBuffer_{sg}_snapshotGen_snptEnqPtr_flag", "(({Q}.snapEnq >> 2) & 1u)")
        add(f"reg_vtypeBuffer_{sg}_snapshotGen_snptEnqPtr_value", "({Q}.snapEnq & 3u)")
        for i in range(4):
            add(f"reg_vtypeBuffer_{sg}_snapshotGen_snptValids_{i}", f"(({{Q}}.snapValid >> {i}) & 1u)")
    for i in range(4):
        add(f"reg_vtypeBuffer_walkPtrSnapshots_snapshotGen_snapshots_{i}_flag", f"(({{Q}}.snapshots.get_c<{i}>().vtype >> 6) & 1u)")
        add(f"reg_vtypeBuffer_walkPtrSnapshots_snapshotGen_snapshots_{i}_value", f"({{Q}}.snapshots.get_c<{i}>().vtype & 63u)")
        for f_rtl, f_cpp in [("illegal", "illegal"), ("vlmul", "vlmul"), ("vma", "vma"), ("vsew", "vsew"), ("vta", "vta")]:
            add(f"reg_vtypeBuffer_walkVTypeSnapshots_snapshotGen_snapshots_{i}_{f_rtl}", f"{{Q}}.snapshots.get_c<{i}>().spec.{f_cpp}")

    # SyncDataModuleTemplate dataBanks (4 x 16)
    for b in range(4):
        for r in range(16):
            vt = f"{{Q}}.vtBank{b}.get_c<{r}>()"
            add(f"reg_vtypeBuffer_vtypeBuffer_dataBanks_{b}_data_{r}_isVsetvl", f"{vt}.isVsetvl")
            add(f"reg_vtypeBuffer_vtypeBuffer_dataBanks_{b}_data_{r}_vtype_illegal", f"{vt}.illegal")
            add(f"reg_vtypeBuffer_vtypeBuffer_dataBanks_{b}_data_{r}_vtype_vlmul", f"{vt}.vlmul")
            add(f"reg_vtypeBuffer_vtypeBuffer_dataBanks_{b}_data_{r}_vtype_vma", f"{vt}.vma")
            add(f"reg_vtypeBuffer_vtypeBuffer_dataBanks_{b}_data_{r}_vtype_vsew", f"{vt}.vsew")
            add(f"reg_vtypeBuffer_vtypeBuffer_dataBanks_{b}_data_{r}_vtype_vta", f"{vt}.vta")

    # SyncDataModuleTemplate 4x duplicated 6-port write pipeline
    for bank_dup in range(4):
        for p in range(6):
            idx24 = bank_dup * 6 + p
            wen_nm = "reg_vtypeBuffer_vtypeBuffer_wen_dup_last_REG" if idx24 == 0 else f"reg_vtypeBuffer_vtypeBuffer_wen_dup_last_REG_{idx24}"
            waddr_nm = f"reg_vtypeBuffer_vtypeBuffer_waddr_dup_{p}" if bank_dup == 0 else f"reg_vtypeBuffer_vtypeBuffer_waddr_dup_{p}_{bank_dup}"
            r_pre = "reg_vtypeBuffer_vtypeBuffer_r" if idx24 == 0 else f"reg_vtypeBuffer_vtypeBuffer_r_{idx24}"
            add(wen_nm, f"(({{Q}}.vtWMask >> {p}) & 1u)")
            add(waddr_nm, f"{{Q}}.vtW.get_c<{p}>().addr")
            add(f"{r_pre}_isVsetvl", f"{{Q}}.vtW.get_c<{p}>().data.isVsetvl")
            add(f"{r_pre}_vtype_illegal", f"{{Q}}.vtW.get_c<{p}>().data.illegal")
            add(f"{r_pre}_vtype_vlmul", f"{{Q}}.vtW.get_c<{p}>().data.vlmul")
            add(f"{r_pre}_vtype_vma", f"{{Q}}.vtW.get_c<{p}>().data.vma")
            add(f"{r_pre}_vtype_vsew", f"{{Q}}.vtW.get_c<{p}>().data.vsew")
            add(f"{r_pre}_vtype_vta", f"{{Q}}.vtW.get_c<{p}>().data.vta")

    # SyncDataModuleTemplate duplicated raddr_dup (all 40 regs hold (vtRead + lane) & 63)
    for lane in range(8):
        add(f"reg_vtypeBuffer_vtypeBuffer_raddr_dup_{lane}", f"(({{Q}}.vtRead + {lane}) & 63u)")
        add(f"reg_vtypeBuffer_vtypeBuffer_raddr_dup_1_{lane}", f"(({{Q}}.vtRead + {lane}) & 63u)")
        add(f"reg_vtypeBuffer_vtypeBuffer_raddr_dup_2_{lane}", f"(({{Q}}.vtRead + {lane}) & 63u)")
        add(f"reg_vtypeBuffer_vtypeBuffer_raddr_dup_3_{lane}", f"(({{Q}}.vtRead + {lane}) & 63u)")
    # Extra 8 bank-select raddr duplicates: 4_0..7_0 -> lanes 0..3; 8..11 -> lanes 4..7
    for lane in range(4):
        add(f"reg_vtypeBuffer_vtypeBuffer_raddr_dup_{lane + 4}_0", f"(({{Q}}.vtRead + {lane}) & 63u)")
        add(f"reg_vtypeBuffer_vtypeBuffer_raddr_dup_{lane + 8}", f"(({{Q}}.vtRead + {lane + 4}) & 63u)")

    missing = sorted(set(all_regs.keys()) - set(mp.keys()))
    extra = sorted(set(mp.keys()) - set(all_regs.keys()))
    assert not missing and not extra, f"Map mismatch! missing={len(missing)} {missing[:10]}, extra={len(extra)} {extra[:10]}"
    return mp


EXTRA_OUTS = {"io_exception_bits_isForVSnonLeafPTE"}


def build_slices(all_regs, out_s_fields, out_0_fields):
    """Return ordered list of (slice_name, kind, target_outs, target_regs)."""
    all_outs = [nm for _, nm in out_s_fields] + [nm for _, nm in out_0_fields] + sorted(EXTRA_OUTS)
    reg_names = sorted(all_regs.keys())

    def match_outs(pred):
        return [o for o in all_outs if pred(o)]

    def match_regs(pred):
        return [r for r in reg_names if pred(r)]

    slices = []

    # --- Output slices (10 slices, 302 outputs) ---
    out_groups = [
        ("out_commits", lambda o: o.startswith(("io_commits_", "io_robDeqPtr_", "io_diffRatCommitRobIdx_"))),
        ("out_enq_ctrl", lambda o: o.startswith(("io_enq_", "io_flushOut_", "io_cpu_halt", "io_wfi_", "io_error_", "io_readGPAMemAddr_"))),
        ("out_exception", lambda o: o.startswith("io_exception_")),
        ("out_csr_lsq", lambda o: o.startswith(("io_csr_", "io_lsq_"))),
        ("out_perf", lambda o: o.startswith("io_perf_")),
        ("out_rab_commits", lambda o: o.startswith("io_rabCommits_")),
        ("out_to_decode_walk", lambda o: o.startswith(("io_toDecode_walk", "io_toDecode_isResume"))),
        ("out_to_decode_cv_lo", lambda o: o in {
            "io_toDecode_commitVType_vtype_valid",
            "io_toDecode_commitVType_vtype_bits_illegal",
            "io_toDecode_commitVType_vtype_bits_vma",
            "io_toDecode_commitVType_vtype_bits_vta",
        }),
        ("out_to_decode_cv_hi", lambda o: o in {
            "io_toDecode_commitVType_vtype_bits_vsew",
            "io_toDecode_commitVType_vtype_bits_vlmul",
        }),
        ("out_to_decode_vsetvl", lambda o: o == "io_toDecode_commitVType_hasVsetvl"),
        ("out_to_vec_excp", lambda o: o.startswith("io_toVecExcpMod_")),
        ("out_trace_0_3", lambda o: any(o.startswith(f"io_trace_traceCommitInfo_blocks_{i}_") for i in range(4))),
        ("out_trace_4_7", lambda o: any(o.startswith(f"io_trace_traceCommitInfo_blocks_{i}_") for i in range(4, 8))),
    ]
    covered_outs = set()
    for name, pred in out_groups:
        outs = match_outs(pred)
        covered_outs.update(outs)
        slices.append((name, "step", outs, []))
    assert covered_outs == set(all_outs), f"Uncovered outputs: {set(all_outs) - covered_outs}"

    # --- State slices (covering all 7,410 registers!) ---
    assigned_regs = set()

    def add_state_slice(name, pred):
        rs = [r for r in reg_names if pred(r) and r not in assigned_regs]
        assert rs, f"Empty state slice {name}"
        assigned_regs.update(rs)
        slices.append((name, "step", [], rs))

    # 1. Global pointers & control
    add_state_slice("st_ptrs_ctrl", lambda r: r.startswith((
        "reg_deqPtrGenModule_", "reg_enqPtrGenModule_", "reg_walkPtr", "reg_walkingPtrVec_",
        "reg_lastWalkPtr_", "reg_redirect", "reg_robBanksRaddrThisLine", "reg_state",
        "reg_donotNeedWalk_", "reg_hasCommitted_", "reg_allowEnqueue",
        "reg_hasBlockBackward", "reg_hasWaitForward", "reg_io_enq_isEmpty_REG",
    )) or r in {"reg_REG_7", "reg_REG_8"})

    add_state_slice("st_wfi_block", lambda r: r.startswith((
        "reg_hasWFI", "reg_wfi_cycles", "reg_io_error_",
        "reg_misPredBlockCounter", "reg_deqFlushBlockCounter", "reg_deqHitRedirectReg_",
        "reg_commit_w_delay", "reg_intrBitSetReg", "reg_lastCycleFlush", "reg_deqHasFlushed",
        "reg_isVsetFlushPipeReg", "reg_deqVls",
    )) or r in {"reg_REG", "reg_REG_1", "reg_REG_2"})
    add_state_slice("st_stuck_cnt", lambda r: r.startswith("reg_commitStuckCounter_"))

    add_state_slice("st_snapshots", lambda r: r.startswith("reg_snapshots_snapshotGen_"))
    add_state_slice("st_mmio_pending", lambda r: r.startswith((
        "reg_io_lsq_pending", "reg_r_value", "reg_r_1_value", "reg_r_2_value", "reg_r_3_value",
    )) or r in {"reg_REG_3", "reg_REG_4", "reg_REG_5", "reg_REG_6"})
    add_state_slice("st_csr_ctrl", lambda r: r.startswith((
        "reg_io_csr_dirty_", "reg_io_csr_vstart_",
    )))
    add_state_slice("st_csr_fflags", lambda r: r.startswith("reg_io_csr_fflags_"))
    add_state_slice("st_csr_vxsat_scommit", lambda r: r.startswith(("reg_io_csr_vxsat_", "reg_io_lsq_scommit_")))
    add_state_slice("st_io_excp_vec", lambda r: r.startswith(("reg_io_exception_", "reg_r_4_", "reg_vecExcpInfo_")))
    add_state_slice("st_perf_pipe", lambda r: r.startswith((
        "reg_isCommitReg_", "reg_trueCommitCnt_", "reg_fuseCommitCnt_", "reg_perfEvents_r_", "reg_io_perf_",
    )))

    # 2. robDeqGroup_0..7 (8 slices, 1 per lane)
    for i in range(8):
        add_state_slice(f"st_deqgrp_{i}", lambda r, i=i: r.startswith(f"reg_robDeqGroup_{i}_"))

    # 3. exceptionGen (4 slices)
    add_state_slice("st_excp_enq", lambda r: r.startswith("reg_exceptionGen_enq_s1_") or r == "reg_exceptionGen_lastCycleFlush")
    add_state_slice("st_excp_s0_0_2", lambda r: any(r.startswith(f"reg_exceptionGen_s0_out_bits_{i}_") or r == f"reg_exceptionGen_s0_out_valid_{i}" for i in (0, 1, 2)))
    add_state_slice("st_excp_s0_3_4", lambda r: any(r.startswith(f"reg_exceptionGen_s0_out_bits_{i}_") or r == f"reg_exceptionGen_s0_out_valid_{i}" for i in (3, 4)))
    add_state_slice("st_excp_s1_cur", lambda r: r.startswith(("reg_exceptionGen_s1_out_", "reg_exceptionGen_current")))

    # 4. RAB (control + 2 output reg slices + 8 renameBuffer bank slices)
    add_state_slice("st_rab_ctrl", lambda r: r.startswith("reg_rab_") and not r.startswith(("reg_rab_renameBuffer_", "reg_rab_io_toVecExcpMod_")))
    add_state_slice("st_rab_out_lo", lambda r: (
        r in {"reg_io_rabCommits_REG_isCommit", "reg_io_rabCommits_REG_isWalk"}
        or any(r.startswith(f"reg_io_rabCommits_REG_commitValid_{i}") or r.startswith(f"reg_io_rabCommits_REG_walkValid_{i}")
               or r.startswith(f"reg_io_rabCommits_REG_info_{i}_") or r.startswith(f"reg_rab_io_toVecExcpMod_logicPhyRegMap_{i}_")
               for i in (0, 1, 2))
    ))
    add_state_slice("st_rab_out_hi", lambda r: any(
        r.startswith(f"reg_io_rabCommits_REG_commitValid_{i}") or r.startswith(f"reg_io_rabCommits_REG_walkValid_{i}")
        or r.startswith(f"reg_io_rabCommits_REG_info_{i}_") or r.startswith(f"reg_rab_io_toVecExcpMod_logicPhyRegMap_{i}_")
        for i in (3, 4, 5)
    ))
    for b in range(8):
        slots = {8 * row + b for row in range(32)}
        add_state_slice(f"st_rab_buf_b{b}", lambda r, slots=slots: (
            r.startswith("reg_rab_renameBuffer_") and int(r.split("_")[3]) in slots
        ))

    # 5. VTypeBuffer (control + write/read pipeline + 4 data banks)
    add_state_slice("st_vt_ctrl", lambda r: r.startswith("reg_vtypeBuffer_") and not r.startswith("reg_vtypeBuffer_vtypeBuffer_"))
    add_state_slice("st_vt_pipe", lambda r: r.startswith("reg_vtypeBuffer_vtypeBuffer_") and not r.startswith("reg_vtypeBuffer_vtypeBuffer_dataBanks_"))
    for b in range(4):
        add_state_slice(f"st_vt_bank_{b}", lambda r, b=b: r.startswith(f"reg_vtypeBuffer_vtypeBuffer_dataBanks_{b}_"))

    # 6. robEntries_0..159: 8 valid slices + 8 cold slices + 32 hot slices (8 banks x 4 chunks of 5 rows)
    cold_flds = {
        "commitType", "dirtyVs", "fpWen", "ftqIdx_flag", "ftqIdx_value", "ftqOffset",
        "instrSize", "interrupt_safe", "isHls", "isRVC", "isVset", "vls", "wflags",
        "traceBlockInPipe_ilastsize", "traceBlockInPipe_iretire",
    }
    hot_flds = {"fflags", "mmio", "needFlush", "realDestSize", "stdWritebacked", "traceBlockInPipe_itype", "uopNum", "vxsat"}

    def parse_entry_reg(r):
        if not r.startswith("reg_robEntries_"):
            return None
        rest = r[len("reg_robEntries_"):]
        us = rest.index("_")
        return int(rest[:us]), rest[us + 1:]

    for b in range(8):
        add_state_slice(f"st_entries_valid_b{b}", lambda r, b=b: (
            (p := parse_entry_reg(r)) is not None and (p[0] & 7) == b and p[1] == "valid"
        ))
    for b in range(8):
        add_state_slice(f"st_entries_cold_b{b}", lambda r, b=b: (
            (p := parse_entry_reg(r)) is not None and (p[0] & 7) == b and p[1] in cold_flds
        ))
    for b in range(8):
        for c in range(4):
            rows = set(range(c * 5, (c + 1) * 5))
            add_state_slice(f"st_entries_hot_b{b}_c{c}", lambda r, b=b, rows=rows: (
                (p := parse_entry_reg(r)) is not None and (p[0] & 7) == b and (p[0] >> 3) in rows and p[1] in hot_flds
            ))

    assert assigned_regs == set(reg_names), f"Uncovered regs: {len(set(reg_names) - assigned_regs)} {sorted(set(reg_names) - assigned_regs)[:10]}"

    # --- Phase A Reset slices (verify all resettable registers after reset=1) ---
    # Exact resettable register groups from RTL (verified against SV reset blocks)
    rst_ctrl_regs = [
        "reg_allowEnqueue", "reg_allowEnqueueForDispatch",
        "reg_commitStuckCounter_count", "reg_deqHasFlushed",
        "reg_deqVlsCanCommit", "reg_deqVlsExceptionCommitSize",
        "reg_deqVlsExceptionNeedCommit", "reg_deqVlsExcpLock",
        "reg_hasBlockBackward", "reg_hasWFI", "reg_hasWaitForward",
        "reg_io_csr_dirty_fs_last_REG", "reg_io_csr_dirty_vs_last_REG",
        "reg_io_csr_fflags_next_valid_last_REG", "reg_io_csr_vxsat_next_valid_last_REG",
        "reg_isCommitReg_last_REG", "reg_redirectAll", "reg_robBanksRaddrThisLine",
        "reg_state", "reg_vecExcpInfo_valid", "reg_wfi_cycles",
        "reg_exceptionGen_currentValid",
        "reg_enqPtrGenModule_enqPtrVec_0_flag",
        *[f"reg_enqPtrGenModule_enqPtrVec_{i}_value" for i in range(6)],
        *[f"reg_deqPtrGenModule_deqPtrVec_{i}_flag" for i in range(8)],
        *[f"reg_deqPtrGenModule_deqPtrVec_{i}_value" for i in range(8)],
        *[f"reg_donotNeedWalk_{i}" for i in range(8)],
        *[f"reg_hasCommitted_{i}" for i in range(8)],
        "reg_snapshots_snapshotGen_snptDeqPtr_flag", "reg_snapshots_snapshotGen_snptDeqPtr_value",
        "reg_snapshots_snapshotGen_snptEnqPtr_flag", "reg_snapshots_snapshotGen_snptEnqPtr_value",
        *[f"reg_snapshots_snapshotGen_snptValids_{i}" for i in range(4)],
    ]
    rst_rab_vt_regs = [
        "reg_rab_allowEnqueue_last_REG", "reg_rab_allowEnqueueForDispatch_last_REG",
        "reg_rab_commitSize", "reg_rab_specialWalkSize", "reg_rab_walkSize", "reg_rab_state",
        "reg_rab_robWalkEndReg", "reg_rab_deqPtrVec_0_flag", "reg_rab_shiftAmount", "reg_rab_deqPtrOH",
        "reg_rab_enqPtrVec_0_flag", *[f"reg_rab_enqPtrVec_{i}_value" for i in range(6)],
        "reg_rab_walkPtrSnapshots_snapshotGen_snptDeqPtr_flag", "reg_rab_walkPtrSnapshots_snapshotGen_snptDeqPtr_value",
        "reg_rab_walkPtrSnapshots_snapshotGen_snptEnqPtr_flag", "reg_rab_walkPtrSnapshots_snapshotGen_snptEnqPtr_value",
        *[f"reg_rab_walkPtrSnapshots_snapshotGen_snptValids_{i}" for i in range(4)],
        "reg_vtypeBuffer_allowEnqueue_last_REG", "reg_vtypeBuffer_allowEnqueueForDispatch_last_REG",
        "reg_vtypeBuffer_commitSize", "reg_vtypeBuffer_spclWalkSize", "reg_vtypeBuffer_walkSize",
        "reg_vtypeBuffer_state", "reg_vtypeBuffer_robWalkEndReg",
        "reg_vtypeBuffer_deqPtrVec_0_flag", "reg_vtypeBuffer_shiftAmount",
        "reg_vtypeBuffer_enqPtrVec_0_flag", *[f"reg_vtypeBuffer_enqPtrVec_{i}_value" for i in range(6)],
        "reg_vtypeBuffer_decodeResumeVType_valid", "reg_vtypeBuffer_walkToArchVType",
        "reg_vtypeBuffer_decodeResumeVType_bits_illegal",
        "reg_vtypeBuffer_decodeResumeVType_bits_vlmul",
        "reg_vtypeBuffer_decodeResumeVType_bits_vma",
        "reg_vtypeBuffer_decodeResumeVType_bits_vsew",
        "reg_vtypeBuffer_decodeResumeVType_bits_vta",
        "reg_vtypeBuffer_walkPtrSnapshots_snapshotGen_snptDeqPtr_flag", "reg_vtypeBuffer_walkPtrSnapshots_snapshotGen_snptDeqPtr_value",
        "reg_vtypeBuffer_walkPtrSnapshots_snapshotGen_snptEnqPtr_flag", "reg_vtypeBuffer_walkPtrSnapshots_snapshotGen_snptEnqPtr_value",
        *[f"reg_vtypeBuffer_walkPtrSnapshots_snapshotGen_snptValids_{i}" for i in range(4)],
        "reg_vtypeBuffer_walkVTypeSnapshots_snapshotGen_snptDeqPtr_flag", "reg_vtypeBuffer_walkVTypeSnapshots_snapshotGen_snptDeqPtr_value",
        "reg_vtypeBuffer_walkVTypeSnapshots_snapshotGen_snptEnqPtr_flag", "reg_vtypeBuffer_walkVTypeSnapshots_snapshotGen_snptEnqPtr_value",
        *[f"reg_vtypeBuffer_walkVTypeSnapshots_snapshotGen_snptValids_{i}" for i in range(4)],
        "reg_vtypeBuffer_vtypeBuffer_wen_dup_last_REG",
        *[f"reg_vtypeBuffer_vtypeBuffer_wen_dup_last_REG_{k}" for k in range(1, 24)],
    ]
    rst_valid_regs = [f"reg_robEntries_{i}_valid" for i in range(160)]

    slices.append(("rst_ctrl", "reset", [], rst_ctrl_regs))
    slices.append(("rst_rab_vt", "reset", [], rst_rab_vt_regs))
    slices.append(("rst_entries_valid", "reset", [], rst_valid_regs))

    # --- Complete Cold-Start Cycle-0 Base-Case Slices (100% of 303 outputs + 100% of 7,410 FFs + all 24 Inv(m.d)) ---
    st_by_name = {nm: rs for nm, kd, _, rs in slices if kd == "step" and rs}
    init0_groups = [
        ("init0_outs_ctrl", list(all_outs), (
            st_by_name["st_ptrs_ctrl"] + st_by_name["st_wfi_block"] + st_by_name["st_stuck_cnt"]
            + st_by_name["st_snapshots"] + st_by_name["st_mmio_pending"] + st_by_name["st_csr_ctrl"]
            + st_by_name["st_csr_fflags"] + st_by_name["st_csr_vxsat_scommit"]
            + st_by_name["st_io_excp_vec"] + st_by_name["st_perf_pipe"]
        )),
        ("init0_excp_rab_vt", [], (
            st_by_name["st_excp_enq"] + st_by_name["st_excp_s0_0_2"] + st_by_name["st_excp_s0_3_4"]
            + st_by_name["st_excp_s1_cur"] + st_by_name["st_rab_ctrl"]
            + st_by_name["st_rab_out_lo"] + st_by_name["st_rab_out_hi"]
            + st_by_name["st_vt_ctrl"] + st_by_name["st_vt_pipe"]
            + st_by_name["st_vt_bank_0"] + st_by_name["st_vt_bank_1"]
            + st_by_name["st_vt_bank_2"] + st_by_name["st_vt_bank_3"]
        )),
        ("init0_deqgrp", [], sum((st_by_name[f"st_deqgrp_{i}"] for i in range(8)), [])),
        ("init0_rab_buf_lo", [], sum((st_by_name[f"st_rab_buf_b{b}"] for b in range(4)), [])),
        ("init0_rab_buf_hi", [], sum((st_by_name[f"st_rab_buf_b{b}"] for b in range(4, 8)), [])),
    ]
    for b in range(8):
        init0_groups.append((f"init0_entries_b{b}", [], (
            st_by_name[f"st_entries_valid_b{b}"] + st_by_name[f"st_entries_cold_b{b}"]
            + sum((st_by_name[f"st_entries_hot_b{b}_c{c}"] for c in range(4)), [])
        )))
    init0_covered = set()
    for nm, outs, regs in init0_groups:
        assert not (init0_covered & set(regs)), f"Duplicate init0 reg in {nm}"
        init0_covered.update(regs)
        slices.append((nm, "init0", outs, regs))
    assert init0_covered == set(reg_names), f"Init0 uncovered regs: {len(set(reg_names) - init0_covered)}"

    slices.append(("inv_step_ptrs", "inv_step", [], []))
    return slices


def make_flattened_ports_h():
    """Create Rob_ports.h with static inline Rob_In_0 fields (for ESBMC Symex speed)."""
    src = (WORK / "ws/gen/Rob_ports.h").read_text()
    out = []
    in_in0 = False
    for line in src.splitlines():
        if "struct Rob_In_0 {" in line or "struct Rob_In :" in line:
            in_in0 = True
            out.append(line)
            continue
        if in_in0 and line.strip() == "};":
            in_in0 = False
            out.append(line)
            continue
        if in_in0:
            m = re.match(r"^(\s*)(uint\d+_t|bool|int\d+_t)\s+(\w+)\s*(?:\{\}|=\s*0)\s*;(.*)$", line)
            if m:
                out.append(f"{m.group(1)}static inline {m.group(2)} {m.group(3)}{{}};{m.group(4)}")
                continue
        out.append(line)
    dst = WORK / "out/gen/Rob_ports.h"
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_text("\n".join(out) + "\n")
    # Also copy Rob_io.h
    (WORK / "out/gen/Rob_io.h").write_text((WORK / "ws/gen/Rob_io.h").read_text())


def gen_common_init_header(in_fields, in_widths):
    """Generate common miter helpers (symbolic init of Q and In, rabDeqPtrOH, etc.)."""
    lines = [
        "#pragma once",
        "#define LLMCPP_DEPS_PROBE 1",
        "#include <cstdint>",
        '#include "rtl_bv.h"',
        "",
        'extern "C" {',
        "  unsigned char nondet_uchar(void);",
        "  unsigned short nondet_ushort(void);",
        "  unsigned int nondet_uint(void);",
        "  unsigned long long nondet_ullong(void);",
        "  bool nondet_bool(void);",
        "  void __ESBMC_assume(bool);",
        "  void __ESBMC_assert(bool, const char*);",
        "}",
        "static inline uint8_t nondet_u8() { return (uint8_t)nondet_uchar(); }",
        "static inline uint16_t nondet_u16() { return (uint16_t)nondet_ushort(); }",
        "static inline uint32_t nondet_u32() { return (uint32_t)nondet_uint(); }",
        "static inline uint64_t nondet_u64() { return (uint64_t)nondet_ullong(); }",
        "",
        "static inline rtlc::BV<256> rabDeqPtrOH(unsigned idx) {",
        "  rtlc::BV<256> r{};",
        "  const unsigned word = (idx >> 6) & 3u, bit = idx & 63u;",
        "  r.w[0] = (word == 0) ? (1ull << bit) : 0ull;",
        "  r.w[1] = (word == 1) ? (1ull << bit) : 0ull;",
        "  r.w[2] = (word == 2) ? (1ull << bit) : 0ull;",
        "  r.w[3] = (word == 3) ? (1ull << bit) : 0ull;",
        "  return r;",
        "}",
        "static inline bool eq_bv256(const rtlc::BV<256>& a, const rtlc::BV<256>& b) {",
        "  return a.w[0] == b.w[0] && a.w[1] == b.w[1] && a.w[2] == b.w[2] && a.w[3] == b.w[3];",
        "}",
        "",
        "static inline unsigned sym_rob_ptr() {",
        "  unsigned p = nondet_u32() & 511u;",
        "  __ESBMC_assume(p < 320u);",
        "  return p;",
        "}",
        "static const uint16_t kPerfMask[19] = {1,1,1,1,15,2047,15,15,15,15,15,1,1,1,1,1,7,1,1};",
        "static inline bool check_rename_inv(const Rob::Q::Rename& x) {",
        "  return x.ldest < 64u && x.rfWen < 2u && x.fpWen < 2u && x.vecWen < 2u && x.v0Wen < 2u && x.vlWen < 2u && x.isMove < 2u;",
        "}",
        "static inline bool check_vtype_inv(const Rob::Q::VType& x) {",
        "  return x.illegal < 2u && x.vlmul < 8u && x.vma < 2u && x.vsew < 4u && x.vta < 2u && x.isVsetvl < 2u;",
        "}",
        "static inline bool check_cold_inv(const Rob::Q::ColdEntry& c) {",
        "  return c.ftq < 128u && c.ftqOffset < 16u && c.commitType < 8u && c.instrSize < 8u && c.iretire < 16u && c.ilastsize < 2u;",
        "}",
        "static inline bool check_hot_inv(const Rob::Q::HotEntry& h) {",
        "  return h.realDestSize < 128u && h.uops < 128u && h.itype < 16u;",
        "}",
        "static inline bool check_entry_inv(const Rob::Q::Entry& e) {",
        "  return e.ftq < 128u && e.ftqOffset < 16u && e.commitType < 8u && e.instrSize < 8u && e.itype < 16u &&",
        "         e.iretire < 16u && e.ilastsize < 2u && e.realDestSize < 128u && e.uops < 128u && e.fflags < 32u;",
        "}",
        "static inline bool check_perf_inv(const Rob::Q::Perf& p) {",
        "  for (unsigned i = 0; i < 19u; ++i) { if (p.event[i] > kPerfMask[i]) return false; }",
        "  return true;",
        "}",
        "static inline Rob::Q::Rename sym_rename() {",
        "  Rob::Q::Rename x{};",
        "  x.ldest = nondet_u8() & 63u;",
        "  x.pdest = nondet_u8();",
        "  x.rfWen = nondet_u8() & 1u;",
        "  x.fpWen = nondet_u8() & 1u;",
        "  x.vecWen = nondet_u8() & 1u;",
        "  x.v0Wen = nondet_u8() & 1u;",
        "  x.vlWen = nondet_u8() & 1u;",
        "  x.isMove = nondet_u8() & 1u;",
        "  return x;",
        "}",
        "static inline Rob::Q::VType sym_vtype(bool /*has_vsetvl*/ = true) {",
        "  Rob::Q::VType x{};",
        "  x.illegal = nondet_u8() & 1u;",
        "  x.vlmul = nondet_u8() & 7u;",
        "  x.vma = nondet_u8() & 1u;",
        "  x.vsew = nondet_u8() & 3u;",
        "  x.vta = nondet_u8() & 1u;",
        "  x.isVsetvl = nondet_u8() & 1u;",
        "  return x;",
        "}",
        "static inline Rob::Q::ColdEntry sym_cold() {",
        "  Rob::Q::ColdEntry c{};",
        "  c.ftq = nondet_u8() & 127u;",
        "  c.ftqOffset = nondet_u8() & 15u;",
        "  c.commitType = nondet_u8() & 7u;",
        "  c.instrSize = nondet_u8() & 7u;",
        "  c.iretire = nondet_u8() & 15u;",
        "  c.ilastsize = nondet_u8() & 1u;",
        "  c.interruptSafe = nondet_bool();",
        "  c.isRVC = nondet_bool();",
        "  c.isVset = nondet_bool();",
        "  c.isHls = nondet_bool();",
        "  c.dirtyFs = nondet_bool();",
        "  c.dirtyVs = nondet_bool();",
        "  c.wflags = nondet_bool();",
        "  return c;",
        "}",
        "static inline Rob::Q::HotEntry sym_hot() {",
        "  Rob::Q::HotEntry h{};",
        "  h.realDestSize = nondet_u8() & 127u;",
        "  h.uops = nondet_u8() & 127u;",
        "  h.itype = nondet_u8() & 15u;",
        "  h.stdDone = nondet_bool();",
        "  return h;",
        "}",
        "static inline Rob::Q::Entry sym_group_entry() {",
        "  Rob::Q::Entry e{};",
        "  e.ftq = nondet_u8() & 127u;",
        "  e.ftqOffset = nondet_u8() & 15u;",
        "  e.commitType = nondet_u8() & 7u;",
        "  e.instrSize = nondet_u8() & 7u;",
        "  e.itype = nondet_u8() & 15u;",
        "  e.iretire = nondet_u8() & 15u;",
        "  e.ilastsize = nondet_u8() & 1u;",
        "  e.realDestSize = nondet_u8() & 127u;",
        "  e.uops = nondet_u8() & 127u;",
        "  e.stdDone = nondet_bool();",
        "  e.fflags = nondet_u8() & 31u;",
        "  e.valid = nondet_bool();",
        "  e.needFlush = nondet_bool();",
        "  e.mmio = nondet_bool();",
        "  e.interruptSafe = nondet_bool();",
        "  e.isRVC = nondet_bool();",
        "  e.isVset = nondet_bool();",
        "  e.isHls = nondet_bool();",
        "  e.vls = nondet_bool();",
        "  e.dirtyFs = nondet_bool();",
        "  e.dirtyVs = nondet_bool();",
        "  e.wflags = nondet_bool();",
        "  e.vxsat = nondet_bool();",
        "  return e;",
        "}",
        "static inline Rob::Q::Exception sym_exc(int kind) {",
        "  // kind: 0=current/excOut/vecExc (full), 1=enq, 2=wb1, 10..14=wb0[0..4]",
        "  Rob::Q::Exception e{};",
        "  e.valid = nondet_bool();",
        "  e.ptr = sym_rob_ptr();",
        "  if (kind == 0 || kind == 1 || kind == 3 || kind == 4) {",
        "    e.ftq = nondet_u8() & 127u;",
        "    e.ftqOffset = nondet_u8() & 15u;",
        "    e.crossPageIPFFix = nondet_bool();",
        "    e.isFetchMalAddr = nondet_bool();",
        "    e.satpFlushFirstFetchFault = nondet_bool();",
        "    e.isVset = nondet_bool();",
        "    e.singleStep = nondet_bool();",
        "  }",
        "  if (kind == 0 || kind == 3 || kind == 4) {",
        "    e.vector = nondet_u32() & 0xffffffu;",
        "    e.hasException = nondet_bool();",
        "    e.flushPipe = nondet_bool();",
        "    e.satp = nondet_bool();",
        "    e.replay = nondet_bool();",
        "    e.isEnq = nondet_bool();",
        "    e.trigger = nondet_u8() & 15u;",
        "    e.vstart = nondet_u64();",
        "    e.vstartEn = nondet_bool();",
        "    e.vuop = nondet_u8() & 127u;",
        "    e.isVecLoad = nondet_bool();",
        "    e.isVlm = nondet_bool();",
        "    e.isStride = nondet_bool();",
        "    e.isIndexed = nondet_bool();",
        "    e.isWhole = nondet_bool();",
        "    e.nf = nondet_u8() & 7u;",
        "    e.vsew = nondet_u8() & 3u;",
        "    e.veew = nondet_u8() & 3u;",
        "    e.vlmul = nondet_u8() & 7u;",
        "  } else if (kind == 1) {",
        "    e.vector = ((nondet_u32() & 1u) << 0) | ((nondet_u32() & 1u) << 1) | ((nondet_u32() & 1u) << 2) |",
        "               ((nondet_u32() & 1u) << 3) | ((nondet_u32() & 1u) << 12) | ((nondet_u32() & 1u) << 20) |",
        "               ((nondet_u32() & 1u) << 22);",
        "    e.hasException = nondet_bool();",
        "    e.flushPipe = nondet_bool();",
        "    e.trigger = nondet_u8() & 15u;",
        "  } else if (kind == 2) {",
        "    e.vector = nondet_u32() & 0xffffffu;",
        "    e.hasException = nondet_bool();",
        "    e.flushPipe = nondet_bool();",
        "    e.satp = nondet_bool();",
        "    e.replay = nondet_bool();",
        "    e.trigger = nondet_u8() & 15u;",
        "    e.vstart = nondet_u64();",
        "    e.vstartEn = nondet_bool();",
        "    e.vuop = nondet_u8() & 127u;",
        "    e.isVecLoad = nondet_bool();",
        "    e.isVlm = nondet_bool();",
        "    e.isStride = nondet_bool();",
        "    e.isIndexed = nondet_bool();",
        "    e.isWhole = nondet_bool();",
        "    e.nf = nondet_u8() & 7u;",
        "    e.vsew = nondet_u8() & 3u;",
        "    e.veew = nondet_u8() & 3u;",
        "    e.vlmul = nondet_u8() & 7u;",
        "  } else if (kind >= 10 && kind <= 14) {",
        "    int g = kind - 10;",
        "    e.vector = nondet_u32() & 0xffffffu;",
        "    e.hasException = nondet_bool();",
        "    if (g != 3) e.flushPipe = nondet_bool();",
        "    if (g == 0) e.satp = nondet_bool();",
        "    if (g == 1 || g == 4) e.replay = nondet_bool();",
        "    e.trigger = nondet_u8() & 15u;",
        "    if (g == 4) {",
        "      e.vstart = nondet_u64();",
        "      e.vstartEn = nondet_bool();",
        "      e.vuop = nondet_u8() & 127u;",
        "      e.isVecLoad = nondet_bool();",
        "      e.isVlm = nondet_bool();",
        "      e.isStride = nondet_bool();",
        "      e.isIndexed = nondet_bool();",
        "      e.isWhole = nondet_bool();",
        "      e.nf = nondet_u8() & 7u;",
        "      e.vsew = nondet_u8() & 3u;",
        "      e.veew = nondet_u8() & 3u;",
        "      e.vlmul = nondet_u8() & 7u;",
        "    }",
        "  }",
        "  return e;",
        "}",
        "static inline bool check_exc_inv(const Rob::Q::Exception& e, int kind) {",
        "  if (!(e.ptr < 320u && e.ftq < 128u && e.ftqOffset < 16u && e.vector < 0x1000000u && e.trigger < 16u &&",
        "        e.vuop < 128u && e.nf < 8u && e.vsew < 4u && e.veew < 4u && e.vlmul < 8u)) return false;",
        "  if (kind == 1) {",
        "    const uint32_t enq_mask = (1u<<0)|(1u<<1)|(1u<<2)|(1u<<3)|(1u<<12)|(1u<<20)|(1u<<22);",
        "    return (e.vector & ~enq_mask) == 0u && !e.satp && !e.replay && !e.isEnq &&",
        "           e.vstart == 0ull && !e.vstartEn && e.vuop == 0u && !e.isVecLoad && !e.isVlm &&",
        "           !e.isStride && !e.isIndexed && !e.isWhole && e.nf == 0u && e.vsew == 0u && e.veew == 0u && e.vlmul == 0u;",
        "  }",
        "  if (kind == 2) {",
        "    return e.ftq == 0u && e.ftqOffset == 0u && !e.crossPageIPFFix && !e.isFetchMalAddr &&",
        "           !e.satpFlushFirstFetchFault && !e.isVset && !e.singleStep && !e.isEnq;",
        "  }",
        "  if (kind >= 10 && kind <= 14) {",
        "    int g = kind - 10;",
        "    if (e.ftq != 0u || e.ftqOffset != 0u || e.crossPageIPFFix || e.isFetchMalAddr ||",
        "        e.satpFlushFirstFetchFault || e.isVset || e.singleStep || e.isEnq) return false;",
        "    if (g == 3 && e.flushPipe) return false;",
        "    if (g != 0 && e.satp) return false;",
        "    if (g != 1 && g != 4 && e.replay) return false;",
        "    if (g != 4) {",
        "      if (e.vstart != 0ull || e.vstartEn || e.vuop != 0u || e.isVecLoad || e.isVlm ||",
        "          e.isStride || e.isIndexed || e.isWhole || e.nf != 0u || e.vsew != 0u || e.veew != 0u || e.vlmul != 0u) return false;",
        "    }",
        "    return true;",
        "  }",
        "  return true;",
        "}",
        "",
        "static inline void sym_init_rob_q(Rob::Q& q, bool init_entries_banks[8], bool init_ren_banks[8], bool init_vt_banks[4]) {",
        "  q.initialized = true;",
        "  q.walkInit = nondet_bool();",
        "  q.walkingInit = nondet_bool();",
        "  q.enq = sym_rob_ptr();",
        "  q.deq = sym_rob_ptr();",
        "  unsigned brow = nondet_u8() & 31u; __ESBMC_assume(brow < 20u);",
        "  q.bank = brow << 3;",
        "  q.committed = nondet_u8();",
        "  q.skipWalk = nondet_u8();",
        "  unsigned wrow = nondet_u8() & 63u; __ESBMC_assume(wrow < 40u);",
        "  q.walk = q.walkInit ? (wrow << 3) : 0u;",
        "  q.walkTrue = sym_rob_ptr();",
        "  unsigned wgrow = nondet_u8() & 63u; __ESBMC_assume(wgrow < 40u);",
        "  q.walking = q.walkingInit ? (wgrow << 3) : 0u;",
        "  q.lastWalk = sym_rob_ptr();",
        "  q.walkLow = nondet_u8() & 7u;",
        "  q.redirectBegin = nondet_u8();",
        "  q.redirectEnd = nondet_u8();",
        "  q.redirectDelayed = q.walkInit ? nondet_bool() : false;",
        "  q.redirectAll = nondet_bool();",
        "  q.walkingState = q.walkInit ? (q.walkingInit ? nondet_bool() : (q.redirectDelayed && nondet_bool())) : false;",
        "  q.enqFull = nondet_bool();",
        "  q.dispatchFull = nondet_bool();",
        "  q.blockBackward = nondet_bool();",
        "  q.waitForward = nondet_bool();",
        "  q.empty = nondet_bool();",
        "  q.wfi = nondet_bool();",
        "  q.wfiPrevious = nondet_bool();",
        "  q.wfiEvent = nondet_bool();",
        "  q.wfiEventDelayed = nondet_bool();",
        "  q.wfiCycles = nondet_u32() & 0xfffffu;",
        "  q.mispredBlock = nondet_u8() & 7u;",
        "  q.flushBlock = nondet_u8() & 7u;",
        "  q.redirectHit = nondet_u8() & 3u;",
        "  q.stuck = nondet_u32() & 0x1fffffu;",
        "  q.snapEnq = nondet_u8() & 7u;",
        "  q.snapDeq = nondet_u8() & 7u;",
        "  q.snapValid = nondet_u8() & 15u;",
        "  q.intr = nondet_bool();",
        "  q.flushed = nondet_bool();",
        "  q.lastFlush = nondet_bool();",
        "  q.readyDelay = nondet_bool();",
        "  q.exception = sym_exc(0);",
        "  q.enqException = sym_exc(1);",
        "  q.wb1 = sym_exc(2);",
        "  q.exceptionOut = sym_exc(3);",
        "  q.vecException = sym_exc(4);",
        "  q.wb0.set_c<0>(sym_exc(10));",
        "  q.wb0.set_c<1>(sym_exc(11));",
        "  q.wb0.set_c<2>(sym_exc(12));",
        "  q.wb0.set_c<3>(sym_exc(13));",
        "  q.wb0.set_c<4>(sym_exc(14));",
        "  q.exceptionValid = nondet_bool();",
        "  q.exceptionInterrupt = nondet_bool();",
        "  q.exceptionHls = nondet_bool();",
        "  q.exceptionPcBkpt = nondet_bool();",
        "  q.exceptionCommitType = nondet_u8() & 7u;",
        "  q.vectorCommit = nondet_bool();",
        "  q.vectorLock = nondet_bool();",
        "  q.vectorReady = nondet_bool();",
        "  q.vectorLoadException = nondet_bool();",
        "  q.rabVecException = nondet_bool();",
        "  q.vectorCommitSize = nondet_u8() & 127u;",
        "  q.vectorReadyPipe = nondet_u8() & 3u;",
        "  q.vsetDelay = nondet_bool();",
        "  q.vsetDelay2 = nondet_bool();",
        "  q.rab.enq = nondet_u16() & 511u;",
        "  q.rab.deq = nondet_u16() & 511u;",
        "  q.rab.walk = nondet_u16() & 511u;",
        "  q.rab.state = nondet_u8() & 3u; __ESBMC_assume(q.rab.state < 3u);",
        "  q.rab.commitSize = nondet_u8();",
        "  q.rab.walkSize = nondet_u8();",
        "  q.rab.specialSize = nondet_u8();",
        "  q.rab.full = nondet_bool();",
        "  q.rab.dispatchFull = nondet_bool();",
        "  q.rab.robWalkEnd = nondet_bool();",
        "  q.vt.enq = nondet_u8() & 127u;",
        "  q.vt.deq = nondet_u8() & 127u;",
        "  q.vt.walk = nondet_u8() & 127u;",
        "  q.vt.state = nondet_u8() & 3u; __ESBMC_assume(q.vt.state < 3u);",
        "  q.vt.commitSize = nondet_u8() & 15u;",
        "  q.vt.walkSize = nondet_u8() & 15u;",
        "  q.vt.specialSize = nondet_u8() & 15u;",
        "  q.vt.full = nondet_bool();",
        "  q.vt.dispatchFull = nondet_bool();",
        "  q.vt.robWalkEnd = nondet_bool();",
        "  q.renameCommitMask = nondet_u8() & 63u;",
        "  q.renameWalkMask = nondet_u8() & 63u;",
        "  q.mapMask = nondet_u8() & 63u;",
        "  q.renameCommit = nondet_bool();",
        "  q.renameWalk = nondet_bool();",
        "  q.resumeType = sym_vtype(false);",
        "  q.snapshotType = sym_vtype(false);",
        "  q.resumeValid = nondet_bool();",
        "  q.useSnapshot = nondet_bool();",
        "  q.walkToArch = nondet_bool();",
        "  q.vtPrevious = nondet_u8() & 3u; __ESBMC_assume(q.vtPrevious < 3u);",
        "  q.vtRead = nondet_u8() & 63u;",
        "  q.vtWMask = nondet_u8() & 63u;",
        "  for (unsigned p = 0; p < 6; ++p) {",
        "    Rob::Q::VtWrite w{}; w.addr = nondet_u8() & 63u; w.data = sym_vtype(true);",
        "    q.vtW.set(p, w);",
        "  }",
        "  q.csrFflagsValid = nondet_bool();",
        "  q.csrDirtyFs = nondet_bool();",
        "  q.csrDirtyVs = nondet_bool();",
        "  q.csrVxsatValid = nondet_bool();",
        "  q.csrVxsat = nondet_bool();",
        "  q.csrVstartValid = nondet_bool();",
        "  q.csrFflags = nondet_u8() & 31u;",
        "  q.csrVstart = nondet_u64();",
        "  q.isCommitReg = nondet_bool();",
        "  q.trueCommitCnt = nondet_u16() & 0x3ffu;",
        "  q.perfFuseMask = nondet_u8();",
        "  q.perfLoadMask = nondet_u8();",
        "  q.perfBranchMask = nondet_u8();",
        "  q.perfStoreMask = nondet_u8();",
        "  q.pendingMMIOld = nondet_bool();",
        "  q.pendingst = nondet_bool();",
        "  q.errorStage = nondet_bool();",
        "  q.errorOut = nondet_bool();",
        "  q.pendingPtr = sym_rob_ptr();",
        "  q.storeCommit = nondet_u8() & 15u;",
        "  q.mmio0 = nondet_u8();",
        "  q.mmio1 = nondet_u8();",
        "  q.mmio2 = nondet_u8();",
        "  q.mmio3 = nondet_u8();",
        "  q.mmioMask = nondet_u8() & 15u;",
        "  for (unsigned i = 0; i < 19; ++i) {",
        "    q.perf0.event[i] = nondet_u16() & kPerfMask[i];",
        "    q.perf1.event[i] = nondet_u16() & kPerfMask[i];",
        "  }",
        "  for (unsigned i = 0; i < 8; ++i) q.group.set(i, sym_group_entry());",
        "  for (unsigned i = 0; i < 6; ++i) {",
        "    q.renameOut.set(i, sym_rename());",
        "    q.mapOut.set(i, sym_rename());",
        "  }",
        "  for (unsigned i = 0; i < 4; ++i) {",
        "    Rob::Q::Snapshot s{}; s.rob = sym_rob_ptr(); s.rab = nondet_u16() & 511u; s.vtype = nondet_u8() & 127u; s.spec = sym_vtype(false);",
        "    q.snapshots.set(i, s);",
        "  }",
        "  for (unsigned b = 0; b < 8; ++b) { q.entry_valid[b] = nondet_u32() & 0xfffffu; q.entry_needFlush[b] = nondet_u32() & 0xfffffu; q.entry_mmio[b] = nondet_u32() & 0xfffffu; q.entry_vxsat[b] = nondet_u32() & 0xfffffu; q.entry_vls[b] = nondet_u32() & 0xfffffu; q.entry_ff0[b] = nondet_u32() & 0xfffffu; q.entry_ff1[b] = nondet_u32() & 0xfffffu; q.entry_ff2[b] = nondet_u32() & 0xfffffu; q.entry_ff3[b] = nondet_u32() & 0xfffffu; q.entry_ff4[b] = nondet_u32() & 0xfffffu; }",
    ]
    for b in range(8):
        lines.append(f"  if (init_entries_banks[{b}]) {{ for (unsigned r = 0; r < 20; ++r) {{ q.cold{b}.v[r] = sym_cold(); q.hot{b}.set(r, sym_hot()); }} }}")
    for b in range(8):
        lines.append(f"  if (init_ren_banks[{b}]) {{ for (unsigned r = 0; r < 32; ++r) {{ q.ren{b}.v[r] = sym_rename(); }} }}")
    for b in range(4):
        lines.append(f"  if (init_vt_banks[{b}]) {{ for (unsigned r = 0; r < 16; ++r) {{ q.vtBank{b}.set(r, sym_vtype(true)); }} }}")
    lines.append("}")
    lines.append("")

    # Helper to initialize input fields: reset_mode: 1 -> reset=1, 0 -> reset=0, -1 -> unconstrained symbolic reset
    lines.append("static inline void sym_init_in(Rob_In& in, int reset_mode) {")
    for ty, nm in in_fields:
        w = in_widths.get(nm, 1)
        if nm == "reset":
            lines.append("  in.reset = (reset_mode < 0) ? (nondet_bool() ? 1 : 0) : (reset_mode ? 1 : 0);")
        elif w == 1:
            lines.append(f"  in.{nm} = nondet_bool() ? 1 : 0;")
        elif w <= 8:
            mask = (1 << w) - 1
            lines.append(f"  in.{nm} = nondet_u8() & {mask}u;")
        elif w <= 16:
            mask = (1 << w) - 1
            lines.append(f"  in.{nm} = nondet_u16() & {mask}u;")
        elif w <= 32:
            mask = (1 << w) - 1
            lines.append(f"  in.{nm} = nondet_u32() & {mask}u;")
        elif w <= 64:
            mask = (1 << w) - 1
            lines.append(f"  in.{nm} = nondet_u64() & {mask}ull;")
        else:
            lines.append(f"  in.{nm} = nondet_u64();")
    # Valid ROB index input bounds (< 160 for robIdx_value inputs where Rob::index does % 160)
    lines.append("  // Architectural ROB pointer inputs are in [0, 159]")
    for _, nm in in_fields:
        if nm.endswith("_robIdx_value"):
            lines.append(f"  __ESBMC_assume(in.{nm} < 160u);")
    lines.append("}")
    (WORK / "out/xs_rob_common.h").write_text("\n".join(lines) + "\n")


def emit_rob_step_code(name, do_seq):
    """Emit the exact bit-identical Rob step sequence for slice `name` using Rob's disjoint next_* helpers."""
    lines = [
        "  m.t = decltype(m.t){};",
        "  m.ph_state(m.q, m.t, m.out);",
        "  m.ph_0(m.in, m.q, m.t, m.out);",
    ]
    if not do_seq:
        return lines

    lines.append("  { llmcpp::DArrSync s_; m.d = m.q; }")
    lines.append("  Rob::Request req[6]{};")
    lines.append("  Rob::readRequests(m.in, req);")
    lines.append("  const Rob::PreNext pre = Rob::computePre(m.in, m.q, m.t, req);")

    needs_events = name.startswith(("st_deqgrp_", "st_entries_hot_", "init0_deqgrp", "init0_entries_b"))
    needs_exc_wb = (
        name.startswith(("st_excp_s0_",))
        or name in {"init0_outs_ctrl", "init0_excp_rab_vt", "inv_step_ptrs"}
        or needs_events
    )
    if needs_events:
        lines.append("  Rob::Writeback wb[27]{};")
        lines.append("  Rob::readWritebacks(m.in, wb);")
    if needs_exc_wb:
        lines.append("  Rob::ExceptionWriteback exceptionWb[10]{};")
        lines.append("  Rob::readExceptionWritebacks(m.in, exceptionWb);")
    if needs_events:
        lines.append("  uint32_t wbMask = 0, bankChanged[8]{};")
        lines.append("  uint16_t excMask = 0;")
        lines.append("  unsigned mmio[4]{};")
        lines.append("  Rob::buildEventMasks(m.q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged, mmio);")

    if name == "st_ptrs_ctrl":
        lines.append("  Rob::nextPtrsCtrl(m.in, m.q, m.t, pre, m.d);")
    elif name in {"st_wfi_block", "st_stuck_cnt"}:
        lines.append("  Rob::nextWfiStuckBlock(m.in, m.q, m.t, pre, m.d);")
    elif name == "st_snapshots":
        lines.append("  Rob::nextSnapshots(m.in, m.q, req, pre, m.d);")
    elif name in {"st_mmio_pending", "st_csr_ctrl", "st_csr_fflags", "st_csr_vxsat_scommit"}:
        lines.append("  Rob::nextCsrLsqMmio(m.in, m.q, m.t, pre, m.d);")
    elif name == "st_io_excp_vec":
        lines.append("  Rob::nextIoExcpVec(m.q, m.t, pre, m.d);")
    elif name == "st_perf_pipe":
        lines.append("  Rob::nextPerfPipe(m.in, m.q, m.t, pre, m.d);")
    elif name.startswith("st_deqgrp_"):
        b = int(name.split("_")[-1])
        lines.append(f"  Rob::nextDeqGroupLane<{b}>(m.q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[{b}], mmio, m.d);")
    elif name == "st_excp_enq":
        lines.append("  Rob::nextExcpEnq(m.q, m.t, req, pre, m.d);")
    elif name.startswith("st_excp_s0_"):
        lines.append("  Rob::nextExcpS0(m.q, m.t, exceptionWb, pre, m.d);")
    elif name == "st_excp_s1_cur":
        lines.append("  Rob::nextExcpS1Cur(m.q, m.t, pre, m.d);")
    elif name == "st_rab_ctrl":
        lines.append("  Rob::nextRabCtrl(m.q, pre, m.d);")
        lines.append("  Rob::nextSnapshots(m.in, m.q, req, pre, m.d);")
    elif name in {"st_rab_out_lo", "st_rab_out_hi"}:
        lines.append("  Rob::nextRabOut(m.q, pre, m.d);")
    elif name.startswith("st_rab_buf_b"):
        b = int(name.split("_b")[-1])
        lines.append(f"  Rob::nextRabBufBank<{b}>(req, pre, m.d);")
    elif name == "st_vt_ctrl":
        lines.append("  Rob::nextVtCtrl(m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextSnapshots(m.in, m.q, req, pre, m.d);")
    elif name == "st_vt_pipe":
        lines.append("  Rob::nextVtPipe(m.q, m.t, req, pre, m.d);")
        lines.append("  Rob::nextVtCtrl(m.q, m.t, pre, m.d);")
    elif name.startswith("st_vt_bank_"):
        b = int(name.split("_")[-1])
        lines.append(f"  Rob::nextVtBank<{b}>(m.q, m.d);")
    elif name.startswith("st_entries_valid_b"):
        b = int(name.split("_b")[-1])
        lines.append(f"  Rob::nextEntryValidBank<{b}>(m.q, pre, m.d);")
    elif name.startswith("st_entries_cold_b"):
        b = int(name.split("_b")[-1])
        lines.append(f"  Rob::nextEntryColdBank<{b}>(m.q, req, pre, m.d);")
    elif name.startswith("st_entries_hot_b"):
        parts = name.split("_")
        b = int(parts[3][1:])
        c = int(parts[4][1:])
        r0, r1 = c * 5, (c + 1) * 5
        lines.append(f"  Rob::nextEntryHotChunk<{b}, {r0}, {r1}>(m.q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[{b}], mmio, m.d);")
    elif name == "rst_ctrl":
        lines.append("  Rob::nextPtrsCtrl(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextWfiStuckBlock(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextSnapshots(m.in, m.q, req, pre, m.d);")
        lines.append("  Rob::nextCsrLsqMmio(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextPerfPipe(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextIoExcpVec(m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextExcpS1Cur(m.q, m.t, pre, m.d);")
    elif name == "rst_rab_vt":
        lines.append("  Rob::nextSnapshots(m.in, m.q, req, pre, m.d);")
        lines.append("  Rob::nextRabCtrl(m.q, pre, m.d);")
        lines.append("  Rob::nextVtCtrl(m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextVtPipe(m.q, m.t, req, pre, m.d);")
    elif name == "rst_entries_valid":
        for b in range(8):
            lines.append(f"  Rob::nextEntryValidBank<{b}>(m.q, pre, m.d);")
    elif name == "init0_outs_ctrl":
        lines.append("  Rob::nextPtrsCtrl(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextWfiStuckBlock(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextSnapshots(m.in, m.q, req, pre, m.d);")
        lines.append("  Rob::nextCsrLsqMmio(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextPerfPipe(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextIoExcpVec(m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextExcpEnq(m.q, m.t, req, pre, m.d);")
        lines.append("  Rob::nextExcpS0(m.q, m.t, exceptionWb, pre, m.d);")
        lines.append("  Rob::nextExcpS1Cur(m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextRabCtrl(m.q, pre, m.d);")
        lines.append("  Rob::nextVtCtrl(m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextVtPipe(m.q, m.t, req, pre, m.d);")
    elif name == "init0_excp_rab_vt":
        lines.append("  Rob::nextSnapshots(m.in, m.q, req, pre, m.d);")
        lines.append("  Rob::nextExcpEnq(m.q, m.t, req, pre, m.d);")
        lines.append("  Rob::nextExcpS0(m.q, m.t, exceptionWb, pre, m.d);")
        lines.append("  Rob::nextExcpS1Cur(m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextRabCtrl(m.q, pre, m.d);")
        lines.append("  Rob::nextRabOut(m.q, pre, m.d);")
        lines.append("  Rob::nextVtCtrl(m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextVtPipe(m.q, m.t, req, pre, m.d);")
        for b in range(4):
            lines.append(f"  Rob::nextVtBank<{b}>(m.q, m.d);")
    elif name == "init0_deqgrp":
        for b in range(8):
            lines.append(f"  Rob::nextDeqGroupLane<{b}>(m.q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[{b}], mmio, m.d);")
    elif name == "init0_rab_buf_lo":
        for b in range(4):
            lines.append(f"  Rob::nextRabBufBank<{b}>(req, pre, m.d);")
    elif name == "init0_rab_buf_hi":
        for b in range(4, 8):
            lines.append(f"  Rob::nextRabBufBank<{b}>(req, pre, m.d);")
    elif name.startswith("init0_entries_b"):
        b = int(name.split("_b")[-1])
        lines.append(f"  Rob::nextEntryValidBank<{b}>(m.q, pre, m.d);")
        lines.append(f"  Rob::nextEntryColdBank<{b}>(m.q, req, pre, m.d);")
        lines.append(f"  Rob::nextEntryHotChunk<{b}, 0, 20>(m.q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[{b}], mmio, m.d);")
    elif name == "inv_step_ptrs":
        lines.append("  Rob::nextPtrsCtrl(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextWfiStuckBlock(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextSnapshots(m.in, m.q, req, pre, m.d);")
        lines.append("  Rob::nextCsrLsqMmio(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextPerfPipe(m.in, m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextIoExcpVec(m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextExcpEnq(m.q, m.t, req, pre, m.d);")
        lines.append("  Rob::nextExcpS0(m.q, m.t, exceptionWb, pre, m.d);")
        lines.append("  Rob::nextExcpS1Cur(m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextRabCtrl(m.q, pre, m.d);")
        lines.append("  Rob::nextVtCtrl(m.q, m.t, pre, m.d);")
        lines.append("  Rob::nextVtPipe(m.q, m.t, req, pre, m.d);")
    else:
        raise ValueError(f"Unhandled slice name: {name}")
    return lines


def emit_inv_assertions():
    """Emit complete inductive-invariant assertions on post-state m.d matching sym_init_rob_q."""
    return [
        '  __ESBMC_assert(m.d.initialized == true, "inv.initialized");',
        '  __ESBMC_assert(m.d.walkInit || (m.d.walk == 0u && !m.d.walkingState && !m.d.redirectDelayed), "inv.walkInit");',
        '  __ESBMC_assert(m.d.walkingInit || (m.d.walking == 0u && (!m.d.walkingState || m.d.redirectDelayed)), "inv.walkingInit");',
        '  __ESBMC_assert(m.d.enq < 320u, "inv.enq");',
        '  __ESBMC_assert(m.d.deq < 320u, "inv.deq");',
        '  __ESBMC_assert(m.d.walkTrue < 320u, "inv.walkTrue");',
        '  __ESBMC_assert(m.d.lastWalk < 320u, "inv.lastWalk");',
        '  __ESBMC_assert(m.d.pendingPtr < 320u, "inv.pendingPtr");',
        '  __ESBMC_assert(m.d.bank < 160u && (m.d.bank & 7u) == 0u, "inv.bank");',
        '  __ESBMC_assert(m.d.walk < 320u && (Rob::index(m.d.walk) & 7u) == 0u, "inv.walk");',
        '  __ESBMC_assert(m.d.walking < 320u && (Rob::index(m.d.walking) & 7u) == 0u, "inv.walking");',
        '  __ESBMC_assert(m.d.walkLow < 8u && m.d.committed < 256u && m.d.skipWalk < 256u && m.d.redirectBegin < 256u && m.d.redirectEnd < 256u, "inv.ctrl_u8_widths");',
        '  __ESBMC_assert(m.d.rab.state < 3u && m.d.rab.enq < 512u && m.d.rab.deq < 512u && m.d.rab.walk < 512u && m.d.rab.commitSize < 256u && m.d.rab.walkSize < 256u && m.d.rab.specialSize < 256u, "inv.rab");',
        '  __ESBMC_assert(m.d.vt.state < 3u && m.d.vtPrevious < 3u && m.d.vt.enq < 128u && m.d.vt.deq < 128u && m.d.vt.walk < 128u && m.d.vt.commitSize < 16u && m.d.vt.walkSize < 16u && m.d.vt.specialSize < 16u, "inv.vt");',
        '  __ESBMC_assert(check_vtype_inv(m.d.resumeType) && check_vtype_inv(m.d.snapshotType), "inv.vt_types");',
        '  for (unsigned i = 0; i < 6u; ++i) { __ESBMC_assert(m.d.vtW.get(i).addr < 64u && check_vtype_inv(m.d.vtW.get(i).data), "inv.vtW"); }',
        '  __ESBMC_assert(check_exc_inv(m.d.enqException, 1), "inv.enqException");',
        '  __ESBMC_assert(check_exc_inv(m.d.wb1, 2), "inv.wb1");',
        '  __ESBMC_assert(check_exc_inv(m.d.exception, 0), "inv.exception");',
        '  __ESBMC_assert(check_exc_inv(m.d.exceptionOut, 3), "inv.exceptionOut");',
        '  __ESBMC_assert(check_exc_inv(m.d.vecException, 4), "inv.vecException");',
        '  for (unsigned i = 0; i < 5u; ++i) { __ESBMC_assert(check_exc_inv(m.d.wb0.get(i), 10 + (int)i), "inv.wb0"); }',
        '  for (unsigned i = 0; i < 4u; ++i) { __ESBMC_assert(m.d.snapshots.get(i).rob < 320u && m.d.snapshots.get(i).rab < 512u && m.d.snapshots.get(i).vtype < 128u && check_vtype_inv(m.d.snapshots.get(i).spec), "inv.snapshots"); }',
        '  __ESBMC_assert(m.d.wfiCycles < 0x100000u && m.d.stuck < 0x200000u && m.d.mispredBlock < 8u && m.d.flushBlock < 8u && m.d.redirectHit < 4u, "inv.wfi_stuck_widths");',
        '  __ESBMC_assert(m.d.snapEnq < 8u && m.d.snapDeq < 8u && m.d.snapValid < 16u && m.d.exceptionCommitType < 8u, "inv.snap_exc_widths");',
        '  __ESBMC_assert(m.d.vectorCommitSize < 128u && m.d.vectorReadyPipe < 4u && m.d.vtRead < 64u && m.d.vtWMask < 64u, "inv.vec_vt_widths");',
        '  __ESBMC_assert(m.d.csrFflags < 32u && m.d.storeCommit < 16u && m.d.mmio0 < 256u && m.d.mmio1 < 256u && m.d.mmio2 < 256u && m.d.mmio3 < 256u && m.d.mmioMask < 16u, "inv.csr_lsq_widths");',
        '  __ESBMC_assert(m.d.trueCommitCnt < 1024u && check_perf_inv(m.d.perf0) && check_perf_inv(m.d.perf1), "inv.perf_widths");',
    ]


def generate_one_slice(args):
    name, kind, target_outs, target_regs, reg_map, all_regs, miters_only = args
    sdir = SLICE_DIR / name
    sdir.mkdir(parents=True, exist_ok=True)
    rtl_out = sdir / f"rtl_Rob_{name}.h"

    if kind == "inv_step":
        miter = [
            f"// Auto-generated formal inductive-preservation slice: {name} ({kind})",
            "// Proves Inv(q) && LegalIn => Inv(d) for unconstrained reset in {0, 1}",
            "#define LLMCPP_DEPS_PROBE 1",
            "#define LLMCPP_FORMAL_MODE 1",
            "#define LLMCPP_FORMAL_ESBMC 1",
            '#include "Rob.h"',
            '#include "xs_rob_common.h"',
            "",
            "int main() {",
            "  static Rob m;",
            "  bool eb[8] = {false, false, false, false, false, false, false, false};",
            "  bool rb[8] = {false, false, false, false, false, false, false, false};",
            "  bool vb[4] = {false, false, false, false};",
            "  sym_init_rob_q(m.q, eb, rb, vb);",
            "  sym_init_in(m.in, -1);",
            *emit_rob_step_code(name, True),
            *emit_inv_assertions(),
            "  return 0;",
            "}",
        ]
        (sdir / f"miter_{name}.cpp").write_text("\n".join(miter) + "\n")
        return (name, True, "inv_step (20 invariant assertions)")

    if not miters_only or not rtl_out.exists():
        # Build --coi-targets spec (rtl_to_c matches against C++ field name reg_*)
        tlist = [f"out:{o}" for o in target_outs] + [f"reg:{r}" for r in target_regs]
        spec = ",".join(tlist)
        cmd = [
            sys.executable, str(RTL_TO_C),
            "--ws", str(PROBE / "ws"),
            "--unit", "Rob",
            "--out", str(PROBE / "out"),
            "--reuse-json",
            "--flat-state",
            "--coi-targets", spec,
            "--out-file", str(rtl_out),
        ]
        res = subprocess.run(cmd, capture_output=True, text=True)
        if res.returncode != 0:
            return (name, False, res.stderr[-400:])

    # Parse COI regs actually referenced inside eval_and_step of rtl_Rob_<name>.h
    rtl_txt = rtl_out.read_text()
    fn_idx = rtl_txt.find("eval_and_step")
    fn_body = rtl_txt[fn_idx:] if fn_idx >= 0 else rtl_txt
    if target_regs:
        missing_upd = [r for r in target_regs if f"State::{r} =" not in fn_body]
        if missing_upd:
            return (name, False, f"COI missing {len(missing_upd)} target reg updates, e.g. {missing_upd[:5]}")
    coi_regs = sorted(set(re.findall(r"\bState::(reg_\w+)\b", fn_body)))

    if kind == "init0":
        miter = [
            f"// Auto-generated formal cold-start Cycle-0 & Reset Base-Case slice: {name} ({kind})",
            f"// Target outputs: {len(target_outs)}, target regs: {len(target_regs)}, COI regs: {len(coi_regs)}",
            "#define LLMCPP_DEPS_PROBE 1",
            "#define LLMCPP_FORMAL_MODE 1",
            "#define LLMCPP_FORMAL_ESBMC 1",
            '#include "Rob.h"',
            f'#include "rtl_Rob_{name}.h"',
            '#include "xs_rob_common.h"',
            "",
            "int main() {",
            "  // Literal cold power-on zero state (q.initialized == false, all RTL FFs == 0)",
            "  static Rob m{};",
            "  Rtl_Rob rtl{};",
            "  Rtl_Rob::State::clear();",
            "  Rob_Out ref{};",
            "  __ESBMC_assert(m.q.initialized == false, \"init0.pre_uninitialized\");",
            "  sym_init_in(m.in, 1);",
            *emit_rob_step_code(name, True),
            "  rtl.eval_and_step(m.in, ref, true);",
        ]
        for o in target_outs:
            if o in EXTRA_OUTS:
                miter.append(f'  __ESBMC_assert((uint64_t)Rob::extra_{o}(m.in) == (uint64_t)rtl.extra_out.{o}, "init0.out.{o}");')
            else:
                miter.append(f'  __ESBMC_assert((uint64_t)m.out.{o} == (uint64_t)ref.{o}, "init0.out.{o}");')
        for r in target_regs:
            expr = reg_map[r].format(Q="m.d")
            ty, _ = all_regs[r]
            if ty == "rtlc::BV<256>":
                miter.append(f'  __ESBMC_assert(eq_bv256({expr}, rtl.q.{r}), "init0.reg.{r}");')
            else:
                miter.append(f'  __ESBMC_assert((uint64_t)({expr}) == (uint64_t)rtl.q.{r}, "init0.reg.{r}");')
        if name == "init0_outs_ctrl":
            miter.extend(emit_inv_assertions())
        if name == "init0_excp_rab_vt":
            miter.append('  __ESBMC_assert(m.d.renameCommitMask < 64u && m.d.renameWalkMask < 64u && m.d.mapMask < 64u, "inv.init0.rab_masks");')
            miter.append('  for (unsigned i = 0; i < 6u; ++i) { __ESBMC_assert(check_rename_inv(m.d.renameOut.get(i)) && check_rename_inv(m.d.mapOut.get(i)), "inv.init0.rab_out"); }')
            for b in range(4):
                miter.append(f'  for (unsigned r = 0; r < 16u; ++r) {{ __ESBMC_assert(check_vtype_inv(m.d.vtBank{b}.get(r)), "inv.init0.vtBank{b}"); }}')
        if name == "init0_deqgrp":
            miter.append('  for (unsigned i = 0; i < 8u; ++i) { __ESBMC_assert(check_entry_inv(m.d.group.get(i)), "inv.init0.deqgrp"); }')
        if name == "init0_rab_buf_lo":
            for b in range(4):
                miter.append(f'  for (unsigned r = 0; r < 32u; ++r) {{ __ESBMC_assert(check_rename_inv(m.d.ren{b}.read(r)), "inv.init0.ren{b}"); }}')
        if name == "init0_rab_buf_hi":
            for b in range(4, 8):
                miter.append(f'  for (unsigned r = 0; r < 32u; ++r) {{ __ESBMC_assert(check_rename_inv(m.d.ren{b}.read(r)), "inv.init0.ren{b}"); }}')
        if name.startswith("init0_entries_b"):
            b = int(name.split("_b")[-1])
            miter.append(f'  __ESBMC_assert((m.d.entry_valid[{b}] >> 20) == 0u && (m.d.entry_needFlush[{b}] >> 20) == 0u && (m.d.entry_mmio[{b}] >> 20) == 0u && (m.d.entry_vxsat[{b}] >> 20) == 0u && (m.d.entry_vls[{b}] >> 20) == 0u && (m.d.entry_ff0[{b}] >> 20) == 0u && (m.d.entry_ff1[{b}] >> 20) == 0u && (m.d.entry_ff2[{b}] >> 20) == 0u && (m.d.entry_ff3[{b}] >> 20) == 0u && (m.d.entry_ff4[{b}] >> 20) == 0u, "inv.init0.entry_masks");')
            miter.append(f'  for (unsigned r = 0; r < 20u; ++r) {{ __ESBMC_assert(check_cold_inv(m.d.cold{b}.read(r)) && check_hot_inv(m.d.hot{b}.get(r)), "inv.init0.entries_b{b}"); }}')
        miter.append("  return 0;")
        miter.append("}")
        (sdir / f"miter_{name}.cpp").write_text("\n".join(miter) + "\n")
        return (name, True, f"init0 outs={len(target_outs)} regs={len(target_regs)} coi={len(coi_regs)}")

    # Determine which banked arrays are needed in sym_init_rob_q
    e_banks = [False] * 8
    r_banks = [False] * 8
    v_banks = [False] * 4
    for r in coi_regs + target_regs:
        if r.startswith("reg_robEntries_"):
            slot = int(r.split("_")[2])
            e_banks[slot & 7] = True
        elif r.startswith("reg_rab_renameBuffer_"):
            idx = int(r.split("_")[3])
            r_banks[idx & 7] = True
        elif r.startswith("reg_vtypeBuffer_vtypeBuffer_dataBanks_"):
            b = int(r.split("_")[4])
            v_banks[b] = True
    # Also if slice checks robDeqGroup_i or csr/stuck or rab_out or to_decode, enable needed banks on Rob side
    if name in {"out_to_decode_walk", "out_to_decode_cv_lo", "out_to_decode_cv_hi", "out_to_decode_vsetvl", "st_vt_ctrl"}:
        v_banks = [True] * 4
    if name in {"st_rab_out_lo", "st_rab_out_hi"}:
        r_banks = [True] * 8
    if name.startswith("st_deqgrp_"):
        e_banks[int(name.split("_")[-1])] = True

    do_seq = len(target_regs) > 0
    reset_mode = 1 if kind == "reset" else -1
    miter = [
        f"// Auto-generated formal miter slice: {name} ({kind})",
        f"// Target outputs: {len(target_outs)}, target regs: {len(target_regs)}, COI regs: {len(coi_regs)}",
        "#define LLMCPP_DEPS_PROBE 1",
        "#define LLMCPP_FORMAL_MODE 1",
        "#define LLMCPP_FORMAL_ESBMC 1",
        '#include "Rob.h"',
        f'#include "rtl_Rob_{name}.h"',
        '#include "xs_rob_common.h"',
        "",
        "int main() {",
        "  static Rob m;",
        "  Rtl_Rob rtl;",
        "  Rob_Out ref{};",
        f"  bool eb[8] = {{{', '.join('true' if x else 'false' for x in e_banks)}}};",
        f"  bool rb[8] = {{{', '.join('true' if x else 'false' for x in r_banks)}}};",
        f"  bool vb[4] = {{{', '.join('true' if x else 'false' for x in v_banks)}}};",
        "  sym_init_rob_q(m.q, eb, rb, vb);",
        f"  sym_init_in(m.in, {reset_mode});",
    ]

    # Sync ONLY COI regs read by this slice's RTL!
    for r in coi_regs:
        expr = reg_map[r].format(Q="m.q")
        miter.append(f"  rtl.q.{r} = {expr};")

    miter.extend(emit_rob_step_code(name, do_seq))
    miter.append(f"  rtl.eval_and_step(m.in, ref, {'true' if do_seq else 'false'});")

    for o in target_outs:
        if o in EXTRA_OUTS:
            miter.append(f'  __ESBMC_assert((uint64_t)Rob::extra_{o}(m.in) == (uint64_t)rtl.extra_out.{o}, "out.{o}");')
        else:
            miter.append(f'  __ESBMC_assert((uint64_t)m.out.{o} == (uint64_t)ref.{o}, "out.{o}");')
    for r in target_regs:
        expr = reg_map[r].format(Q="m.d")
        ty, _ = all_regs[r]
        if ty == "rtlc::BV<256>":
            miter.append(f'  __ESBMC_assert(eq_bv256({expr}, rtl.q.{r}), "reg.{r}");')
        else:
            miter.append(f'  __ESBMC_assert((uint64_t)({expr}) == (uint64_t)rtl.q.{r}, "reg.{r}");')
    if name == "st_rab_out_lo":
        miter.append('  __ESBMC_assert(m.d.renameCommitMask < 64u && m.d.renameWalkMask < 64u && m.d.mapMask < 64u, "inv.rab_masks");')
        miter.append('  for (unsigned i = 0; i < 3u; ++i) { __ESBMC_assert(check_rename_inv(m.d.renameOut.get(i)) && check_rename_inv(m.d.mapOut.get(i)), "inv.rab_out_lo"); }')
    if name == "st_rab_out_hi":
        miter.append('  for (unsigned i = 3; i < 6u; ++i) { __ESBMC_assert(check_rename_inv(m.d.renameOut.get(i)) && check_rename_inv(m.d.mapOut.get(i)), "inv.rab_out_hi"); }')
    if name.startswith("st_rab_buf_b"):
        b = int(name.split("_b")[-1])
        miter.append(f'  for (unsigned r = 0; r < 32u; ++r) {{ __ESBMC_assert(check_rename_inv(m.d.ren{b}.read(r)), "inv.ren{b}"); }}')
    if name.startswith("st_vt_bank_"):
        b = int(name.split("_")[-1])
        miter.append(f'  for (unsigned r = 0; r < 16u; ++r) {{ __ESBMC_assert(check_vtype_inv(m.d.vtBank{b}.get(r)), "inv.vtBank{b}"); }}')
    if name.startswith("st_deqgrp_"):
        b = int(name.split("_")[-1])
        miter.append(f'  __ESBMC_assert(check_entry_inv(m.d.group.get_c<{b}>()), "inv.deqgrp_{b}");')
    if name.startswith("st_entries_valid_b"):
        b = int(name.split("_b")[-1])
        miter.append(f'  __ESBMC_assert((m.d.entry_valid[{b}] >> 20) == 0u, "inv.entry_valid_mask");')
    if name.startswith("st_entries_cold_b"):
        b = int(name.split("_b")[-1])
        miter.append(f'  __ESBMC_assert((m.d.entry_vls[{b}] >> 20) == 0u, "inv.entry_vls_mask");')
        miter.append(f'  for (unsigned r = 0; r < 20u; ++r) {{ __ESBMC_assert(check_cold_inv(m.d.cold{b}.read(r)), "inv.cold{b}"); }}')
    if name.startswith("st_entries_hot_b"):
        parts = name.split("_")
        b = int(parts[3][1:])
        c = int(parts[4][1:])
        r0, r1 = c * 5, (c + 1) * 5
        miter.append(f'  __ESBMC_assert((m.d.entry_needFlush[{b}] >> 20) == 0u && (m.d.entry_mmio[{b}] >> 20) == 0u && (m.d.entry_vxsat[{b}] >> 20) == 0u && (m.d.entry_ff0[{b}] >> 20) == 0u && (m.d.entry_ff1[{b}] >> 20) == 0u && (m.d.entry_ff2[{b}] >> 20) == 0u && (m.d.entry_ff3[{b}] >> 20) == 0u && (m.d.entry_ff4[{b}] >> 20) == 0u, "inv.entry_hot_masks");')
        miter.append(f'  for (unsigned r = {r0}u; r < {r1}u; ++r) {{ __ESBMC_assert(check_hot_inv(m.d.hot{b}.get(r)), "inv.hot{b}_c{c}"); }}')
    miter.append("  return 0;")
    miter.append("}")

    miter_cpp = sdir / f"miter_{name}.cpp"
    miter_cpp.write_text("\n".join(miter) + "\n")
    return (name, True, f"outs={len(target_outs)} regs={len(target_regs)} coi={len(coi_regs)} lines={rtl_txt.count(chr(10))}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--audit-only", action="store_true")
    ap.add_argument("--slices", default="", help="Comma-separated slice names to generate")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--miters-only", action="store_true")
    ap.add_argument("--jobs", type=int, default=16)
    args = ap.parse_args()

    all_regs, in_fields, in_widths, out_s_fields, out_0_fields = parse_rtl_state_and_ports()
    reg_map = build_reg_map(all_regs)
    slices = build_slices(all_regs, out_s_fields, out_0_fields)

    print(f"AUDIT PASS: {len(reg_map)}/{len(all_regs)} RTL registers mapped (100.0%)")
    print(f"AUDIT PASS: {len(out_s_fields) + len(out_0_fields) + len(EXTRA_OUTS)} RTL outputs covered (100.0%, incl. {len(EXTRA_OUTS)} extra top-level pass-through)")
    print(f"Total slices: {len(slices)} (step={sum(1 for s in slices if s[1]=='step')}, reset={sum(1 for s in slices if s[1]=='reset')}, init0={sum(1 for s in slices if s[1]=='init0')}, inv_step={sum(1 for s in slices if s[1]=='inv_step')})")

    if args.audit_only:
        for name, kind, outs, regs in slices:
            print(f"  {name:24s} {kind:5s} outs={len(outs):3d} regs={len(regs):4d}")
        return

    make_flattened_ports_h()
    gen_common_init_header(in_fields, in_widths)

    if args.slices:
        wanted = set(args.slices.split(","))
        chosen = [s for s in slices if s[0] in wanted]
    elif args.all:
        chosen = slices
    else:
        print("Specify --audit-only, --slices ..., or --all")
        return

    SLICE_DIR.mkdir(parents=True, exist_ok=True)
    (WORK / "slice_list.txt").write_text("\n".join(s[0] for s in chosen) + "\n")

    work_items = [(n, k, o, r, reg_map, all_regs, args.miters_only) for n, k, o, r in chosen]
    ok = 0
    with concurrent.futures.ProcessPoolExecutor(max_workers=args.jobs) as ex:
        for name, success, msg in ex.map(generate_one_slice, work_items):
            if success:
                ok += 1
            else:
                print(f"FAIL {name}: {msg}", file=sys.stderr)
    print(f"Generated {ok}/{len(chosen)} slices in {SLICE_DIR}")


if __name__ == "__main__":
    main()
