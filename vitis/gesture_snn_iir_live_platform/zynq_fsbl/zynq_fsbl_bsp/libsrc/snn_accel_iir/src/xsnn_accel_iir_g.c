#include "xsnn_accel_iir.h"

XSnn_accel_iir_Config XSnn_accel_iir_ConfigTable[] __attribute__ ((section (".drvcfg_sec"))) = {

	{
		"xlnx,snn-accel-iir-1.0", /* compatible */
		0x43c00000 /* reg */
	},
	 {
		 NULL
	}
};