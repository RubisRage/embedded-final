#!/usr/bin/env python3
"""Generate reference vectors and prepare the RTL/integration simulations.

This script never launches Vivado tools. It performs the non-Vivado work that
supports a human-in-the-loop flow from the Vivado GUI / Tcl console:

* regenerates the reference vectors from the frozen fixed-point models in
  ml/filters.py (and the dataset's real count slices);
* writes the derived real COE file and a ready-to-use gen_fir_ip.tcl script
  that creates the FIR Compiler IP, generates its targets and copies the
  simulation model, MIF and configuration summary into work/fir_ip/out/;
* stages one simulation directory per testbench under work/tests/<tb>/ with the
  vector directories, FIR IP model, source list and a ready-to-use sim.tcl
  script for the Vivado Tcl console;
* validates generated artifacts (FIR Compiler MIF vs frozen Q15 coefficients
  and key configuration fields) and any simulation logs saved under
  results/sim/logs/ (or work/tests/<tb>/simulate.log), writing
  simulation_summary.json/.md.

Usage:
  python3 scripts/run_rtl_sim.py                     # vectors + staging + checks
  python3 scripts/run_rtl_sim.py --only core_fir_replay
  python3 scripts/run_rtl_sim.py --vectors-only      # only regenerate vectors
  python3 scripts/run_rtl_sim.py --check             # verify existing artifacts/reports

Manual Vivado steps:
  1. In the Vivado GUI Tcl console run:
       source results/sim/work/fir_ip/gen_fir_ip.tcl
  2. Re-run this script (stages testbenches now that FIR IP files exist).
  3. For each testbench, in the Vivado Tcl console run:
       source results/sim/work/tests/<tb>/sim.tcl
     and save the simulation transcript as
       results/sim/logs/<tb>.simulate.log
  4. Run `python3 scripts/run_rtl_sim.py --check` to verify the logs.
"""
from __future__ import annotations

import argparse
import json
import re
import shutil
import sys
from datetime import datetime, timezone
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
SCRIPT_DIR = Path(__file__).resolve().parent
sys.path.insert(0, str(SCRIPT_DIR))
sys.path.insert(0, str(ROOT / "ml"))

from filters import IIRFixed, fir_fixed, iir_fixed  # noqa: E402
from gen_fir_coe import check_mif, load_frozen, write_real_coe  # noqa: E402

# Path of the Xilinx simulation glbl module, embedded in the generated Tcl.
GLBL = str(Path.home() / "tools/xilinx-sdu/2026.1/Vivado/data/verilog/src/glbl.v")
PART = "xc7z020clg400-1"
DATASET = ROOT / "dataset" / "dataset_converted" / "session_blanka" / "circle" / "circle_001.csv"
RTL_DIR = ROOT / "hardware" / "rtl"
TB_DIR = ROOT / "hardware" / "tb"
HLS_IIR_VHDL = ROOT / "hardware" / "hls" / "iir_filter" / "build_syn" / "hls" / "impl" / "ip" / "hdl" / "vhdl"

BASE_RTL = [
    "gesture_pkg.vhd",
    "imu_ctrl.vhd",
    "spi_master.vhd",
    "gesture_live_source.vhd",
    "gesture_axi_ctrl.vhd",
    "gesture_replay_source.vhd",
    "gesture_ring_writer.vhd",
    "gesture_fir_filter.vhd",
    "gesture_iir_filter.vhd",
    "gesture_pl_core.vhd",
]

