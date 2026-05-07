// OVPDAFLib.h : main header file for the OVPDAFLib DLL
//

#pragma once

#ifdef OVPD_DLL_EXPORTS
#define PDAF_API extern "C" __declspec(dllexport) 
#else
#define PDAF_API extern "C" __declspec(dllimport) 
#endif

PDAF_API int ovpdc_init_lib(char *param_file_path, char *log_file_path = NULL);
PDAF_API int ovpdc_init_lib_w(wchar_t *param_file_path, wchar_t *log_file_path = NULL);
PDAF_API int ovpdc_get_lib_version(char *lib_version);
PDAF_API int ovpdc_get_max_output_size(int& max_size);
PDAF_API int ovpdc_get_image_size(int& width, int& height);
PDAF_API int ovpdc_cali_pdc(unsigned char *raw, unsigned char *output, int& output_size, int blc = 16);
PDAF_API int ovpdc_verify_PDC_gain(unsigned char *PDC_data, int buf_size, double &ave_gain, double criteria);
