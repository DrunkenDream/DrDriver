#pragma once
#include <Windows.h>
#include <iostream>
#include <winternl.h>
#include <vector>
#include <type_traits>
using namespace std;
//全局变量
HINSTANCE hInstance;
typedef void(*功能回调)(void);
class Color
{
public:
	Color();
	Color(int _r, int _g, int _b);
	Color(int _r, int _g, int _b, int _a);
	Color(float _r, float _g, float _b) : Color(_r, _g, _b, 1.0f)
	{
	}
	Color(float _r, float _g, float _b, float _a)
		: Color(
			static_cast<int>(_r * 255.0f),
			static_cast<int>(_g * 255.0f),
			static_cast<int>(_b * 255.0f),
			static_cast<int>(_a * 255.0f))
	{
	}
	explicit Color(float* rgb) : Color(rgb[0], rgb[1], rgb[2], 1.0f)
	{
	}
	explicit Color(unsigned long argb)
	{
		_CColor[2] = (unsigned char)((argb & 0x000000FF) >> (0 * 8));
		_CColor[1] = (unsigned char)((argb & 0x0000FF00) >> (1 * 8));
		_CColor[0] = (unsigned char)((argb & 0x00FF0000) >> (2 * 8));
		_CColor[3] = (unsigned char)((argb & 0xFF000000) >> (3 * 8));
	}

	void    SetRawColor(int color32);
	int     GetRawColor() const;
	void    SetColor(int _r, int _g, int _b, int _a = 0);
	void    SetColor(float _r, float _g, float _b, float _a = 0);
	void    GetColor(int& _r, int& _g, int& _b, int& _a) const;

	int r() const
	{
		return _CColor[0];
	}
	int g() const
	{
		return _CColor[1];
	}
	int b() const
	{
		return _CColor[2];
	}
	int a() const
	{
		return _CColor[3];
	}

	unsigned char& operator[](int index)
	{
		return _CColor[index];
	}
	const unsigned char& operator[](int index) const
	{
		return _CColor[index];
	}

	bool operator==(const Color& rhs) const;
	bool operator!=(const Color& rhs) const;
	Color& operator=(const Color& rhs);

	static Color FromHSB(float hue, float saturation, float brightness)
	{
		float h = hue == 1.0f ? 0 : hue * 6.0f;
		float f = h - (int)h;
		float p = brightness * (1.0f - saturation);
		float q = brightness * (1.0f - saturation * f);
		float t = brightness * (1.0f - (saturation * (1.0f - f)));

		if (h < 1)
		{
			return Color(
				(unsigned char)(brightness * 255),
				(unsigned char)(t * 255),
				(unsigned char)(p * 255)
			);
		}
		else if (h < 2)
		{
			return Color(
				(unsigned char)(q * 255),
				(unsigned char)(brightness * 255),
				(unsigned char)(p * 255)
			);
		}
		else if (h < 3)
		{
			return Color(
				(unsigned char)(p * 255),
				(unsigned char)(brightness * 255),
				(unsigned char)(t * 255)
			);
		}
		else if (h < 4)
		{
			return Color(
				(unsigned char)(p * 255),
				(unsigned char)(q * 255),
				(unsigned char)(brightness * 255)
			);
		}
		else if (h < 5)
		{
			return Color(
				(unsigned char)(t * 255),
				(unsigned char)(p * 255),
				(unsigned char)(brightness * 255)
			);
		}
		else
		{
			return Color(
				(unsigned char)(brightness * 255),
				(unsigned char)(p * 255),
				(unsigned char)(q * 255)
			);
		}
	}