# 25 FIR stimulus rows, 50 IIR rows, 8 live rows.
FIR_BOUND_A = [32767, -32768, 30000, -30000, 1234, -1234]
FIR_BOUND_B = [-32768, 32767, 25000, -25000, 0, 32767]
FIR_SAT = [32767] * 6
IIR_RESTART = [
    [32767, -32768, 30000, -30000, 1234, -1234],
    [-1629, 1898, 4253, 3211, 2622, -4690],
    [-32768, 32767, 25000, -25000, 0, 32767],
    [32767, 32767, 32767, 32767, 32767, 32767],
]
IIR_MID = [
    [12000, -8000, 4000, -2000, 1000, -500],
    [32767, -32768, 12345, -12345, 2222, -2222],
    [1000, 2000, 3000, 4000, 5000, 6000],
    [-32768, 32767, -25000, 25000, -15000, 15000],
    [777, -888, 999, -1111, 2222, -3333],
]
IIR_SINGLE = [[32767, -32768, 30000, -30000, 1234, -1234]]

TESTS = [
    {"tb": "tb_gesture_axi_ctrl", "marker": "TB_GESTURE_AXI_CTRL PASS", "fir": False, "iir": False, "vectors": []},
    {"tb": "tb_gesture_replay_source", "marker": "TB_GESTURE_REPLAY_SOURCE PASS", "fir": False, "iir": False, "vectors": []},
    {"tb": "tb_gesture_ring_writer", "marker": "TB_GESTURE_RING_WRITER PASS", "fir": False, "iir": False, "vectors": []},
    {"tb": "tb_gesture_fir_filter", "marker": "TB_GESTURE_FIR_FILTER PASS", "fir": True, "iir": False, "vectors": ["firvec"]},
    {"tb": "tb_gesture_iir_filter", "marker": "TB_GESTURE_IIR_FILTER PASS", "fir": False, "iir": True, "vectors": ["iirvec"]},
    {"tb": "tb_gesture_live_source", "marker": "TB_GESTURE_LIVE_SOURCE PASS", "fir": False, "iir": False, "vectors": []},
    {"tb": "tb_gesture_core_raw", "marker": "TB_GESTURE_CORE_RAW PASS", "fir": False, "iir": False, "vectors": []},
    {"tb": "tb_gesture_core_fir_replay", "marker": "TB_GESTURE_CORE_FIR_REPLAY PASS", "fir": True, "iir": False, "vectors": ["firvec"]},
    {"tb": "tb_gesture_core_iir_replay", "marker": "TB_GESTURE_CORE_IIR_REPLAY PASS", "fir": False, "iir": True, "vectors": ["iirvec"]},
    {"tb": "tb_gesture_core_fir_live", "marker": "TB_GESTURE_CORE_FIR_LIVE PASS", "fir": True, "iir": False, "vectors": ["firlive"]},
]


def load_real_counts() -> np.ndarray:
    data = np.loadtxt(DATASET, delimiter=",", skiprows=1)
    counts = np.rint(data[:, 2:8])
    if counts.shape[1] != 6:
        raise SystemExit("unexpected dataset column layout")
    return np.clip(counts, -32768, 32767).astype(np.int16)


def write_rows(path: Path, rows: np.ndarray) -> None:
    path.write_text("".join(" ".join(str(int(v)) for v in row) + "\n" for row in rows))


def write_seq_stim(path: Path, seqs: list[int], rows: np.ndarray) -> None:
    path.write_text("".join(
        str(seq) + " " + " ".join(str(int(v)) for v in row) + "\n"
        for seq, row in zip(seqs, rows)
    ))


def live_raw_row(p: int) -> list[int]:
    def pat(i: int) -> int:
        return (p * 37 + i * 11 + 5) % 256

    vals: list[int] = []
    for c in range(6):
        v = pat(2 * c) + 256 * pat(2 * c + 1)
        if v >= 32768:
            v -= 65536
        vals.append(v)
    return vals


