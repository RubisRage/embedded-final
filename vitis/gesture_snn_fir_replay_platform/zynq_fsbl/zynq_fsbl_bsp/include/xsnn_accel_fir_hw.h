// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
// control
// 0x00 : Control signals
//        bit 0  - ap_start (Read/Write/COH)
//        bit 1  - ap_done (Read/COR)
//        bit 2  - ap_idle (Read)
//        bit 3  - ap_ready (Read/COR)
//        bit 7  - auto_restart (Read/Write)
//        bit 9  - interrupt (Read)
//        others - reserved
// 0x04 : Global Interrupt Enable Register
//        bit 0  - Global Interrupt Enable (Read/Write)
//        others - reserved
// 0x08 : IP Interrupt Enable Register (Read/Write)
//        bit 0 - enable ap_done interrupt (Read/Write)
//        bit 1 - enable ap_ready interrupt (Read/Write)
//        others - reserved
// 0x0c : IP Interrupt Status Register (Read/TOW)
//        bit 0 - ap_done (Read/TOW)
//        bit 1 - ap_ready (Read/TOW)
//        others - reserved
// 0x10 : Data signal of input_win
//        bit 31~0 - input_win[31:0] (Read/Write)
// 0x14 : Data signal of input_win
//        bit 31~0 - input_win[63:32] (Read/Write)
// 0x18 : reserved
// 0x1c : Data signal of pred_out
//        bit 31~0 - pred_out[31:0] (Read)
// 0x20 : Control signal of pred_out
//        bit 0  - pred_out_ap_vld (Read/COR)
//        others - reserved
// 0x30 ~
// 0x3f : Memory 'activity_out' (4 * 32b)
//        Word n : bit [31:0] - activity_out[n]
// 0x40 ~
// 0x5f : Memory 'logits_out' (5 * 32b)
//        Word n : bit [31:0] - logits_out[n]
// 0x80 ~
// 0xff : Memory 'enc_out' (50 * 16b)
//        Word n : bit [15: 0] - enc_out[2n]
//                 bit [31:16] - enc_out[2n+1]
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XSNN_ACCEL_FIR_CONTROL_ADDR_AP_CTRL           0x00
#define XSNN_ACCEL_FIR_CONTROL_ADDR_GIE               0x04
#define XSNN_ACCEL_FIR_CONTROL_ADDR_IER               0x08
#define XSNN_ACCEL_FIR_CONTROL_ADDR_ISR               0x0c
#define XSNN_ACCEL_FIR_CONTROL_ADDR_INPUT_WIN_DATA    0x10
#define XSNN_ACCEL_FIR_CONTROL_BITS_INPUT_WIN_DATA    64
#define XSNN_ACCEL_FIR_CONTROL_ADDR_PRED_OUT_DATA     0x1c
#define XSNN_ACCEL_FIR_CONTROL_BITS_PRED_OUT_DATA     32
#define XSNN_ACCEL_FIR_CONTROL_ADDR_PRED_OUT_CTRL     0x20
#define XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_BASE 0x30
#define XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_HIGH 0x3f
#define XSNN_ACCEL_FIR_CONTROL_WIDTH_ACTIVITY_OUT     32
#define XSNN_ACCEL_FIR_CONTROL_DEPTH_ACTIVITY_OUT     4
#define XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_BASE   0x40
#define XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_HIGH   0x5f
#define XSNN_ACCEL_FIR_CONTROL_WIDTH_LOGITS_OUT       32
#define XSNN_ACCEL_FIR_CONTROL_DEPTH_LOGITS_OUT       5
#define XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_BASE      0x80
#define XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_HIGH      0xff
#define XSNN_ACCEL_FIR_CONTROL_WIDTH_ENC_OUT          16
#define XSNN_ACCEL_FIR_CONTROL_DEPTH_ENC_OUT          50

