// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
/***************************** Include Files *********************************/
#include "xcnn_accel_raw.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XCnn_accel_raw_CfgInitialize(XCnn_accel_raw *InstancePtr, XCnn_accel_raw_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Control_BaseAddress = ConfigPtr->Control_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XCnn_accel_raw_Start(XCnn_accel_raw *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_AP_CTRL) & 0x80;
    XCnn_accel_raw_WriteReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XCnn_accel_raw_IsDone(XCnn_accel_raw *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XCnn_accel_raw_IsIdle(XCnn_accel_raw *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XCnn_accel_raw_IsReady(XCnn_accel_raw *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XCnn_accel_raw_EnableAutoRestart(XCnn_accel_raw *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_accel_raw_WriteReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_AP_CTRL, 0x80);
}

void XCnn_accel_raw_DisableAutoRestart(XCnn_accel_raw *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_accel_raw_WriteReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_AP_CTRL, 0);
}

void XCnn_accel_raw_Set_input_win(XCnn_accel_raw *InstancePtr, u64 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_accel_raw_WriteReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_INPUT_WIN_DATA, (u32)(Data));
    XCnn_accel_raw_WriteReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_INPUT_WIN_DATA + 4, (u32)(Data >> 32));
}

u64 XCnn_accel_raw_Get_input_win(XCnn_accel_raw *InstancePtr) {
    u64 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_INPUT_WIN_DATA);
    Data += (u64)XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_INPUT_WIN_DATA + 4) << 32;
    return Data;
}

u32 XCnn_accel_raw_Get_pred_out(XCnn_accel_raw *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_PRED_OUT_DATA);
    return Data;
}

u32 XCnn_accel_raw_Get_pred_out_vld(XCnn_accel_raw *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_PRED_OUT_CTRL);
    return Data & 0x1;
}

u32 XCnn_accel_raw_Get_logits_out_BaseAddress(XCnn_accel_raw *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_BASE);
}

u32 XCnn_accel_raw_Get_logits_out_HighAddress(XCnn_accel_raw *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_HIGH);
}

u32 XCnn_accel_raw_Get_logits_out_TotalBytes(XCnn_accel_raw *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_HIGH - XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_BASE + 1);
}

u32 XCnn_accel_raw_Get_logits_out_BitWidth(XCnn_accel_raw *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_ACCEL_RAW_CONTROL_WIDTH_LOGITS_OUT;
}

u32 XCnn_accel_raw_Get_logits_out_Depth(XCnn_accel_raw *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCNN_ACCEL_RAW_CONTROL_DEPTH_LOGITS_OUT;
}

u32 XCnn_accel_raw_Write_logits_out_Words(XCnn_accel_raw *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_HIGH - XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCnn_accel_raw_Read_logits_out_Words(XCnn_accel_raw *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_HIGH - XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCnn_accel_raw_Write_logits_out_Bytes(XCnn_accel_raw *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_HIGH - XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCnn_accel_raw_Read_logits_out_Bytes(XCnn_accel_raw *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_HIGH - XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XCNN_ACCEL_RAW_CONTROL_ADDR_LOGITS_OUT_BASE + offset + i);
    }
    return length;
}

void XCnn_accel_raw_InterruptGlobalEnable(XCnn_accel_raw *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_accel_raw_WriteReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_GIE, 1);
}

void XCnn_accel_raw_InterruptGlobalDisable(XCnn_accel_raw *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_accel_raw_WriteReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_GIE, 0);
}

void XCnn_accel_raw_InterruptEnable(XCnn_accel_raw *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_IER);
    XCnn_accel_raw_WriteReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_IER, Register | Mask);
}

void XCnn_accel_raw_InterruptDisable(XCnn_accel_raw *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_IER);
    XCnn_accel_raw_WriteReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_IER, Register & (~Mask));
}

void XCnn_accel_raw_InterruptClear(XCnn_accel_raw *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCnn_accel_raw_WriteReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_ISR, Mask);
}

u32 XCnn_accel_raw_InterruptGetEnabled(XCnn_accel_raw *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_IER);
}

u32 XCnn_accel_raw_InterruptGetStatus(XCnn_accel_raw *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCnn_accel_raw_ReadReg(InstancePtr->Control_BaseAddress, XCNN_ACCEL_RAW_CONTROL_ADDR_ISR);
}