def generate_vectors(vec_root: Path) -> dict:
    counts = load_real_counts()

    # FIR warm/cold: real dataset slices with injected boundary/saturation rows.
    fir_warm = np.array([
        FIR_BOUND_A, counts[10], counts[11], counts[12], counts[13],
        counts[14], counts[15], counts[16], counts[17], FIR_BOUND_B,
    ], dtype=np.int16)
    fir_cold = np.array([
        FIR_BOUND_A, counts[50], counts[51], counts[52], counts[53],
        counts[54], counts[55], counts[56], counts[57], FIR_BOUND_B,
    ], dtype=np.int16)
    fir_restart = np.array([
        [179, -1224, -1894, -1012, 2446, -1105],
        [838, -1197, 1690, -86, 337, -1440],
        [538, -22, 1063, -1269, 544, 1693],
        [-163, -1600, -2136, 1811, 25, -1609],
    ], dtype=np.int16)
    fir_single = np.array([[32767] * 6], dtype=np.int16)
    fir_stim = np.vstack([fir_warm, fir_cold, fir_restart, fir_single])
    fir_seqs = list(range(100, 110)) + list(range(200, 210)) + list(range(300, 304)) + [400]

    fir_warm_y = fir_fixed(fir_warm, init="warm")
    fir_cold_y = fir_fixed(fir_cold, init="zero")
    fir_restart_y = fir_fixed(fir_restart, init="warm")
    fir_single_y = fir_fixed(fir_single, init="warm")
    # Warm first output preserves the first real sample (unity DC gain).
    assert int(fir_warm_y[0, 0]) == int(fir_warm[0, 0])
    # Ensure the warm boundary preload actually exercises int16 clamping.
    assert int(np.sum(fir_warm_y == 32767)) > 0

    fir_dir = vec_root / "firvec"
    fir_dir.mkdir(parents=True, exist_ok=True)
    write_seq_stim(fir_dir / "stim.txt", fir_seqs, fir_stim)
    write_rows(fir_dir / "exp_warm.txt", fir_warm_y)
    write_rows(fir_dir / "exp_cold.txt", fir_cold_y)
    write_rows(fir_dir / "exp_restart.txt", fir_restart_y)
    write_rows(fir_dir / "exp_single.txt", fir_single_y)

    # IIR: real slices for warm (rows 0..19) and cold (rows 40..59), then
    # synthetic restart, malformed-frame mid, and single-sample phases.
    iir_warm = counts[0:20].copy()
    iir_cold = counts[40:60].copy()
    iir_restart = np.array(IIR_RESTART, dtype=np.int16)
    iir_mid = np.array(IIR_MID, dtype=np.int16)
    iir_single = np.array(IIR_SINGLE, dtype=np.int16)
    iir_stim = np.vstack([iir_warm, iir_cold, iir_restart, iir_mid, iir_single])
    iir_seqs = (list(range(100, 120)) + list(range(200, 220)) +
                list(range(300, 304)) + list(range(400, 405)) + [500])

    iir_warm_y = iir_fixed(iir_warm, init="warm")
    iir_cold_y = iir_fixed(iir_cold, init="zero")
    iir_restart_y = iir_fixed(iir_restart, init="warm")
    iir_single_y = iir_fixed(iir_single, init="warm")
    stream = IIRFixed(init="warm")
    for row in iir_restart:
        stream.step(row)
    # Malformed rows 400 (short) and 402 (long) produce zero frames and do
    # not advance filter state; valid rows 401, 403, 404 do.
    iir_mid_y = np.array([stream.step(iir_mid[i]) for i in (1, 3, 4)], dtype=np.int16)

    iir_dir = vec_root / "iirvec"
    iir_dir.mkdir(parents=True, exist_ok=True)
    write_seq_stim(iir_dir / "stim.txt", iir_seqs, iir_stim)
    write_rows(iir_dir / "exp_warm.txt", iir_warm_y)
    write_rows(iir_dir / "exp_cold.txt", iir_cold_y)
    write_rows(iir_dir / "exp_rest.txt", iir_restart_y)
    write_rows(iir_dir / "exp_mid.txt", iir_mid_y)
    write_rows(iir_dir / "exp_single.txt", iir_single_y)

    # Live FIR fork: pin-level SPI mock pattern and its warm FIR reference.
    live_raw = np.array([live_raw_row(p) for p in range(8)], dtype=np.int16)
    live_y = fir_fixed(live_raw, init="warm")
    assert np.array_equal(live_y[0], live_raw[0])
    live_dir = vec_root / "firlive"
    live_dir.mkdir(parents=True, exist_ok=True)
    write_rows(live_dir / "vec.txt", np.hstack([live_raw, live_y]))

    return {
        "fir_rows": int(fir_stim.shape[0]),
        "iir_rows": int(iir_stim.shape[0]),
        "iir_mid_rows": int(iir_mid_y.shape[0]),
        "live_rows": int(live_raw.shape[0]),
        "reference": "ml/filters.py::fir_fixed, IIRFixed (bit-exact fixed point)",
        "dataset_slice": str(DATASET.relative_to(ROOT)),
        "fir_warm_saturated_values": int(np.sum(fir_warm_y == 32767)),
        "fir_warm_real_rows": 8,
        "fir_cold_real_rows": 8,
    }


