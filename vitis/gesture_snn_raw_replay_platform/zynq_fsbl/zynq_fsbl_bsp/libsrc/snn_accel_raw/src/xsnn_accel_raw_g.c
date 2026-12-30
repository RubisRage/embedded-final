#include "xsnn_accel_raw.h"

XSnn_accel_raw_Config XSnn_accel_raw_ConfigTable[] __attribute__ ((section (".drvcfg_sec"))) = {

	{
		"xlnx,snn-accel-raw-1.0", /* compatible */
		0x43c00000 /* reg */
	},
	 {
		 NULL
	}
};