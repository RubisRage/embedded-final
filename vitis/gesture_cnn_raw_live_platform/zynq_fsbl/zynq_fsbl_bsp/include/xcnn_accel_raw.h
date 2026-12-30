// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XCNN_ACCEL_RAW_H
#define XCNN_ACCEL_RAW_H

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
#include "xcnn_accel_raw_hw.h"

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
} XCnn_accel_raw_Config;
#endif

typedef struct {
    u64 Control_BaseAddress;
    u32 IsReady;
} XCnn_accel_raw;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XCnn_accel_raw_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XCnn_accel_raw_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XCnn_accel_raw_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XCnn_accel_raw_ReadReg(BaseAddress, RegOffset) \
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
int XCnn_accel_raw_Initialize(XCnn_accel_raw *InstancePtr, UINTPTR BaseAddress);
XCnn_accel_raw_Config* XCnn_accel_raw_LookupConfig(UINTPTR BaseAddress);
#else
int XCnn_accel_raw_Initialize(XCnn_accel_raw *InstancePtr, u16 DeviceId);
XCnn_accel_raw_Config* XCnn_accel_raw_LookupConfig(u16 DeviceId);
#endif
int XCnn_accel_raw_CfgInitialize(XCnn_accel_raw *InstancePtr, XCnn_accel_raw_Config *ConfigPtr);
#else
int XCnn_accel_raw_Initialize(XCnn_accel_raw *InstancePtr, const char* InstanceName);
int XCnn_accel_raw_Release(XCnn_accel_raw *InstancePtr);
#endif

void XCnn_accel_raw_Start(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_IsDone(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_IsIdle(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_IsReady(XCnn_accel_raw *InstancePtr);
void XCnn_accel_raw_EnableAutoRestart(XCnn_accel_raw *InstancePtr);
void XCnn_accel_raw_DisableAutoRestart(XCnn_accel_raw *InstancePtr);

void XCnn_accel_raw_Set_input_win(XCnn_accel_raw *InstancePtr, u64 Data);
u64 XCnn_accel_raw_Get_input_win(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_Get_pred_out(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_Get_pred_out_vld(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_Get_logits_out_BaseAddress(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_Get_logits_out_HighAddress(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_Get_logits_out_TotalBytes(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_Get_logits_out_BitWidth(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_Get_logits_out_Depth(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_Write_logits_out_Words(XCnn_accel_raw *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_accel_raw_Read_logits_out_Words(XCnn_accel_raw *InstancePtr, int offset, word_type *data, int length);
u32 XCnn_accel_raw_Write_logits_out_Bytes(XCnn_accel_raw *InstancePtr, int offset, char *data, int length);
u32 XCnn_accel_raw_Read_logits_out_Bytes(XCnn_accel_raw *InstancePtr, int offset, char *data, int length);

void XCnn_accel_raw_InterruptGlobalEnable(XCnn_accel_raw *InstancePtr);
void XCnn_accel_raw_InterruptGlobalDisable(XCnn_accel_raw *InstancePtr);
void XCnn_accel_raw_InterruptEnable(XCnn_accel_raw *InstancePtr, u32 Mask);
void XCnn_accel_raw_InterruptDisable(XCnn_accel_raw *InstancePtr, u32 Mask);
void XCnn_accel_raw_InterruptClear(XCnn_accel_raw *InstancePtr, u32 Mask);
u32 XCnn_accel_raw_InterruptGetEnabled(XCnn_accel_raw *InstancePtr);
u32 XCnn_accel_raw_InterruptGetStatus(XCnn_accel_raw *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