def fir_ip_paths(work_dir: Path) -> dict:
    gen_dir = work_dir / "fir_ip"
    out_dir = gen_dir / "out"
    return {
        "gen_dir": gen_dir,
        "out_dir": out_dir,
        "coe": gen_dir / "fir_real.coe",
        "tcl": gen_dir / "gen_fir_ip.tcl",
        "vhd": out_dir / "d_fir_0_0.vhd",
        "mif": out_dir / "d_fir_0_0.mif",
        "cfg": out_dir / "fir_ip_config.txt",
    }


def prepare_fir_ip(work_dir: Path) -> dict:
    """Write the derived COE and the Tcl script; never runs Vivado.

    If the generated IP artifacts already exist they are validated against the
    frozen coefficients and expected configuration.
    """
    paths = fir_ip_paths(work_dir)
    gen_dir = paths["gen_dir"]
    out_dir = paths["out_dir"]
    gen_dir.mkdir(parents=True, exist_ok=True)
    out_dir.mkdir(parents=True, exist_ok=True)
    q, n, bits = load_frozen()
    coe = paths["coe"]
    write_real_coe(coe, q, bits)
    tcl = paths["tcl"]
    tcl.write_text(
        "# Run this file from the Vivado GUI Tcl console:\n"
        "#   source {%s}\n"
        "# It creates the FIR Compiler v7.2 IP with the frozen configuration,\n"
        "# generates its simulation model and copies the simulation VHDL, MIF and\n"
        "# configuration summary into {%s}.\n"
        "set root {%s}\n"
        "set coe {%s}\n"
        "set out {%s}\n"
        "create_project p {%s} -part %s -force\n"
        "set_property target_language VHDL [current_project]\n"
        "create_ip -name fir_compiler -vendor xilinx.com -library ip -version 7.2 -module_name d_fir_0_0\n"
        "set p [get_ips d_fir_0_0]\n"
        "set_property -dict [list CONFIG.CoefficientSource COE_File CONFIG.Coefficient_File $coe] $p\n"
        "foreach {k v} {\n"
        "  Filter_Type Single_Rate\n"
        "  Rate_Change_Type Integer\n"
        "  Coefficient_Sign Signed\n"
        "  Coefficient_Structure Symmetric\n"
        "  Coefficient_Sets 1\n"
        "  Quantization Quantize_Only\n"
        "  Coefficient_Width 16\n"
        "  Coefficient_Fractional_Bits 15\n"
        "  Data_Width 16\n"
        "  Data_Fractional_Bits 0\n"
        "  Output_Rounding_Mode Convergent_Rounding_to_Even\n"
        "  Output_Width 17\n"
        "  Number_Channels 6\n"
        "  Channel_Sequence Basic\n"
        "  Clock_Frequency 100\n"
        "  Has_ARESETn true\n"
        "  M_DATA_Has_TREADY true\n"
        "  DATA_Has_TLAST Not_Required\n"
        "} {\n"
        "  set_property CONFIG.$k $v $p\n"
        "}\n"
        "generate_target all $p\n"
        "set fp [open {%s} w]\n"
        "puts $fp \"C_DATA_MEMTYPE=[get_property CONFIG.C_DATA_MEMTYPE $p]\"\n"
        "puts $fp \"C_DATA_MEM_PACKING=[get_property CONFIG.C_DATA_MEM_PACKING $p]\"\n"
        "puts $fp \"C_LATENCY=[get_property CONFIG.C_LATENCY $p]\"\n"
        "puts $fp \"C_HAS_ARESETn=[get_property CONFIG.C_HAS_ARESETn $p]\"\n"
        "close $fp\n"
        "file copy -force {%s/p/p.gen/sources_1/ip/d_fir_0_0/sim/d_fir_0_0.vhd} {%s}\n"
        "file copy -force {%s/p/p.gen/sources_1/ip/d_fir_0_0/d_fir_0_0.mif} {%s}\n"
        "puts {FIR_IP_GEN_DONE}\n"
        % (
            tcl, out_dir,
            ROOT, coe, out_dir, gen_dir / "p", PART,
            paths["cfg"],
            gen_dir, paths["vhd"],
            gen_dir, paths["mif"],
        )
    )
    return check_fir_ip(work_dir, q=q, n=n)


