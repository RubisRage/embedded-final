#!/usr/bin/env python3
"""Prepare and check the frozen FIR Compiler standalone 100 MHz qualification.

This script never launches Vivado. It performs the non-Vivado preparation and
verification for the standalone qualification on the PYNQ-Z2 part:

* writes the derived real COE file from the frozen configuration in
  ml/coeffs/fir.json (via scripts/gen_fir_coe.py);
* writes the 10 ns aclk XDC constraint (fir_standalone.xdc);
* writes a ready-to-use Tcl script (fir_qual.tcl) that a human runs from the
  Vivado GUI / Tcl console to create the FIR Compiler v7.2 IP with the frozen
  configuration, generate its targets, copy the MIF/configuration summary,
  synthesize/implement it out-of-context and write the timing/utilization
  reports under results/fir_compiler/;
* checks the generated MIF against the frozen Q15 coefficients, parses the
  configuration and timing/utilization reports the human saved, and writes
  fir_qualification.json and summary.md.

Usage:
  python3 scripts/run_fir_qual.py                  # write COE/XDC/Tcl (+check if reports exist)
  python3 scripts/run_fir_qual.py --check          # verify existing reports only
  python3 scripts/run_fir_qual.py --work-dir results/fir_compiler/work --results-dir results/fir_compiler

Manual Vivado step:
  1. In the Vivado GUI Tcl console run:
       source results/fir_compiler/work/fir_qual.tcl
     This creates the IP, runs synthesis/implementation and writes the reports
     (timing_slack.txt, timing_summary.rpt, timing_setup.rpt, timing_hold.rpt,
     utilization.rpt, utilization_hierarchical.rpt, clock_utilization.rpt,
     design_analysis.rpt, qual_config.txt, d_fir_0_0.mif) into results/fir_compiler/.
  2. Run `python3 scripts/run_fir_qual.py --check` to verify the reports.
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT_DIR = Path(__file__).resolve().parent
sys.path.insert(0, str(SCRIPT_DIR))

from gen_fir_coe import check_mif, load_frozen, write_real_coe  # noqa: E402

PART = "xc7z020clg400-1"
CLOCK_NS = 10.0
CLOCK_MHZ = 100.0


def _rel(path: Path) -> str:
    try:
        return str(path.resolve().relative_to(ROOT))
    except ValueError:
        return str(path)


def prepare_inputs(work_dir: Path, results_dir: Path) -> dict:
    """Write derived COE, XDC constraint and the Vivado Tcl script."""
    work_dir.mkdir(parents=True, exist_ok=True)
    results_dir.mkdir(parents=True, exist_ok=True)
    q, n, bits = load_frozen()
    coe = results_dir / "fir_real.coe"
    write_real_coe(coe, q, bits)
    xdc = work_dir / "fir_standalone.xdc"
    xdc.write_text(
        "create_clock -period %.3f -name aclk [get_ports aclk]\n"
        "set_input_delay 1.000 -clock aclk [get_ports {aresetn s_axis_data_tvalid s_axis_data_tdata* m_axis_data_tready}]\n"
        "set_output_delay 1.000 -clock aclk [get_ports {s_axis_data_tready m_axis_data_tvalid m_axis_data_tdata*}]\n" % CLOCK_NS
    )
    tcl = work_dir / "fir_qual.tcl"
    tcl.write_text(
        "# FIR Compiler standalone qualification script (FIR Compiler v7.2, %(part)s).\n"
        "# Run from the Vivado GUI Tcl console:\n"
        "#   source {%(tcl)s}\n"
        "# It creates the IP with the frozen configuration, generates targets,\n"
        "# runs out-of-context synthesis/implementation at %(mhz).0f MHz and writes\n"
        "# the reports consumed by `python3 scripts/run_fir_qual.py --check`.\n"
        "set work {%(work)s}\n"
        "set results {%(results)s}\n"
        "set coe {%(coe)s}\n"
        "set xdc {%(xdc)s}\n"
        "create_project p {%(work)s/p} -part %(part)s -force\n"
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
        "set fp [open {%(results)s/qual_config.txt} w]\n"
        "puts $fp \"C_DATA_MEMTYPE=[get_property CONFIG.C_DATA_MEMTYPE $p]\"\n"
        "puts $fp \"C_DATA_MEM_PACKING=[get_property CONFIG.C_DATA_MEM_PACKING $p]\"\n"
        "puts $fp \"C_LATENCY=[get_property CONFIG.C_LATENCY $p]\"\n"
        "puts $fp \"C_COEF_FILE_LINES=[get_property CONFIG.C_COEF_FILE_LINES $p]\"\n"
        "close $fp\n"
        "file copy -force {%(work)s/p/p.gen/sources_1/ip/d_fir_0_0/d_fir_0_0.mif} {%(results)s/d_fir_0_0.mif}\n"
        "close_project\n"
        "read_xdc $xdc\n"
        "read_ip {%(work)s/p/p.srcs/sources_1/ip/d_fir_0_0/d_fir_0_0.xci}\n"
        "synth_design -top d_fir_0_0 -part %(part)s -mode out_of_context\n"
        "opt_design\n"
        "place_design\n"
        "route_design\n"
        "set wns [get_property SLACK [get_timing_paths -delay_type max -max_paths 1 -nworst 1]]\n"
        "set whs [get_property SLACK [get_timing_paths -delay_type min -max_paths 1 -nworst 1]]\n"
        "set fp [open {%(results)s/timing_slack.txt} w]\n"
        "puts $fp \"WNS=$wns\"\n"
        "puts $fp \"WHS=$whs\"\n"
        "close $fp\n"
        "report_timing_summary -delay_type min_max -report_unconstrained -max_paths 10 -file {%(results)s/timing_summary.rpt}\n"
        "report_timing -delay_type max -max_paths 5 -nworst 1 -file {%(results)s/timing_setup.rpt}\n"
        "report_timing -delay_type min -max_paths 5 -nworst 1 -file {%(results)s/timing_hold.rpt}\n"
        "report_utilization -file {%(results)s/utilization.rpt}\n"
        "report_utilization -hierarchical -file {%(results)s/utilization_hierarchical.rpt}\n"
        "report_clock_utilization -file {%(results)s/clock_utilization.rpt}\n"
        "report_design_analysis -complexity -file {%(results)s/design_analysis.rpt}\n"
        "puts \"QUAL_DONE WNS=$wns WHS=$whs\"\n"
        % {"work": work_dir, "results": results_dir, "coe": coe, "xdc": xdc,
           "part": PART, "tcl": tcl, "mhz": CLOCK_MHZ}
    )
    return {
        "coe": _rel(coe),
        "xdc": _rel(xdc),
        "tcl": _rel(tcl),
    }


def check_reports(work_dir: Path, results_dir: Path) -> dict | None:
    """Parse and verify human-generated qualification reports.

    Returns None if no qualification reports exist yet.
    """
    q, n, _ = load_frozen()
    coe = results_dir / "fir_real.coe"
    mif = results_dir / "d_fir_0_0.mif"
    cfg_path = results_dir / "qual_config.txt"
    slack_path = results_dir / "timing_slack.txt"
    util_path = results_dir / "utilization.rpt"
    report_files = [
        results_dir / "timing_summary.rpt",
        results_dir / "timing_setup.rpt",
        results_dir / "timing_hold.rpt",
        util_path,
        results_dir / "utilization_hierarchical.rpt",
        results_dir / "clock_utilization.rpt",
        results_dir / "design_analysis.rpt",
    ]
    if not any(p.exists() for p in [mif, cfg_path, slack_path, util_path, *report_files]):
        return None

    mif_ok = mif.exists() and check_mif(mif, q, n)
    cfg = {}
    if cfg_path.exists():
        for line in cfg_path.read_text().splitlines():
            if "=" in line:
                k, v = line.split("=", 1)
                cfg[k.strip()] = v.strip()
    slack = {}
    if slack_path.exists():
        for line in slack_path.read_text().splitlines():
            if "=" in line:
                k, v = line.split("=", 1)
                try:
                    slack[k.strip()] = float(v.strip())
                except ValueError:
                    pass
    # Parse utilization values from report_utilization.
    util = {}
    if util_path.exists():
        text = util_path.read_text(errors="replace")
        for key, pat in [
            ("lut", r"\|\s*Slice LUTs\s*\|\s*(\d+)\s*\|"),
            ("ff", r"\|\s*Slice Registers\s*\|\s*(\d+)\s*\|"),
            ("bram", r"\|\s*Block RAM Tile\s*\|\s*([0-9.]+)\s*\|"),
            ("dsp", r"\|\s*DSPs\s*\|\s*(\d+)\s*\|"),
        ]:
            m = re.search(pat, text)
            if m:
                util[key] = float(m.group(1)) if "." in m.group(1) else int(m.group(1))
    wns = slack.get("WNS")
    whs = slack.get("WHS")
    timing_ok = wns is not None and whs is not None and wns >= 0.0 and whs >= 0.0
    config_ok = cfg.get("C_DATA_MEMTYPE") == "1" and cfg.get("C_LATENCY") == "37"
    passed = bool(mif_ok and config_ok and timing_ok)

    summary = {
        "schema": "fir-standalone-qual-v1",
        "generated_at": datetime.now(timezone.utc).isoformat(timespec="seconds"),
        "part": PART,
        "tool": "Vivado 2026.1",
        "clock_mhz": CLOCK_MHZ,
        "clock_period_ns": CLOCK_NS,
        "input_delay_ns": 1.0,
        "output_delay_ns": 1.0,
        "frozen_coefficients": str(Path("ml/coeffs/fir.json")),
        "derived_coe": _rel(coe),
        "mif_check": "PASS" if mif_ok else "FAIL",
        "config": cfg,
        "wns_ns": wns,
        "whs_ns": whs,
        "timing_met": timing_ok,
        "utilization": util,
        "pass": passed,
        "artifacts": {
            "timing_summary": _rel(results_dir / "timing_summary.rpt"),
            "timing_setup": _rel(results_dir / "timing_setup.rpt"),
            "timing_hold": _rel(results_dir / "timing_hold.rpt"),
            "utilization": _rel(util_path),
            "utilization_hierarchical": _rel(results_dir / "utilization_hierarchical.rpt"),
            "clock_utilization": _rel(results_dir / "clock_utilization.rpt"),
            "design_analysis": _rel(results_dir / "design_analysis.rpt"),
            "mif": _rel(mif),
            "coe": _rel(coe),
        },
    }
    (results_dir / "fir_qualification.json").write_text(json.dumps(summary, indent=2) + "\n")
    md = [
        "# FIR Compiler standalone qualification",
        "",
        f"- Part: `{PART}`, clock {CLOCK_NS:.1f} ns ({CLOCK_MHZ:.0f} MHz), I/O delays 1 ns",
        f"- Frozen coefficients: `ml/coeffs/fir.json`; derived real COE: `{summary['derived_coe']}`",
        f"- Generated MIF vs frozen Q15 coefficients: **{summary['mif_check']}**",
        f"- Configuration: `{cfg}`",
        f"- Setup WNS: **{wns} ns**; Hold WHS: **{whs} ns**",
        f"- Utilization: `{util}`",
        f"- Result: **{'PASS' if passed else 'FAIL'}**",
        "",
        "Reports: `timing_summary.rpt`, `timing_setup.rpt`, `timing_hold.rpt`, "
        "`utilization.rpt`, `utilization_hierarchical.rpt`, `clock_utilization.rpt`, "
        "`design_analysis.rpt`.",
        "",
    ]
    (results_dir / "summary.md").write_text("\n".join(md))
    return summary


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--work-dir", type=Path, default=ROOT / "results" / "fir_compiler" / "work")
    ap.add_argument("--results-dir", type=Path, default=ROOT / "results" / "fir_compiler")
    ap.add_argument("--check", action="store_true",
                    help="only verify existing reports (fail if missing or incomplete)")
    args = ap.parse_args()

    work_dir = args.work_dir.resolve()
    results_dir = args.results_dir.resolve()

    if not args.check:
        prepared = prepare_inputs(work_dir, results_dir)
        print("Prepared FIR Compiler qualification inputs (Vivado not launched):")
        print(json.dumps(prepared, indent=2))
    else:
        prepared = None

    summary = check_reports(work_dir, results_dir)
    if summary is None:
        if args.check:
            print("No qualification reports found under "
                  f"{results_dir}. In the Vivado GUI Tcl console run:\n"
                  f"  source {work_dir / 'fir_qual.tcl'}", file=sys.stderr)
            return 1
        print("\nNo qualification reports present yet. Manual step:")
        print(f"  In the Vivado GUI Tcl console run: source {work_dir / 'fir_qual.tcl'}")
        print("  Then re-run: python3 scripts/run_fir_qual.py --check")
        return 0

    print(json.dumps({k: summary[k] for k in
                      ("mif_check", "config", "wns_ns", "whs_ns", "timing_met",
                       "utilization", "pass")}, indent=2))
    return 0 if summary["pass"] else 1


if __name__ == "__main__":
    sys.exit(main())
