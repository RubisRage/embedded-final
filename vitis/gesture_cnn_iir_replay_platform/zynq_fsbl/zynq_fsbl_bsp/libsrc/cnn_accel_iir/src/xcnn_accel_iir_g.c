#include "xcnn_accel_iir.h"

XCnn_accel_iir_Config XCnn_accel_iir_ConfigTable[] __attribute__ ((section (".drvcfg_sec"))) = {

	{
		"xlnx,cnn-accel-iir-1.0", /* compatible */
		0x43c00000 /* reg */
	},
	 {
		 NULL
	}
};