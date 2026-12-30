// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2026.1 (64-bit)
// Tool Version Limit: 2026.06
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2026 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef __linux__

#include "xstatus.h"
#ifdef SDT
#include "xparameters.h"
#endif
#include "xsnn_accel_fir.h"

extern XSnn_accel_fir_Config XSnn_accel_fir_ConfigTable[];

#ifdef SDT
XSnn_accel_fir_Config *XSnn_accel_fir_LookupConfig(UINTPTR BaseAddress) {
	XSnn_accel_fir_Config *ConfigPtr = NULL;

	int Index;

	for (Index = (u32)0x0; XSnn_accel_fir_ConfigTable[Index].Name != NULL; Index++) {
		if (!BaseAddress || XSnn_accel_fir_ConfigTable[Index].Control_BaseAddress == BaseAddress) {
			ConfigPtr = &XSnn_accel_fir_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XSnn_accel_fir_Initialize(XSnn_accel_fir *InstancePtr, UINTPTR BaseAddress) {
	XSnn_accel_fir_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XSnn_accel_fir_LookupConfig(BaseAddress);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XSnn_accel_fir_CfgInitialize(InstancePtr, ConfigPtr);
}
#else
XSnn_accel_fir_Config *XSnn_accel_fir_LookupConfig(u16 DeviceId) {
	XSnn_accel_fir_Config *ConfigPtr = NULL;

	int Index;

	for (Index = 0; Index < XPAR_XSNN_ACCEL_FIR_NUM_INSTANCES; Index++) {
		if (XSnn_accel_fir_ConfigTable[Index].DeviceId == DeviceId) {
			ConfigPtr = &XSnn_accel_fir_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XSnn_accel_fir_Initialize(XSnn_accel_fir *InstancePtr, u16 DeviceId) {
	XSnn_accel_fir_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XSnn_accel_fir_LookupConfig(DeviceId);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XSnn_accel_fir_CfgInitialize(InstancePtr, ConfigPtr);
}
#endif

#endif