def check_fir_ip(work_dir: Path, q=None, n=None) -> dict:
    """Validate existing FIR IP artifacts without running any Vivado tool."""
    paths = fir_ip_paths(work_dir)
    if q is None or n is None:
        q, n, _ = load_frozen()
    vhd, mif, cfg_file = paths["vhd"], paths["mif"], paths["cfg"]
    info = {
        "work_dir": str(work_dir.relative_to(ROOT)) if work_dir.is_relative_to(ROOT) else str(work_dir),
        "coe": str(paths["coe"].relative_to(ROOT)) if paths["coe"].is_relative_to(ROOT) else str(paths["coe"]),
        "tcl": str(paths["tcl"].relative_to(ROOT)) if paths["tcl"].is_relative_to(ROOT) else str(paths["tcl"]),
        "vhd": str(vhd.relative_to(ROOT)) if vhd.is_relative_to(ROOT) else str(vhd),
        "mif": str(mif.relative_to(ROOT)) if mif.is_relative_to(ROOT) else str(mif),
    }
    if not (vhd.exists() and mif.exists() and cfg_file.exists()):
        info["status"] = "PENDING"
        info["mif_check"] = "PENDING"
        info["config"] = {}
        info["message"] = (
            f"FIR IP artifacts missing; in the Vivado GUI Tcl console run: source {paths['tcl']}"
        )
        return info

    cfg = {}
    for line in cfg_file.read_text().splitlines():
        if "=" in line:
            k, v = line.split("=", 1)
            cfg[k.strip()] = v.strip()
    mif_ok = check_mif(mif, q, n)
    config_ok = cfg.get("C_DATA_MEMTYPE") == "1" and cfg.get("C_LATENCY") == "37"
    info["config"] = cfg
    info["mif_check"] = "PASS" if mif_ok else "FAIL"
    info["status"] = "PASS" if (mif_ok and config_ok) else "FAIL"
    if not mif_ok:
        info["message"] = f"generated FIR MIF does not match frozen Q15 coefficients: {mif}"
    elif not config_ok:
        info["message"] = f"unexpected FIR IP configuration: {cfg}"
    else:
        info["message"] = "FIR IP artifacts valid"
    return info


def select_tests(only: list[str] | None) -> list[dict]:
    if not only:
        return TESTS
    out = []
    for spec in TESTS:
        if any(pat.lower() in spec["tb"].lower() for pat in only):
            out.append(spec)
    return out


def _rel(path: Path) -> str:
    try:
        return str(path.resolve().relative_to(ROOT))
    except ValueError:
        return str(path)


def _tcl_braced(path: Path) -> str:
    return "{" + str(path) + "}"


