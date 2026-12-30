#include "xcnn_accel_fir.h"

XCnn_accel_fir_Config XCnn_accel_fir_ConfigTable[] __attribute__ ((section (".drvcfg_sec"))) = {

	{
		"xlnx,cnn-accel-fir-1.0", /* compatible */
		0x43c00000 /* reg */
	},
	 {
		 NULL
	}
};