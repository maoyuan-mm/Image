#include<opencv2/opencv.hpp>
//#include <highgui.h>

#include <vector>
//#include "LCE_CollimatorTest.h"
#include"OVQPDCompensationLib.h"
#include"OVPDCLib.h"
#include <windows.h>
#include <fstream>
#include <iomanip>
#include <string>
#include <filesystem>
using namespace cv;
using namespace std;


#define MAX_PATH          260


//std::string GetExePath()
//{
//	char path[MAX_PATH] = { 0 };
//	GetModuleFileNameA(NULL, path, MAX_PATH);
//	return std::string(path);
//}

//std::string GetExeDir()
//{
//	std::string exePath = GetExePath();
//	size_t pos = exePath.find_last_of("\\/");
//	if (pos != std::string::npos)
//		return exePath.substr(0, pos);
//	return exePath;
//}

// 获取当前 exe 所在目录，返回 char*
char* GetExeDirChar()
{
	static char szDir[MAX_PATH] = { 0 };  // static 保证内存有效
	char szPath[MAX_PATH] = { 0 };

	// 获取 exe 完整路径
	GetModuleFileNameA(NULL, szPath, MAX_PATH);

	// 去掉文件名，只保留目录
	char* pLastSlash = strrchr(szPath, '\\');
	if (pLastSlash != NULL)
	{
		*pLastSlash = '\0';
		strcpy(szDir, szPath);
	}
	return szDir;
}

bool bSaveRawFile(const char* filename, const void* pBuffer, uint32_t width, uint32_t height, uint32_t type)
{
	//参数合法性检查
	if (!filename || !pBuffer || width == 0 || height == 0 || type == 0)
	{
		return false;
	}

	// 计算数据总长度
	size_t dataSize = (size_t)width * height * type;

	// 以二进制方式打开文件（必须用 binary！否则会破坏图像数据）
	std::ofstream file(filename, std::ios::binary | std::ios::trunc);
	if (!file.is_open())
	{
		return false;
	}

	// 写入数据
	file.write(static_cast<const char*>(pBuffer), dataSize);

	// 检查是否写入成功
	bool bResult = file.good();

	//关闭文件（离开作用域自动关闭）
	return bResult;
}

void convert_raw10_to_raw8_simplest(unsigned short* raw10_data, unsigned char* raw8_data, uint32_t size)
{
	// 仅加2行关键校验（防止崩溃）
	if (!raw10_data || !raw8_data || size == 0) return;

	// 把int换成uint32_t防止溢出
	for (uint32_t i = 0; i < size; i++) {
		unsigned short p10_value = raw10_data[i] & 0x03FF;
		raw8_data[i] = static_cast<unsigned char>(p10_value >> 2);
	}
}


void saveToIniFile(unsigned char* data)
{
	std::string content;
	char sfilename[2560];
	char* strPath = GetExeDirChar();
	sprintf(sfilename, "%s\\DATA\\QPD_Data.ini", strPath);
	
	std::ofstream MyFile(sfilename, std::ios::out | std::ios::trunc);

	if (!MyFile.is_open())
	{
		// 文件打开失败处理
		return;
	}

	char section[256] = { 0 };  
	for (int i = 0; i < 3568; i++)
	{
		std::sprintf(section, "0x%04x,0x%02x\n", i, data[i]);
		content += section;
	}

	MyFile.write(content.c_str(), content.size());

	MyFile.close();
}


int main()
{
	
	//获取 exe 完整路径
	//std::string exePath = GetExePath();
	//std::cout << "EXE完整路径：" << exePath << std::endl;
	char* strPath = GetExeDirChar();

	char sfilename[2560];
	char sfilename1[2560];
	char sfilename2[2560];
	char sfilename3[2560];
	sprintf(sfilename, "%s\\Picture\\QPDVerityfishFOV.raw", strPath);

	int width = 8192;
	int height = 6144;
	uint16_t* Rawdata = NULL;
	Rawdata = (uint16_t*)malloc(width * height * 2);
	memset(Rawdata, 0, sizeof(uint16_t) * width * height);
	FILE* fp = NULL;
	fp = fopen(sfilename, "rb");
	if (fp == NULL)
	{
		return -1;
	}
	fread(Rawdata, 1, height * width * 2, fp);
	fclose(fp);

	sprintf(sfilename1, "%s\\OV50X_QPDC_configure_V32.txt", strPath);
	
	unsigned short* raw_frame[2];
	int version = ovqpd_get_version();
	printf_s("ovqpd library version: %d", version);
	int ret = 0;

	QPD_PARA para;
	para.w = 8192;
	para.h = 6144;			// image size
	//para.pattern = 3;
	para.sensor_type = 1; //OV50X
	strcpy(para.param_file_path, sfilename1);
	// init library
	ret = ovqpd_init(&para);
	if (ret != 0)
	{
		return -1;
	}

	int length = 0;
	int blc = 64; // by setting  
	double max_gain = 0;
	double criteria = 1.5;
	int pattern = 1;
	
	// alloc memory
	int size = para.w * para.h;
	for (int i = 0; i < 2; i++)
	{
		raw_frame[i] = new unsigned short[size];
		memset(raw_frame[i], 0, size * sizeof(unsigned short));
	}
	memcpy(raw_frame[0], Rawdata,size*sizeof(unsigned short));

	unsigned char data[4096];

	int dark_tol = 120;			// by dark intensity
	ret = ovqpd_compensation_fov(raw_frame[0], raw_frame[1], dark_tol);
	if (ret != 0)
	{
		// release memory
		for (int i = 0; i < 2; i++)
		{
			delete[] raw_frame[i];
		}
		return -1;
	}

	sprintf(sfilename3, "%s\\Picture\\QPDVeri.raw", strPath);
	bSaveRawFile(sfilename3, raw_frame[1], width, height, 2);

	// QPD calibration
	ret = ovqpd_compensation_calibration_raw10(raw_frame[1], data, length, blc, max_gain, criteria, pattern);
	
	if (ret == 0)
	{
		// save data
		//saveToIniFile(data); // 校准通过
	}
	else
	{
		// release memory
		for (int i = 0; i < 2; i++)
		{
			delete[] raw_frame[i];
		}
		return -1;
	}

	// release memory
	for (int i = 0; i < 2; i++)
	{
		delete[] raw_frame[i];
	}
	// release library
	ovqpd_release();

	//waitKey(0);
	return ret;


}