def stage_test(spec: dict, work_dir: Path, vec_root: Path, fir_ip: dict) -> dict:
    """Create a per-testbench working directory and a Tcl script for the GUI.

    The testbenches open vector files relative to the simulation working
    directory, so the vectors and FIR IP files are staged next to a Tcl script
    that changes into this directory before compiling and running.
    """
    tb = spec["tb"]
    cwd = work_dir / "tests" / tb
    if cwd.exists():
        shutil.rmtree(cwd)
    cwd.mkdir(parents=True)

    for vec in spec["vectors"]:
        src = (vec_root / vec).resolve()
        (cwd / vec).symlink_to(src)

    fir_vhd = None
    if spec["fir"]:
        if fir_ip.get("status") == "PENDING":
            return {
                "testbench": tb,
                "status": "PENDING",
                "staged": False,
                "message": "waiting for FIR IP artifacts; run fir_ip/gen_fir_ip.tcl in Vivado first",
                "dir": _rel(cwd),
                "tcl": None,
            }
        vhd_src = fir_ip_paths(work_dir)["vhd"]
        mif_src = fir_ip_paths(work_dir)["mif"]
        if not vhd_src.exists() or not mif_src.exists():
            return {
                "testbench": tb,
                "status": "PENDING",
                "staged": False,
                "message": f"FIR IP artifacts missing under {_rel(fir_ip_paths(work_dir)['out_dir'])}",
                "dir": _rel(cwd),
                "tcl": None,
            }
        shutil.copy2(vhd_src, cwd / "d_fir_0_0.vhd")
        shutil.copy2(mif_src, cwd / "d_fir_0_0.mif")
        fir_vhd = cwd / "d_fir_0_0.vhd"

    srcs = [RTL_DIR / f for f in BASE_RTL]
    if spec["iir"]:
        hls = sorted(HLS_IIR_VHDL.glob("*.vhd"))
        if not hls:
            raise RuntimeError(f"missing HLS IIR VHDL under {HLS_IIR_VHDL}")
        srcs.extend(hls)
    if fir_vhd is not None:
        srcs.append(fir_vhd)
    srcs.append(TB_DIR / f"{tb}.vhd")

    snap = f"snap_{tb}"
    libs = "-L work -L xpm -L unisims_ver"
    if spec["fir"]:
        libs += " -L fir_compiler_v7_2_27"
    src_lines = "\n".join(f"  {_tcl_braced(p)} \\" for p in srcs)
    tcl = cwd / "sim.tcl"
    tcl.write_text(
        f"# Simulation script for {tb}.\n"
        f"# Run from the Vivado GUI Tcl console after generating the FIR IP:\n"
        f"#   source {_tcl_braced(tcl)}\n"
        f"# The script changes into this directory so the testbench finds its\n"
        f"# relative vector files, compiles, elaborates and runs the simulation.\n"
        f"set sim_dir {_tcl_braced(cwd)}\n"
        f"set glbl {_tcl_braced(Path(GLBL))}\n"
        f"cd $sim_dir\n"
        f"xvhdl --work work -2008 \\\n"
        f"{src_lines.rstrip(' \\')}\n"
        f"xvlog --work work $glbl\n"
        f"xelab {libs} -s {snap} work.{tb} work.glbl\n"
        f"xsim {snap} -R -log simulate.log\n"
        f"# Expected pass marker: {spec['marker']}\n"
        f"# Copy simulate.log to results/sim/logs/{tb}.simulate.log and run:\n"
        f"#   python3 scripts/run_rtl_sim.py --check\n"
    )
    return {
        "testbench": tb,
        "status": "STAGED",
        "staged": True,
        "dir": _rel(cwd),
        "tcl": _rel(tcl),
        "vectors": spec["vectors"],
        "fir_ip": bool(spec["fir"]),
        "sources": [_rel(p) for p in srcs],
    }


