// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XSNN_ACCEL_FIR_H
#define XSNN_ACCEL_FIR_H

#ifdef __cplusplus
extern "C" {
#endif

/***************************** Include Files *********************************/
#ifndef __linux__
#include "xil_types.h"
#include "xil_assert.h"
#include "xstatus.h"
#include "xil_io.h"
#else
#include <stdint.h>
#include <assert.h>
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stddef.h>
#endif
#include "xsnn_accel_fir_hw.h"

/**************************** Type Definitions ******************************/
#ifdef __linux__
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#else
typedef struct {
#ifdef SDT
    char *Name;
#else
    u16 DeviceId;
#endif
    u64 Control_BaseAddress;
} XSnn_accel_fir_Config;
#endif

typedef struct {
    u64 Control_BaseAddress;
    u32 IsReady;
} XSnn_accel_fir;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XSnn_accel_fir_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XSnn_accel_fir_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XSnn_accel_fir_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XSnn_accel_fir_ReadReg(BaseAddress, RegOffset) \
    *(volatile u32*)((BaseAddress) + (RegOffset))

#define Xil_AssertVoid(expr)    assert(expr)
#define Xil_AssertNonvoid(expr) assert(expr)

#define XST_SUCCESS             0
#define XST_DEVICE_NOT_FOUND    2
#define XST_OPEN_DEVICE_FAILED  3
#define XIL_COMPONENT_IS_READY  1
#endif

/************************** Function Prototypes *****************************/
#ifndef __linux__
#ifdef SDT
int XSnn_accel_fir_Initialize(XSnn_accel_fir *InstancePtr, UINTPTR BaseAddress);
XSnn_accel_fir_Config* XSnn_accel_fir_LookupConfig(UINTPTR BaseAddress);
#else
int XSnn_accel_fir_Initialize(XSnn_accel_fir *InstancePtr, u16 DeviceId);
XSnn_accel_fir_Config* XSnn_accel_fir_LookupConfig(u16 DeviceId);
#endif
int XSnn_accel_fir_CfgInitialize(XSnn_accel_fir *InstancePtr, XSnn_accel_fir_Config *ConfigPtr);
#else
int XSnn_accel_fir_Initialize(XSnn_accel_fir *InstancePtr, const char* InstanceName);
int XSnn_accel_fir_Release(XSnn_accel_fir *InstancePtr);
#endif

void XSnn_accel_fir_Start(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_IsDone(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_IsIdle(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_IsReady(XSnn_accel_fir *InstancePtr);
void XSnn_accel_fir_EnableAutoRestart(XSnn_accel_fir *InstancePtr);
void XSnn_accel_fir_DisableAutoRestart(XSnn_accel_fir *InstancePtr);

void XSnn_accel_fir_Set_input_win(XSnn_accel_fir *InstancePtr, u64 Data);
u64 XSnn_accel_fir_Get_input_win(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_pred_out(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_pred_out_vld(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_activity_out_BaseAddress(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_activity_out_HighAddress(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_activity_out_TotalBytes(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_activity_out_BitWidth(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_activity_out_Depth(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Write_activity_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_accel_fir_Read_activity_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_accel_fir_Write_activity_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length);
u32 XSnn_accel_fir_Read_activity_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length);
u32 XSnn_accel_fir_Get_logits_out_BaseAddress(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_logits_out_HighAddress(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_logits_out_TotalBytes(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_logits_out_BitWidth(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_logits_out_Depth(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Write_logits_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_accel_fir_Read_logits_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_accel_fir_Write_logits_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length);
u32 XSnn_accel_fir_Read_logits_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length);
u32 XSnn_accel_fir_Get_enc_out_BaseAddress(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_enc_out_HighAddress(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_enc_out_TotalBytes(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_enc_out_BitWidth(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Get_enc_out_Depth(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_Write_enc_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_accel_fir_Read_enc_out_Words(XSnn_accel_fir *InstancePtr, int offset, word_type *data, int length);
u32 XSnn_accel_fir_Write_enc_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length);
u32 XSnn_accel_fir_Read_enc_out_Bytes(XSnn_accel_fir *InstancePtr, int offset, char *data, int length);

void XSnn_accel_fir_InterruptGlobalEnable(XSnn_accel_fir *InstancePtr);
void XSnn_accel_fir_InterruptGlobalDisable(XSnn_accel_fir *InstancePtr);
void XSnn_accel_fir_InterruptEnable(XSnn_accel_fir *InstancePtr, u32 Mask);
void XSnn_accel_fir_InterruptDisable(XSnn_accel_fir *InstancePtr, u32 Mask);
void XSnn_accel_fir_InterruptClear(XSnn_accel_fir *InstancePtr, u32 Mask);
u32 XSnn_accel_fir_InterruptGetEnabled(XSnn_accel_fir *InstancePtr);
u32 XSnn_accel_fir_InterruptGetStatus(XSnn_accel_fir *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