	static Color 黑色;
	static Color 白色;
	static Color 红色;
	static Color 绿色;
	static Color 蓝色;
	static Color 橙色;
	static Color 黄色;

private:
	unsigned char _CColor[4];
};
typedef struct D3D坐标
{
	float x;
	float y;
	float z;
};
struct 颜色转换
{
	float                                                     x, y, z, w;
	constexpr 颜色转换() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
	constexpr 颜色转换(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
};
//基础功能
typedef BOOL(*LoadDriver)(ULONG Key);
typedef BOOL(*UnloadDriver)();
typedef DWORD(*GetProcessIdByName)(const char* 进程名);
typedef BOOL(*SetPID)(int 进程ID);
typedef ULONG64(*GetModuleBase)(const char* 模块名);
typedef BOOL(*ProtectProcess)(int 进程ID);
typedef BOOL(*ProtectFile)(const char* 文件路径);
typedef BOOL(*ChangePID)(int 原PID, int 改后PID);
typedef BOOL(*RechangePID)();
typedef BOOL(*KillProcess)(int 进程ID);
typedef BOOL(*LowerProcessAccess)(int 进程ID);
typedef BOOL(*MemoryInject)(int 进程ID, unsigned char DLL数据[]);
typedef BOOL(*DriverDeleteFile)(const char* 文件路径);
typedef ULONG64(*AllocateMemory)(int 申请目标PID, int 申请长度);
typedef BOOL(*FreeMemory)(int 释放目标PID, ULONG64 释放内存地址);
typedef BOOL(*HideProcess)(int 进程ID);
typedef BOOL(*HideDriverModule)(const char* 文件路径);
typedef void(*ValorantDump)();
typedef void(*AntiScreenshot_1)(int 窗口句柄);
typedef void(*AntiScreenshot_2)(int 窗口句柄);
typedef BOOL(*KernelInjct)(ULONG PID, PCWSTR DLLPath);
typedef BOOL(*PauseProcess)(int ProcessID);
typedef BOOL(*ResuseProcess)(int ProcessID);
typedef BOOL(*ChangeTitle)(LPCWSTR 窗口标题名, LPCWSTR 修改后窗口标题);
typedef ULONG64(*SearchSignCode_READONLY)(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
typedef ULONG64(*SearchSignCode_READWRITE)(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
typedef ULONG64(*SearchSignCode_EXECUTE)(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
typedef ULONG64(*SearchSignCode_EXECUTE_READ)(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
typedef ULONG64(*SearchSignCode_EXECUTE_READWRITE)(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
typedef BOOL(*HideWindow)(HWND hwnd);
typedef BOOL(*KeyDown)(USHORT keyCode);
typedef BOOL(*KeyUp)(USHORT keyCode);
typedef BOOL(*MouseLeftButtonDown)();
typedef BOOL(*MouseLeftButtonUp)();
typedef BOOL(*MouseRightButtonDown)();
typedef BOOL(*MouseRightButtonUp)();
typedef BOOL(*MouseMiddleButtonDown)();
typedef BOOL(*MouseMiddleButtonUp)();
typedef BOOL(*MouseMoveRelative)(LONG dx, LONG dy);
typedef BOOL(*MouseMoveAbsolute)(LONG dx, LONG dy);
typedef int(*CreateDrawWindow)(LPCSTR class_name, LPCSTR title_name, 功能回调 Fun, const char* Fontsname, float Fonts_size, bool Synclnterval, int Menustyle);
typedef void(*DrDrawLine)(const float x1, const float y1, const float x2, const float y2, Color color, float thickness);
typedef void(*DrDrawText)(const float x, const float y, const char* 绘制文本, Color color, bool outline, float fontSize);
typedef void(*DrDrawHollowCircle)(const float x, const float y, float radius, int numSegments, Color color, float thickness);
typedef void(*DrDrawCircle)(const float x, const float y, float radius, int numSegments, Color color);
typedef void(*DrDrawRect)(const float 左边, const float 顶边, const float 宽度, const float 高度, Color color, float thickness);
typedef void(*DrDrawSolidRect)(const float 左边, const float 顶边, const float 宽度, const float 高度, Color color);
typedef bool(*Start)(const char* name, bool* p_open, int flags);
typedef void(*SetNextWindowBgAlpha)(float alpha);
typedef bool(*Checkbox)(const char* label, bool* v);
typedef bool(*Button)(const char* label);
typedef void(*TextColored)(const 颜色转换& col, const char* fmt, ...);
typedef void(*SameLine)();
typedef bool(*BeginTable)(const char* str_id, int columns, int flags, float inner_width);
typedef bool(*TableNextColumn)();
typedef void(*EndTable)();
typedef bool(*Combo)(const char* label, int* current_item, const char* items_separated_by_zeros, int popup_max_height_in_items);
typedef void(*Text)(const char* fmt, ...);
typedef bool(*SliderInt)(const char* label, int* v, int v_min, int v_maxconst);
typedef bool(*SliderFloat)(const char* label, float* v, float v_min, float v_max);
typedef bool(*RadioButton)(const char* label, int* v, int v_button);
typedef void(*End)();
typedef void(*DarkStyle)();
typedef void(*ClassicStyle)();
typedef void(*LightStyle)();
typedef void(*ElegantStyle)();
typedef void(*DarkPurpleStyle)();

typedef int(*GetDistance)(D3D坐标 自身坐标, D3D坐标 对象坐标);
typedef void(*ReadMatrix)(uint64_t 矩阵地址, float(&返回矩阵)[4][4]);

//MDL读写
typedef ULONG64(*MDL_ReadLong)(uint64_t 地址);
typedef DOUBLE(*MDL_ReadDouble)(uint64_t 地址);
typedef FLOAT(*MDL_ReadFloat)(uint64_t 地址);
typedef int(*MDL_ReadInt)(uint64_t 地址);
typedef BYTE(*MDL_ReadByte)(uint64_t 地址);
typedef PBYTE(*MDL_ReadByteArray)(uint64_t 地址, uint64_t 读取长度);
typedef BOOL(*MDL_WriteLong)(uint64_t 地址, ULONG64 写入值);
typedef BOOL(*MDL_WriteDouble)(uint64_t 地址, DOUBLE 写入值);
typedef BOOL(*MDL_WriteFloat)(uint64_t 地址, FLOAT 写入值);
typedef BOOL(*MDL_WriteInt)(uint64_t 地址, int 写入值);
typedef BOOL(*MDL_WriteByte)(uint64_t 地址, BYTE 写入值);
typedef BOOL(*MDL_WriteByteArray)(uint64_t 地址, unsigned char* 写入值,int 写入大小);

//附加读写
typedef ULONG64(*附加_ReadLong)(uint64_t 地址);
typedef DOUBLE(*附加_ReadDouble)(uint64_t 地址);
typedef FLOAT(*附加_ReadFloat)(uint64_t 地址);
typedef int(*附加_ReadInt)(uint64_t 地址);
typedef BYTE(*附加_ReadByte)(uint64_t 地址);
typedef PBYTE(*附加_ReadByteArray)(uint64_t 地址, uint64_t 读取长度);
typedef BOOL(*附加_WriteLong)(uint64_t 地址, ULONG64 写入值);
typedef BOOL(*附加_WriteDouble)(uint64_t 地址, DOUBLE 写入值);
typedef BOOL(*附加_WriteFloat)(uint64_t 地址, FLOAT 写入值);
typedef BOOL(*附加_WriteInt)(uint64_t 地址, int 写入值);
typedef BOOL(*附加_WriteByte)(uint64_t 地址, BYTE 写入值);
typedef BOOL(*附加_WriteByteArray)(uint64_t 地址, unsigned char* 写入值,int 写入大小);
//内核拷贝读写
typedef ULONG64(*内核拷贝_ReadLong)(uint64_t 地址);
typedef DOUBLE(*内核拷贝_ReadDouble)(uint64_t 地址);
typedef FLOAT(*内核拷贝_ReadFloat)(uint64_t 地址);
typedef int(*内核拷贝_ReadInt)(uint64_t 地址);
typedef BYTE(*内核拷贝_ReadByte)(uint64_t 地址);
typedef PBYTE(*内核拷贝_ReadByteArray)(uint64_t 地址, uint64_t 读取长度);
typedef BOOL(*内核拷贝_WriteLong)(uint64_t 地址, ULONG64 写入值);
typedef BOOL(*内核拷贝_WriteDouble)(uint64_t 地址, DOUBLE 写入值);
typedef BOOL(*内核拷贝_WriteFloat)(uint64_t 地址, FLOAT 写入值);
typedef BOOL(*内核拷贝_WriteInt)(uint64_t 地址, int 写入值);
typedef BOOL(*内核拷贝_WriteByte)(uint64_t 地址, BYTE 写入值);
typedef BOOL(*内核拷贝_WriteByteArray)(uint64_t 地址, unsigned char* 写入值,int 写入大小);
//CR3读写
typedef ULONG64(*CR3_ReadLong)(uint64_t 地址);
typedef DOUBLE(*CR3_ReadDouble)(uint64_t 地址);
typedef FLOAT(*CR3_ReadFloat)(uint64_t 地址);
typedef int(*CR3_ReadInt)(uint64_t 地址);
typedef BYTE(*CR3_ReadByte)(uint64_t 地址);
typedef PBYTE(*CR3_ReadByteArray)(uint64_t 地址, uint64_t 读取长度);
typedef BOOL(*CR3_WriteLong)(uint64_t 地址, ULONG64 写入值);
typedef BOOL(*CR3_WriteDouble)(uint64_t 地址, DOUBLE 写入值);
typedef BOOL(*CR3_WriteFloat)(uint64_t 地址, FLOAT 写入值);
typedef BOOL(*CR3_WriteInt)(uint64_t 地址, int 写入值);
typedef BOOL(*CR3_WriteByte)(uint64_t 地址, BYTE 写入值);
typedef BOOL(*CR3_WriteByteArray)(uint64_t 地址, unsigned char* 写入值,int 写入大小);
typedef BOOL(*ReadPhyAddress)(ULONG64 Address, PVOID& Buffer, SIZE_T Length);
typedef BOOL(*WritePhyAddress)(ULONG64 Address, PVOID Buffer, SIZE_T Length);
class DrunkenDreamDriver
{
public:
	LoadDriver Load驱动 = NULL;
	UnloadDriver Unload驱动 = NULL;
	GetProcessIdByName 取进程ID = NULL;
	SetPID 设置进程ID = NULL;
	GetModuleBase 取模块地址 = NULL;
	ProtectProcess 保护进程 = NULL;
	ProtectFile 保护文件 = NULL;
	ChangePID 修改进程ID = NULL;
	RechangePID 还原进程ID = NULL;
	KillProcess 结束进程 = NULL;
	LowerProcessAccess 进程降权 = NULL;
	MemoryInject 内存注入 = NULL;
	DriverDeleteFile 删除文件 = NULL;
	AllocateMemory 申请内存 = NULL;
	FreeMemory 释放内存 = NULL;
	HideProcess 隐藏进程 = NULL;
	HideDriverModule 隐藏驱动模块 = NULL;
	ValorantDump 无畏契约DUMP = NULL;
	AntiScreenshot_1 反截图1 = NULL;
	AntiScreenshot_2 反截图2 = NULL;
	KernelInjct 内核注入 = NULL;
	PauseProcess 暂停进程 = NULL;
	ResuseProcess 恢复进程 = NULL;
	ChangeTitle 修改窗口标题 = NULL;
	SearchSignCode_READONLY 特征码搜索_只读 = NULL;
	SearchSignCode_READWRITE 特征码搜索_可读可写 = NULL;
	SearchSignCode_EXECUTE 特征码搜索_可执行 = NULL;
	SearchSignCode_EXECUTE_READ 特征码搜索_可读可执行 = NULL;
	SearchSignCode_EXECUTE_READWRITE 特征码搜索_可读可写可执行 = NULL;
	HideWindow 隐藏窗口 = NULL;
	KeyDown 键盘按下 = NULL;
	KeyUp 键盘弹起 = NULL;
	MouseLeftButtonDown 鼠标左键按下 = NULL;
	MouseLeftButtonUp 鼠标左键弹起 = NULL;
	MouseRightButtonDown 鼠标右键按下 = NULL;
	MouseRightButtonUp 鼠标右键弹起 = NULL;
	MouseMiddleButtonDown 鼠标滚轮按下 = NULL;
	MouseMiddleButtonUp 鼠标滚轮弹起 = NULL;
	MouseMoveRelative 鼠标相对移动 = NULL;
	MouseMoveAbsolute 鼠标绝对移动 = NULL;
	CreateDrawWindow 创建绘制窗口 = NULL;
	DrDrawLine 绘制射线 = NULL;
	DrDrawText 绘制文本 = NULL;
	DrDrawHollowCircle 绘制空心圆 = NULL;
	DrDrawCircle 绘制实心圆 = NULL;
	DrDrawRect 绘制矩形 = NULL;
	DrDrawSolidRect 绘制实心矩形 = NULL;
	Start 开始绘制 = NULL;
	SetNextWindowBgAlpha 设置窗口透明度 = NULL;
	Checkbox 选择框 = NULL;
	Button 按钮 = NULL;
	TextColored 彩色文本 = NULL;
	SameLine 相同行 = NULL;
	BeginTable 列表开始 = NULL;
	TableNextColumn 列表换行 = NULL;
	EndTable 列表结束 = NULL;
	Combo 选择列表 = NULL;
	Text 文本 = NULL;
	SliderInt 整数滑动条 = NULL;
	SliderFloat 小数滑动条 = NULL;
	RadioButton 单选框 = NULL;
	End 结束绘制 = NULL;

	DarkStyle 黑色风格 = NULL;
	ClassicStyle 经典风格 = NULL;
	LightStyle 白色风格 = NULL;
	ElegantStyle 典雅风格 = NULL;
	DarkPurpleStyle 暗紫色风格 = NULL;

	GetDistance 求距离 = NULL;
	ReadMatrix 读取矩阵 = NULL;

	//MDL读写
	MDL_ReadLong MDL_读长整数 = NULL;
	MDL_ReadDouble MDL_读双浮点 = NULL;
	MDL_ReadFloat MDL_读小数 = NULL;
	MDL_ReadInt MDL_读整数 = NULL;
	MDL_ReadByte MDL_读字节 = NULL;
	MDL_ReadByteArray MDL_读字节集 = NULL;
	MDL_WriteLong MDL_写长整数 = NULL;
	MDL_WriteDouble MDL_写双浮点 = NULL;
	MDL_WriteFloat MDL_写小数 = NULL;
	MDL_WriteInt MDL_写整数 = NULL;
	MDL_WriteByte MDL_写字节 = NULL;
	MDL_WriteByteArray MDL_写字节集 = NULL;
	//附加读写


	附加_ReadLong 附加_读长整数 = NULL;
	附加_ReadDouble 附加_读双浮点 = NULL;
	附加_ReadFloat 附加_读小数 = NULL;
	附加_ReadInt 附加_读整数 = NULL;
	附加_ReadByte 附加_读字节 = NULL;
	附加_ReadByteArray 附加_读字节集 = NULL;
	附加_WriteLong 附加_写长整数 = NULL;
	附加_WriteDouble 附加_写双浮点 = NULL;
	附加_WriteFloat 附加_写小数 = NULL;
	附加_WriteInt 附加_写整数 = NULL;
	附加_WriteByte 附加_写字节 = NULL;
	附加_WriteByteArray 附加_写字节集 = NULL;
	//内核拷贝读写

	内核拷贝_ReadLong 内核拷贝_读长整数 = NULL;
	内核拷贝_ReadDouble 内核拷贝_读双浮点 = NULL;
	内核拷贝_ReadFloat 内核拷贝_读小数 = NULL;
	内核拷贝_ReadInt 内核拷贝_读整数 = NULL;
	内核拷贝_ReadByte 内核拷贝_读字节 = NULL;
	内核拷贝_ReadByteArray 内核拷贝_读字节集 = NULL;
	内核拷贝_WriteLong 内核拷贝_写长整数 = NULL;
	内核拷贝_WriteDouble 内核拷贝_写双浮点 = NULL;
	内核拷贝_WriteFloat 内核拷贝_写小数 = NULL;
	内核拷贝_WriteInt 内核拷贝_写整数 = NULL;
	内核拷贝_WriteByte 内核拷贝_写字节 = NULL;
	内核拷贝_WriteByteArray 内核拷贝_写字节集 = NULL;
	//CR3读写

	CR3_ReadLong CR3_读长整数 = NULL;
	CR3_ReadDouble CR3_读双浮点 = NULL;
	CR3_ReadFloat CR3_读小数 = NULL;
	CR3_ReadInt CR3_读整数 = NULL;
	CR3_ReadByte CR3_读字节 = NULL;
	CR3_ReadByteArray CR3_读字节集 = NULL;
	CR3_WriteLong CR3_写长整数 = NULL;
	CR3_WriteDouble CR3_写双浮点 = NULL;
	CR3_WriteFloat CR3_写小数 = NULL;
	CR3_WriteInt CR3_写整数 = NULL;
	CR3_WriteByte CR3_写字节 = NULL;
	CR3_WriteByteArray CR3_写字节集 = NULL;
	ReadPhyAddress 读物理内存 = NULL;
	WritePhyAddress 写物理内存 = NULL;
	BOOL 安装驱动(ULONG Key, LPCWSTR DLL路径)
	{
		hInstance = LoadLibrary(DLL路径);
		if (hInstance == NULL)
			return FALSE;
		Load驱动 = (LoadDriver)GetProcAddress(hInstance, ("LoadDriver"));
		Unload驱动 = (UnloadDriver)GetProcAddress(hInstance, ("UnloadDriver"));
		设置进程ID = (SetPID)GetProcAddress(hInstance, ("SetPID"));
		取模块地址 = (GetModuleBase)GetProcAddress(hInstance, ("GetModuleBase"));
		保护进程 = (ProtectProcess)GetProcAddress(hInstance, ("ProtectProcess"));
		保护文件 = (ProtectFile)GetProcAddress(hInstance, ("ProtectFile"));
		修改进程ID = (ChangePID)GetProcAddress(hInstance, ("ChangePID"));
		还原进程ID = (RechangePID)GetProcAddress(hInstance, ("RechangePID"));
		结束进程 = (KillProcess)GetProcAddress(hInstance, ("KillProcess"));
		进程降权 = (LowerProcessAccess)GetProcAddress(hInstance, ("LowerProcessAccess"));
		内存注入 = (MemoryInject)GetProcAddress(hInstance, ("MemoryInject"));
		删除文件 = (DriverDeleteFile)GetProcAddress(hInstance, ("DriverDeleteFile"));
		申请内存 = (AllocateMemory)GetProcAddress(hInstance, ("AllocateMemory"));
		释放内存 = (FreeMemory)GetProcAddress(hInstance, ("FreeMemory"));
		隐藏进程 = (HideProcess)GetProcAddress(hInstance, ("HideProcess"));
		隐藏驱动模块 = (HideDriverModule)GetProcAddress(hInstance, ("HideDriverModule"));
		无畏契约DUMP = (ValorantDump)GetProcAddress(hInstance, ("ValorantDump"));
		反截图1 = (AntiScreenshot_1)GetProcAddress(hInstance, ("AntiScreenshot_1"));
		反截图2 = (AntiScreenshot_2)GetProcAddress(hInstance, ("AntiScreenshot_2"));
		取进程ID = (GetProcessIdByName)GetProcAddress(hInstance, ("GetProcessIdByName"));
		内核注入 = (KernelInjct)GetProcAddress(hInstance, ("KernelInjct"));
		暂停进程 = (PauseProcess)GetProcAddress(hInstance, ("PauseProcess"));
		恢复进程 = (ResuseProcess)GetProcAddress(hInstance, ("ResuseProcess"));
		修改窗口标题 = (ChangeTitle)GetProcAddress(hInstance, ("ChangeTitle"));
		隐藏窗口 = (HideWindow)GetProcAddress(hInstance, ("WindowHide"));
		键盘按下 = (KeyDown)GetProcAddress(hInstance, ("KeyDown"));
		键盘弹起 = (KeyUp)GetProcAddress(hInstance, ("KeyUp"));
		鼠标左键按下 = (MouseLeftButtonDown)GetProcAddress(hInstance, ("MouseLeftButtonDown"));
		鼠标左键弹起 = (MouseLeftButtonUp)GetProcAddress(hInstance, ("MouseLeftButtonUp"));
		鼠标右键按下 = (MouseRightButtonDown)GetProcAddress(hInstance, ("MouseRightButtonDown"));
		鼠标右键弹起 = (MouseRightButtonUp)GetProcAddress(hInstance, ("MouseRightButtonUp"));
		鼠标滚轮按下 = (MouseMiddleButtonDown)GetProcAddress(hInstance, ("MouseMiddleButtonDown"));
		鼠标滚轮弹起 = (MouseMiddleButtonUp)GetProcAddress(hInstance, ("MouseMiddleButtonUp"));
		鼠标相对移动 = (MouseMoveRelative)GetProcAddress(hInstance, ("MouseMoveRelative"));
		鼠标绝对移动 = (MouseMoveAbsolute)GetProcAddress(hInstance, ("MouseMoveAbsolute"));
		//绘制函数寻址
		创建绘制窗口 = (CreateDrawWindow)GetProcAddress(hInstance, ("CreateDrawWindow"));
		绘制射线 = (DrDrawLine)GetProcAddress(hInstance, ("DrDrawLine"));
		绘制文本 = (DrDrawText)GetProcAddress(hInstance, ("DrDrawText"));
		绘制空心圆 = (DrDrawHollowCircle)GetProcAddress(hInstance, ("DrDrawHollowCircle"));
		绘制实心圆 = (DrDrawCircle)GetProcAddress(hInstance, ("DrDrawCircle"));
		绘制矩形 = (DrDrawRect)GetProcAddress(hInstance, ("DrDrawRect"));
		绘制实心矩形 = (DrDrawSolidRect)GetProcAddress(hInstance, ("DrDrawSolidRect"));
		开始绘制 = (Start)GetProcAddress(hInstance, ("Start"));
		设置窗口透明度 = (SetNextWindowBgAlpha)GetProcAddress(hInstance, ("SetNextWindowBgAlpha"));
		选择框 = (Checkbox)GetProcAddress(hInstance, ("Checkbox"));
		按钮 = (Button)GetProcAddress(hInstance, ("Button"));
		彩色文本 = (TextColored)GetProcAddress(hInstance, ("TextColored"));
		相同行 = (SameLine)GetProcAddress(hInstance, ("SameLine"));
		列表开始 = (BeginTable)GetProcAddress(hInstance, ("BeginTable"));
		列表换行 = (TableNextColumn)GetProcAddress(hInstance, ("TableNextColumn"));
		列表结束 = (EndTable)GetProcAddress(hInstance, ("EndTable"));
		选择列表 = (Combo)GetProcAddress(hInstance, ("Combo"));
		文本 = (Text)GetProcAddress(hInstance, ("Text"));
		整数滑动条 = (SliderInt)GetProcAddress(hInstance, ("SliderInt"));
		小数滑动条 = (SliderFloat)GetProcAddress(hInstance, ("SliderFloat"));
		单选框 = (RadioButton)GetProcAddress(hInstance, ("RadioButton"));
		结束绘制 = (End)GetProcAddress(hInstance, ("End"));

		黑色风格 = (DarkStyle)GetProcAddress(hInstance, ("DarkStyle"));
		经典风格 = (ClassicStyle)GetProcAddress(hInstance, ("ClassicStyle"));
		白色风格 = (LightStyle)GetProcAddress(hInstance, ("LightStyle"));
		典雅风格 = (ElegantStyle)GetProcAddress(hInstance, ("ElegantStyle"));
		暗紫色风格 = (DarkPurpleStyle)GetProcAddress(hInstance, ("DarkPurpleStyle"));


		求距离 = (GetDistance)GetProcAddress(hInstance, ("GetDistance"));
		读取矩阵 = (ReadMatrix)GetProcAddress(hInstance, ("ReadMatrix"));




		//MDL读写寻址
		MDL_读长整数 = (MDL_ReadLong)GetProcAddress(hInstance, ("MDL_ReadLong"));
		MDL_读双浮点 = (MDL_ReadDouble)GetProcAddress(hInstance, ("MDL_ReadDouble"));
		MDL_读小数 = (MDL_ReadFloat)GetProcAddress(hInstance, ("MDL_ReadFloat"));
		MDL_读整数 = (MDL_ReadInt)GetProcAddress(hInstance, ("MDL_ReadInt"));
		MDL_读字节 = (MDL_ReadByte)GetProcAddress(hInstance, ("MDL_ReadByte"));
		MDL_读字节集 = (MDL_ReadByteArray)GetProcAddress(hInstance, ("MDL_ReadByteArray"));
		MDL_写长整数 = (MDL_WriteLong)GetProcAddress(hInstance, ("MDL_WriteLong"));
		MDL_写双浮点 = (MDL_WriteDouble)GetProcAddress(hInstance, ("MDL_WriteDouble"));
		MDL_写小数 = (MDL_WriteFloat)GetProcAddress(hInstance, ("MDL_WriteFloat"));
		MDL_写整数 = (MDL_WriteInt)GetProcAddress(hInstance, ("MDL_WriteInt"));
		MDL_写字节 = (MDL_WriteByte)GetProcAddress(hInstance, ("MDL_WriteByte"));
		MDL_写字节集 = (MDL_WriteByteArray)GetProcAddress(hInstance, ("MDL_WriteByteArray"));
		//附加读写寻址
		附加_读长整数 = (附加_ReadLong)GetProcAddress(hInstance, ("Attach_ReadLong"));
		附加_读双浮点 = (附加_ReadDouble)GetProcAddress(hInstance, ("Attach_ReadDouble"));
		附加_读小数 = (附加_ReadFloat)GetProcAddress(hInstance, ("Attach_ReadFloat"));
		附加_读整数 = (附加_ReadInt)GetProcAddress(hInstance, ("Attach_ReadInt"));
		附加_读字节 = (附加_ReadByte)GetProcAddress(hInstance, ("Attach_ReadByte"));
		附加_读字节集 = (附加_ReadByteArray)GetProcAddress(hInstance, ("Attach_ReadByteArray"));
		附加_写长整数 = (附加_WriteLong)GetProcAddress(hInstance, ("Attach_WriteLong"));
		附加_写双浮点 = (附加_WriteDouble)GetProcAddress(hInstance, ("Attach_WriteDouble"));
		附加_写小数 = (附加_WriteFloat)GetProcAddress(hInstance, ("Attach_WriteFloat"));
		附加_写整数 = (附加_WriteInt)GetProcAddress(hInstance, ("Attach_WriteInt"));
		附加_写字节 = (附加_WriteByte)GetProcAddress(hInstance, ("Attach_WriteByte"));
		附加_写字节集 = (附加_WriteByteArray)GetProcAddress(hInstance, ("Attach_WriteByteArray"));
		//内核拷贝读写寻址
		内核拷贝_读长整数 = (内核拷贝_ReadLong)GetProcAddress(hInstance, ("KernelCopy_ReadLong"));
		内核拷贝_读双浮点 = (内核拷贝_ReadDouble)GetProcAddress(hInstance, ("KernelCopy_ReadDouble"));
		内核拷贝_读小数 = (内核拷贝_ReadFloat)GetProcAddress(hInstance, ("KernelCopy_ReadFloat"));
		内核拷贝_读整数 = (内核拷贝_ReadInt)GetProcAddress(hInstance, ("KernelCopy_ReadInt"));
		内核拷贝_读字节 = (内核拷贝_ReadByte)GetProcAddress(hInstance, ("KernelCopy_ReadByte"));
		内核拷贝_读字节集 = (内核拷贝_ReadByteArray)GetProcAddress(hInstance, ("KernelCopy_ReadByteArray"));
		内核拷贝_写长整数 = (内核拷贝_WriteLong)GetProcAddress(hInstance, ("KernelCopy_WriteLong"));
		内核拷贝_写双浮点 = (内核拷贝_WriteDouble)GetProcAddress(hInstance, ("KernelCopy_WriteDouble"));
		内核拷贝_写小数 = (内核拷贝_WriteFloat)GetProcAddress(hInstance, ("KernelCopy_WriteFloat"));
		内核拷贝_写整数 = (内核拷贝_WriteInt)GetProcAddress(hInstance, ("KernelCopy_WriteInt"));
		内核拷贝_写字节 = (内核拷贝_WriteByte)GetProcAddress(hInstance, ("KernelCopy_WriteByte"));
		内核拷贝_写字节集 = (内核拷贝_WriteByteArray)GetProcAddress(hInstance, ("KernelCopy_WriteByteArray"));
		//CR3读写寻址
		CR3_读长整数 = (CR3_ReadLong)GetProcAddress(hInstance, ("CR3_ReadLong"));
		CR3_读双浮点 = (CR3_ReadDouble)GetProcAddress(hInstance, ("CR3_ReadDouble"));
		CR3_读小数 = (CR3_ReadFloat)GetProcAddress(hInstance, ("CR3_ReadFloat"));
		CR3_读整数 = (CR3_ReadInt)GetProcAddress(hInstance, ("CR3_ReadInt"));
		CR3_读字节 = (CR3_ReadByte)GetProcAddress(hInstance, ("CR3_ReadByte"));
		CR3_读字节集 = (CR3_ReadByteArray)GetProcAddress(hInstance, ("CR3_ReadByteArray"));
		CR3_写长整数 = (CR3_WriteLong)GetProcAddress(hInstance, ("CR3_WriteLong"));
		CR3_写双浮点 = (CR3_WriteDouble)GetProcAddress(hInstance, ("CR3_WriteDouble"));
		CR3_写小数 = (CR3_WriteFloat)GetProcAddress(hInstance, ("CR3_WriteFloat"));
		CR3_写整数 = (CR3_WriteInt)GetProcAddress(hInstance, ("CR3_WriteInt"));
		CR3_写字节 = (CR3_WriteByte)GetProcAddress(hInstance, ("CR3_WriteByte"));
		CR3_写字节集 = (CR3_WriteByteArray)GetProcAddress(hInstance, ("CR3_WriteByteArray"));
		读物理内存 = (ReadPhyAddress)GetProcAddress(hInstance, ("ReadPhyAddress"));
		写物理内存 = (WritePhyAddress)GetProcAddress(hInstance, ("WritePhyAddress"));
		//特征码搜索
		特征码搜索_只读 = (SearchSignCode_READONLY)GetProcAddress(hInstance, ("SearchSignCode_READONLY"));
		特征码搜索_可读可写 = (SearchSignCode_READONLY)GetProcAddress(hInstance, ("SearchSignCode_READWRITE"));
		特征码搜索_可执行 = (SearchSignCode_READONLY)GetProcAddress(hInstance, ("SearchSignCode_EXECUTE"));
		特征码搜索_可读可执行 = (SearchSignCode_READONLY)GetProcAddress(hInstance, ("SearchSignCode_EXECUTE_READ"));
		特征码搜索_可读可写可执行 = (SearchSignCode_READONLY)GetProcAddress(hInstance, ("SearchSignCode_EXECUTE_READWRITE"));

		return Load驱动(Key);
	}
	BOOL 卸载驱动()
	{
		BOOL State = Unload驱动();
		FreeLibrary(hInstance);
		return State;
	}

	template<typename 类型>
	类型 读(uint64_t 地址)
	{
		if (地址 == 0) return 0;
		if (is_same<类型, int>::value)
			return this->MDL_读整数(地址);
		if (is_same<类型, uint64_t>::value)
			return this->MDL_读长整数(地址);
		if (is_same<类型, double>::value)
			return this->MDL_读双浮点(地址);
		if (is_same<类型, float>::value)
			return this->MDL_读小数(地址);
		if (is_same<类型, BYTE>::value)
			return this->MDL_读字节(地址);
	}

	template<typename 类型>
	类型 读(uint64_t 地址, uint64_t 读取长度)
	{
		if (地址 == 0) return 0;
		if (is_same<类型, PBYTE>::value)
			return this->MDL_读字节集(地址, 读取长度);
	}

	template<typename 类型>
	BOOL 写(uint64_t 地址, 类型 写入值)
	{
		if (地址 == 0) return false;
		if constexpr (is_same<类型, int>::value)
			return this->CR3_写整数(地址, 写入值);
		if constexpr (is_same<类型, uint64_t>::value)
			return this->CR3_写长整数(地址, 写入值);
		if constexpr (is_same<类型, double>::value)
			return this->CR3_写双浮点(地址, 写入值);
		if constexpr (is_same<类型, float>::value)
			return this->CR3_写小数(地址, 写入值);
		if constexpr (is_same<类型, BYTE>::value)
			return this->CR3_写字节(地址, 写入值);
		return FALSE;
	}

	template<typename 类型>
	BOOL 写(uint64_t 地址, 类型 写入值, int 写入大小)
	{
		if constexpr (is_same<类型, PBYTE>::value)
			return this->CR3_写字节集(地址, 写入值,写入大小);
		return FALSE;
	}
};