def _find_sim_log(tb: str, work_dir: Path, results_log_dir: Path) -> Path | None:
    for cand in (
        results_log_dir / f"{tb}.simulate.log",
        results_log_dir / f"{tb}.xsim.log",
        results_log_dir / f"{tb}.log",
        work_dir / "tests" / tb / "simulate.log",
    ):
        if cand.exists():
            return cand
    return None


def check_test_log(spec: dict, work_dir: Path, results_log_dir: Path) -> dict:
    """Check a human-produced simulation log for the pass marker."""
    tb = spec["tb"]
    log = _find_sim_log(tb, work_dir, results_log_dir)
    if log is None:
        return {
            "testbench": tb,
            "status": "PENDING",
            "pass": None,
            "pass_marker": False,
            "fail_marker": False,
            "log": None,
            "message": f"no simulation log found; expected {_rel(results_log_dir / (tb + '.simulate.log'))}",
        }
    text = log.read_text(errors="replace")
    pass_marker = spec["marker"] in text
    fail_marker = bool(re.search(r"(TB_\w+\s+FAIL|FAIL:|\bFAIL\b)", text))
    passed = pass_marker and not fail_marker
    return {
        "testbench": tb,
        "status": "PASS" if passed else "FAIL",
        "pass": passed,
        "pass_marker": pass_marker,
        "fail_marker": fail_marker,
        "log": _rel(log),
        "message": "pass marker found" if passed else (
            "pass marker missing" if not pass_marker else "FAIL marker present"
        ),
    }


