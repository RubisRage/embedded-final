// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
/***************************** Include Files *********************************/
#include "xsnn_accel_fir.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XSnn_accel_fir_CfgInitialize(XSnn_accel_fir *InstancePtr, XSnn_accel_fir_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Control_BaseAddress = ConfigPtr->Control_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XSnn_accel_fir_Start(XSnn_accel_fir *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_AP_CTRL) & 0x80;
    XSnn_accel_fir_WriteReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XSnn_accel_fir_IsDone(XSnn_accel_fir *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XSnn_accel_fir_IsIdle(XSnn_accel_fir *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XSnn_accel_fir_IsReady(XSnn_accel_fir *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XSnn_accel_fir_EnableAutoRestart(XSnn_accel_fir *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_accel_fir_WriteReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_AP_CTRL, 0x80);
}

void XSnn_accel_fir_DisableAutoRestart(XSnn_accel_fir *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_accel_fir_WriteReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_AP_CTRL, 0);
}

void XSnn_accel_fir_Set_input_win(XSnn_accel_fir *InstancePtr, u64 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_accel_fir_WriteReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_INPUT_WIN_DATA, (u32)(Data));
    XSnn_accel_fir_WriteReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_INPUT_WIN_DATA + 4, (u32)(Data >> 32));
}

u64 XSnn_accel_fir_Get_input_win(XSnn_accel_fir *InstancePtr) {
    u64 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_INPUT_WIN_DATA);
    Data += (u64)XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_INPUT_WIN_DATA + 4) << 32;
    return Data;
}

u32 XSnn_accel_fir_Get_pred_out(XSnn_accel_fir *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_PRED_OUT_DATA);
    return Data;
}

u32 XSnn_accel_fir_Get_pred_out_vld(XSnn_accel_fir *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_PRED_OUT_CTRL);
    return Data & 0x1;
}

u32 XSnn_accel_fir_Get_activity_out_BaseAddress(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_BASE);
}

u32 XSnn_accel_fir_Get_activity_out_HighAddress(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_HIGH);
}

u32 XSnn_accel_fir_Get_activity_out_TotalBytes(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_BASE + 1);
}

u32 XSnn_accel_fir_Get_activity_out_BitWidth(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_ACCEL_FIR_CONTROL_WIDTH_ACTIVITY_OUT;
}

u32 XSnn_accel_fir_Get_activity_out_Depth(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_ACCEL_FIR_CONTROL_DEPTH_ACTIVITY_OUT;
}

u32 XSnn_accel_fir_Write_activity_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_accel_fir_Read_activity_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_accel_fir_Write_activity_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_accel_fir_Read_activity_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ACTIVITY_OUT_BASE + offset + i);
    }
    return length;
}

u32 XSnn_accel_fir_Get_logits_out_BaseAddress(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_BASE);
}

u32 XSnn_accel_fir_Get_logits_out_HighAddress(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_HIGH);
}

u32 XSnn_accel_fir_Get_logits_out_TotalBytes(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_BASE + 1);
}

u32 XSnn_accel_fir_Get_logits_out_BitWidth(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_ACCEL_FIR_CONTROL_WIDTH_LOGITS_OUT;
}

u32 XSnn_accel_fir_Get_logits_out_Depth(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_ACCEL_FIR_CONTROL_DEPTH_LOGITS_OUT;
}

u32 XSnn_accel_fir_Write_logits_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_accel_fir_Read_logits_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_accel_fir_Write_logits_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_accel_fir_Read_logits_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_LOGITS_OUT_BASE + offset + i);
    }
    return length;
}

u32 XSnn_accel_fir_Get_enc_out_BaseAddress(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_BASE);
}

u32 XSnn_accel_fir_Get_enc_out_HighAddress(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_HIGH);
}

u32 XSnn_accel_fir_Get_enc_out_TotalBytes(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_BASE + 1);
}

u32 XSnn_accel_fir_Get_enc_out_BitWidth(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_ACCEL_FIR_CONTROL_WIDTH_ENC_OUT;
}

u32 XSnn_accel_fir_Get_enc_out_Depth(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSNN_ACCEL_FIR_CONTROL_DEPTH_ENC_OUT;
}

u32 XSnn_accel_fir_Write_enc_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSnn_accel_fir_Read_enc_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSnn_accel_fir_Write_enc_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSnn_accel_fir_Read_enc_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_HIGH - XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Control_BaseAddress + XSNN_ACCEL_FIR_CONTROL_ADDR_ENC_OUT_BASE + offset + i);
    }
    return length;
}

void XSnn_accel_fir_InterruptGlobalEnable(XSnn_accel_fir *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_accel_fir_WriteReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_GIE, 1);
}

void XSnn_accel_fir_InterruptGlobalDisable(XSnn_accel_fir *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_accel_fir_WriteReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_GIE, 0);
}

void XSnn_accel_fir_InterruptEnable(XSnn_accel_fir *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_IER);
    XSnn_accel_fir_WriteReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_IER, Register | Mask);
}

void XSnn_accel_fir_InterruptDisable(XSnn_accel_fir *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_IER);
    XSnn_accel_fir_WriteReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_IER, Register & (~Mask));
}

void XSnn_accel_fir_InterruptClear(XSnn_accel_fir *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSnn_accel_fir_WriteReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_ISR, Mask);
}

u32 XSnn_accel_fir_InterruptGetEnabled(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_IER);
}

u32 XSnn_accel_fir_InterruptGetStatus(XSnn_accel_fir *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSnn_accel_fir_ReadReg(InstancePtr->Control_BaseAddress, XSNN_ACCEL_FIR_CONTROL_ADDR_ISR);
}

