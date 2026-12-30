#include "xcnn_accel_raw.h"

XCnn_accel_raw_Config XCnn_accel_raw_ConfigTable[] __attribute__ ((section (".drvcfg_sec"))) = {

	{
		"xlnx,cnn-accel-raw-1.0", /* compatible */
		0x43c00000 /* reg */
	},
	 {
		 NULL
	}
};