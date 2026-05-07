// OV4CellLib.h : main header file for the OV4CellLib DLL
//

#pragma once

#ifdef OVQPD_DLL_EXPORTS
#define OVQPD_API extern "C" __declspec(dllexport)
#else
#define OVQPD_API extern "C" __declspec(dllimport)
#endif

struct QPD_PARA
{
	int w, h;
	int enable_dpc;
	int enable_otp_dpc;
	int *otp_dpc_data;
	int otp_dpc_data_length;
	int sensor_gain;
	int sensor_type;
	int pattern;
	char param_file_path[4096];

	QPD_PARA()
	{
		w = 9248;
		h = 6944;
		enable_dpc = 0;
		enable_otp_dpc = 0;
		otp_dpc_data = NULL;
		otp_dpc_data_length = 0;
		sensor_gain = 16;
		sensor_type = 0;
		pattern = 0;
		param_file_path[0] = 0;
	}
};

OVQPD_API int ovqpd_get_version();
OVQPD_API int ovqpd_init(QPD_PARA *para);
OVQPD_API int ovqpd_compensation_fov(unsigned short *src_raw, unsigned short *dst_raw, int dark_tol = 120);
OVQPD_API int ovqpd_compensation_calibration_raw10(unsigned short *raw, unsigned char *eeprom_buf, int &size, int blc, double &max_gain, double criteria = 3.0, int pattern = 1);
OVQPD_API int ovqpd_compensation_verification_raw10(unsigned short *raw, unsigned char *eeprom_buf, int size, int blc, double &max_gain, double criteria = 1.5, int pattern = 1);
OVQPD_API int ovqpd_transform_bayer_raw10(unsigned  short *raw_in, unsigned short *raw_out, unsigned char *eeprom_buf, int pattern = 1);
OVQPD_API int ovqpd_filter_HSPD_raw10(unsigned  short *raw_in, unsigned short *raw_out, int blc = 64);
OVQPD_API int ovqpd_full2binning_raw10(unsigned short *src_raw, unsigned short *image_raw, int &image_w, int &image_h, unsigned short *pd_raw, int &pd_w, int &pd_h, int pd_mode);
OVQPD_API int ovqpd_full2bayer_raw10(unsigned short *src_raw, unsigned short *image_raw, int &image_w, int &image_h, unsigned short *pd_raw_lr, unsigned short *pd_raw_ud, int &pd_w, int &pd_h);
OVQPD_API void ovqpd_release();