def write_summary(results_dir: Path, vec_meta: dict | None, fir_ip: dict,
                  stage_results: list[dict], test_results: list[dict], mode: str) -> dict:
    report = {
        "schema": "simulation-summary-v1",
        "generated_at": datetime.now(timezone.utc).isoformat(timespec="seconds"),
        "mode": mode,
        "tool": "human-in-the-loop Vivado GUI/Tcl console (no automatic tool launch)",
        "fir_ip": fir_ip,
        "tests": test_results,
    }
    if vec_meta is not None:
        report["vectors"] = vec_meta
    if stage_results:
        report["staged_tests"] = stage_results
    results_dir.mkdir(parents=True, exist_ok=True)
    (results_dir / "simulation_summary.json").write_text(json.dumps(report, indent=2) + "\n")

    md = ["# Simulation summary", "",
          f"Generated: {report['generated_at']}",
          f"Mode: {mode}", ""]
    if vec_meta is not None:
        md.append(f"- Vectors: FIR {vec_meta['fir_rows']} rows, IIR {vec_meta['iir_rows']} rows, "
                  f"live {vec_meta['live_rows']} rows; reference `{vec_meta['reference']}`")
    md.append(f"- FIR IP artifacts: {fir_ip.get('status')} (MIF check: {fir_ip.get('mif_check')}; "
              f"config `{fir_ip.get('config', {})}`)")
    if fir_ip.get("tcl"):
        md.append(f"- FIR IP Tcl script: `{fir_ip['tcl']}`")
    if stage_results:
        md.append("")
        md.append("| Testbench | Stage | Tcl script |")
        md.append("|---|---|---|")
        for s in stage_results:
            md.append(f"| `{s['testbench']}` | {s['status']} | `{s.get('tcl') or '-'}` |")
    if test_results:
        md += ["", "| Testbench | Result | Log |", "|---|---|---|"]
        for res in test_results:
            md.append(f"| `{res['testbench']}` | {res['status']} | "
                      f"`{res.get('log') or '-'}` |")
    md += ["",
           "Manual steps: in the Vivado GUI Tcl console run "
           "`source results/sim/work/fir_ip/gen_fir_ip.tcl` (once), then for "
           "each staged testbench `source results/sim/work/tests/<tb>/sim.tcl`, "
           "copy/keep the transcript as `results/sim/logs/<tb>.simulate.log`, "
           "and re-run `python3 scripts/run_rtl_sim.py --check`.",
           ""]
    (results_dir / "simulation_summary.md").write_text("\n".join(md))
    return report


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--work-dir", type=Path, default=ROOT / "results" / "sim" / "work")
    ap.add_argument("--results-dir", type=Path, default=ROOT / "results" / "sim")
    ap.add_argument("--only", nargs="+", default=None,
                    help="only testbenches whose name contains one of these substrings")
    ap.add_argument("--vectors-only", action="store_true",
                    help="only regenerate reference vectors and metadata")
    ap.add_argument("--check", action="store_true",
                    help="verify existing FIR IP artifacts and simulation logs "
                         "without regenerating vectors or staging")
    args = ap.parse_args()

    work_dir = args.work_dir.resolve()
    results_dir = args.results_dir.resolve()
    vec_root = work_dir / "vectors"
    log_dir = results_dir / "logs"
    results_dir.mkdir(parents=True, exist_ok=True)

    if args.check:
        fir_ip = check_fir_ip(work_dir)
        tests = select_tests(args.only)
        if not tests:
            print("No testbenches selected.", file=sys.stderr)
            return 2
        test_results = [check_test_log(spec, work_dir, log_dir) for spec in tests]
        report = write_summary(results_dir, None, fir_ip, [], test_results, "check")
        print("=== Check summary ===")
        print(f"FIR IP: {fir_ip['status']} ({fir_ip.get('message', '')})")
        for res in test_results:
            print(f"{res['testbench']:32s} {res['status']:8s} {res.get('log') or ''}")
        statuses = {r["status"] for r in test_results}
        if fir_ip["status"] == "FAIL" or "FAIL" in statuses:
            return 1
        if fir_ip["status"] == "PENDING" or "PENDING" in statuses:
            return 2
        print(f"Wrote {_rel(results_dir / 'simulation_summary.json')} and .md")
        return 0

    print(f"Generating reference vectors in {vec_root} ...", flush=True)
    vec_meta = generate_vectors(vec_root)
    print("Vectors:", json.dumps(vec_meta), flush=True)
    if args.vectors_only:
        fir_ip = check_fir_ip(work_dir)
        write_summary(results_dir, vec_meta, fir_ip, [], [], "vectors-only")
        return 0

    print("Preparing FIR Compiler COE and Tcl script (not running Vivado) ...", flush=True)
    fir_ip = prepare_fir_ip(work_dir)
    print("FIR IP:", json.dumps(fir_ip), flush=True)

    tests = select_tests(args.only)
    if not tests:
        print("No testbenches selected.", file=sys.stderr)
        return 2

    print("Staging testbench directories and Tcl scripts ...", flush=True)
    stage_results = []
    for spec in tests:
        staged = stage_test(spec, work_dir, vec_root, fir_ip)
        stage_results.append(staged)
        print(f"staged {spec['tb']}: {staged['status']} "
              f"({staged.get('tcl') or staged.get('message')})", flush=True)

    test_results = [check_test_log(spec, work_dir, log_dir) for spec in tests]
    write_summary(results_dir, vec_meta, fir_ip, stage_results, test_results, "prepare")

    print("\n=== Manual Vivado steps ===")
    if fir_ip["status"] == "PENDING":
        print(f"1. In the Vivado GUI Tcl console run: source {fir_ip['tcl']}")
        print("   Then re-run this script to stage the FIR-dependent testbenches.")
    else:
        print(f"1. FIR IP artifacts: {fir_ip['status']} ({fir_ip.get('mif_check')})")
    print("2. For each testbench, in the Vivado Tcl console run:")
    for s in stage_results:
        if s.get("tcl"):
            print(f"     source {s['tcl']}")
    print("3. Save each transcript as results/sim/logs/<tb>.simulate.log and run:")
    print("     python3 scripts/run_rtl_sim.py --check")
    print(f"Wrote {_rel(results_dir / 'simulation_summary.json')} and .md")
    return 0


if __name__ == "__main__":
    sys.exit(main())
