// 下列 ifdef 块是创建使从 DLL 导出更简单的
// 宏的标准方法。此 DLL 中的所有文件都是用命令行上定义的 LCE_COLLIMATORTEST_EXPORTS
// 符号编译的。在使用此 DLL 的
// 任何其他项目上不应定义此符号。这样，源文件中包含此文件的任何其他项目都会将
// LCE_COLLIMATORTEST_API 函数视为是从 DLL 导入的，而此 DLL 则将用此宏定义的
// 符号视为是被导出的。
#ifdef LCE_COLLIMATORTEST_EXPORTS
#define LCE_COLLIMATORTEST_API __declspec(dllexport)
#else
#define LCE_COLLIMATORTEST_API __declspec(dllimport)
#endif

#include<vector>
using namespace std;
typedef unsigned char       BYTE;

struct CollimatorParameter
{
	int ImgWidth;       //图像宽
	int ImgHeight;		//图像高
	int ROI_CenterX;	//参考框中心X坐标，若为50，则对应50%，即参考框中心X在整张图像中位置的比例
	int ROI_CenterY;	//参考框中心Y坐标，若为50，则对应50%，即参考框中心Y在整张图像中位置的比例
	int RoiWidth;		//参考框宽
	int RoiHeight;		//参考框高
};

//Rangle           宝马图旋转角度
//BmwAreaRatio     宝马图面积均匀性
//UniformityValue  宝马图亮度均匀性

//返回值
//-1   传入数据异常
//-2   Roi定位失败
//-3   Roi尺寸过小

extern "C"
{
	LCE_COLLIMATORTEST_API int  BmwAngleTest(BYTE*RgbData,CollimatorParameter ColliatorPara,vector<double> &Rangle,vector<double>&CurvValue,float &BmwAreaRatio);
	LCE_COLLIMATORTEST_API int BmwUniformityTest(BYTE*RgbData,CollimatorParameter ColliatorPara,float &UniformityValue);
}