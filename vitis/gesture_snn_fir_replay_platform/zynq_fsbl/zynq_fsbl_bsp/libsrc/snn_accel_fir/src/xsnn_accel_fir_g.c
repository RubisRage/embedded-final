#include "xsnn_accel_fir.h"

XSnn_accel_fir_Config XSnn_accel_fir_ConfigTable[] __attribute__ ((section (".drvcfg_sec"))) = {

	{
		"xlnx,snn-accel-fir-1.0", /* compatible */
		0x43c00000 /* reg */
	},
	 {
		 NULL
	}
};