# FPGA-Accelerated Hand-Gesture Recognition Using IMU Data: Comparing CNNs and SNNs

Zynq-7020 (PYNQ-Z2) implementation of hand-gesture recognition from a 6-axis IMU,
comparing a 1D depthwise-separable CNN and a LIF SNN across raw, FIR-filtered and
IIR-filtered inputs. The scope is the core ZYNQ system; the PCB task and optional DFX
bonus are excluded.

## Repository map

| Path | Contents |
|---|---|
| `dataset/` | CNN and SNN dataset for training, validation and test. |
| `recording/` | Standalone recording tooling: acquisition bitstream/XSA, bare-metal recorder firmware, Vitis recorder workspace and host session scripts (`recording/firmware/`, `recording/host/`, `recording/hw/`, `recording/vitis/`). |
| `ml/` | Python data protocol, filter design, training, bit-exact fixed-point references, frozen model exports and evaluation results (`ml/coeffs/`, `ml/weights/`, `ml/results/`). |
| `hardware/rtl/` | VHDL acquisition and gesture-system modules (SPI/IMU, filters, live/replay sources, ring writer, AXI control, variant wrappers). |
| `hardware/tb/` | VHDL testbenches for the acquisition, filter, storage and integration modules. |
| `hardware/hls/` | Vitis HLS components `iir_filter`, `cnn_accel`, `snn_accel` (C++ sources, testbenches, `hls_config.cfg`, packaged IP and generated assets). |
| `hardware/constraints/` | PYNQ-Z2 pinout and IMU SPI/live I/O constraints. |
| `hardware/vivado/projects/` | Local Vivado 2026.1 projects for the 12 gesture variants (`gesture_<model>_<filter>_<source>`). |
| `vitis/` | Local Vitis 2026.1 embedded workspace: 12 per-variant platform/application pairs (`gesture_<variant>_{platform,app}`) built from the XSAs; shared bare-metal firmware sources live in `vitis/firmware/`. |
| `host/` | PC-side Python serial client, protocol/reference helpers, live demo UI. |
| `scripts/` | Simulation, asset-generation. |

