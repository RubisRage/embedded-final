// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XCNN_ACCEL_IIR_H
#define XCNN_ACCEL_IIR_H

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
#include "xcnn_accel_iir_hw.h"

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
} XCnn_accel_iir_Config;
#endif

typedef struct {
    u64 Control_BaseAddress;
    u32 IsReady;
} XCnn_accel_iir;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XCnn_accel_iir_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XCnn_accel_iir_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XCnn_accel_iir_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XCnn_accel_iir_ReadReg(BaseAddress, RegOffset) \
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
int XCnn_accel_iir_Initialize(XCnn_accel_iir *InstancePtr, UINTPTR BaseAddress);
XCnn_accel_iir_Config* XCnn_accel_iir_LookupConfig(UINTPTR BaseAddress);
#else
int XCnn_accel_iir_Initialize(XCnn_accel_iir *InstancePtr, u16 DeviceId);
XCnn_accel_iir_Config* XCnn_accel_iir_LookupConfig(u16 DeviceId);
#endif
int XCnn_accel_iir_CfgInitialize(XCnn_accel_iir *InstancePtr, XCnn_accel_iir_Config *ConfigPtr);
#else
int XCnn_accel_iir_Initialize(XCnn_accel_iir *InstancePtr, const char* InstanceName);
int XCnn_accel_iir_Release(XCnn_accel_iir *InstancePtr);
#endif

void XCnn_accel_iir_Start(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_IsDone(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_IsIdle(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_IsReady(XCnn_accel_iir *InstancePtr);
void XCnn_accel_iir_EnableAutoRestart(XCnn_accel_iir *InstancePtr);
void XCnn_accel_iir_DisableAutoRestart(XCnn_accel_iir *InstancePtr);

void XCnn_accel_iir_Set_input_win(XCnn_accel_iir *InstancePtr, u64 Data);
u64 XCnn_accel_iir_Get_input_win(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_Get_pred_out(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_Get_pred_out_vld(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_Get_logits_out_BaseAddress(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_Get_logits_out_HighAddress(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_Get_logits_out_TotalBytes(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_Get_logits_out_BitWidth(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_Get_logits_out_Depth(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_Write_logits_out_Words(XCnn_accel_iir *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_accel_iir_Read_logits_out_Words(XCnn_accel_iir *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_accel_iir_Write_logits_out_Bytes(XCnn_accel_iir *InstancePtr, int offset, char *data, int length);
u32 XCnn_accel_iir_Read_logits_out_Bytes(XCnn_accel_iir *InstancePtr, int offset, char *data, int length);

void XCnn_accel_iir_InterruptGlobalEnable(XCnn_accel_iir *InstancePtr);
void XCnn_accel_iir_InterruptGlobalDisable(XCnn_accel_iir *InstancePtr);
void XCnn_accel_iir_InterruptEnable(XCnn_accel_iir *InstancePtr, u32 Mask);
void XCnn_accel_iir_InterruptDisable(XCnn_accel_iir *InstancePtr, u32 Mask);
void XCnn_accel_iir_InterruptClear(XCnn_accel_iir *InstancePtr, u32 Mask);
u32 XCnn_accel_iir_InterruptGetEnabled(XCnn_accel_iir *InstancePtr);
u32 XCnn_accel_iir_InterruptGetStatus(XCnn_accel_iir *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
