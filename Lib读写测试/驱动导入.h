#pragma once
#include <iostream>
#include <Windows.h>
#include <winternl.h>
#include <tlhelp32.h>
#include <cstdio>
#include <vector>
#include "ImGui/imconfig.h"
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"
#include "ImGui/imgui_internal.h"
#include "ImGui/imstb_rectpack.h"
#include "ImGui/imstb_textedit.h"
#include "ImGui/imstb_truetype.h"
#include <d3d11.h>
#pragma comment(lib,"d3d11.lib")
#include<dwmapi.h>
#pragma comment(lib,"dwmapi.lib")
using namespace std;
#pragma comment(lib,"DrunkenDreamLib.lib")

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
class DrunkenDreamDriver
{
public:
    BOOL 安装驱动(ULONG 验证码);
    BOOL 卸载驱动();
    BOOL 设置进程ID(int ProcessID);
    ULONG64 取模块地址(const char* ModuleName);
    BOOL 保护进程(int ProcessID);
    BOOL 保护文件(const char* FilePath);
    BOOL 修改进程ID(int 原PID, int 改后PID);
    BOOL 还原进程ID();
    BOOL 杀死进程(int ProcessID);
    BOOL 进程降权(int ProcessID);
    BOOL 内存注入(int ProcessID, unsigned char DLL数据[]);
    BOOL 内核注入(ULONG PID, PCWSTR DLLPath);
    BOOL 驱动强删文件(const char* FilePath);
    ULONG64 申请内存(int 申请目标PID, int 申请长度);
    BOOL 释放内存(int 释放目标PID, ULONG64 释放内存地址);
    BOOL 隐藏进程(int ProcessID);
    BOOL 暂停进程(ULONG PID);
    BOOL 恢复进程(ULONG PID);
    BOOL 隐藏驱动模块(const char* FilePath);//未完成待完善 
    void 无畏契约Dump();
    void 反截图1(int 窗口句柄);
    void 反截图2(int 窗口句柄);
    DWORD 取进程ID(const char* processName);
    BOOL 修改窗口标题(LPCWSTR 窗口标题名, LPCWSTR 修改后窗口标题);
    BOOL 窗口隐藏(HWND hwnd);
    BOOL 键盘按下(USHORT keyCode);
    BOOL 键盘弹起(USHORT keyCode);
    BOOL 鼠标左键按下();
    BOOL 鼠标左键弹起();
    BOOL 鼠标右键按下();
    BOOL 鼠标右键弹起();
    BOOL 鼠标滚轮按下();
    BOOL 鼠标滚轮弹起();
    BOOL 鼠标相对移动(LONG dx, LONG dy);
    BOOL 鼠标绝对移动(LONG dx, LONG dy);
    ULONG64 特征码搜索_只读(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
    ULONG64 特征码搜索_可读可写(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
    ULONG64 特征码搜索_可执行(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
    ULONG64 特征码搜索_可读可执行(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);
    ULONG64 特征码搜索_可读可写可执行(ULONG ProcessId, ULONG64 起始搜索地址, const std::vector<BYTE>& vCode);


    //MDL读写
    ULONG64 MDL_读长整数(uint64_t Address);
    DOUBLE MDL_读双浮点(uint64_t Address);
    FLOAT MDL_读单浮点(uint64_t Address);
    int MDL_读整数(uint64_t Address);
    BYTE MDL_读字节(uint64_t Address);
    PBYTE MDL_读字节数组(uint64_t Address, uint64_t MySize);
    BOOL MDL_写长整数(uint64_t Address, ULONG64 WriteValue);
    BOOL MDL_写双浮点(uint64_t Address, DOUBLE WriteValue);
    BOOL MDL_写单浮点(uint64_t Address, FLOAT WriteValue);
    BOOL MDL_写整数(uint64_t Address, int WriteValue);
    BOOL MDL_写字节(uint64_t Address, BYTE WriteValue);
    BOOL MDL_写字节数组(uint64_t Address, unsigned char* WriteValue, int 写入大小);
    //附加读写
    ULONG64 附加_读长整数(uint64_t Address);
    DOUBLE 附加_读双浮点(uint64_t Address);
    FLOAT 附加_读单浮点(uint64_t Address);
    int 附加_读整数(uint64_t Address);
    BYTE 附加_读字节(uint64_t Address);
    PBYTE 附加_读字节数组(uint64_t Address, uint64_t MySize);
    BOOL 附加_写长整数(uint64_t Address, ULONG64 WriteValue);
    BOOL 附加_写双浮点(uint64_t Address, DOUBLE WriteValue);
    BOOL 附加_写单浮点(uint64_t Address, FLOAT WriteValue);
    BOOL 附加_写整数(uint64_t Address, int WriteValue);
    BOOL 附加_写字节(uint64_t Address, BYTE WriteValue);
    BOOL 附加_写字节数组(uint64_t Address, unsigned char* WriteValue, int 写入大小);
    //内核拷贝读写
    ULONG64 内核拷贝_读长整数(uint64_t Address);
    DOUBLE 内核拷贝_读双浮点(uint64_t Address);
    FLOAT 内核拷贝_读单浮点(uint64_t Address);
    int 内核拷贝_读整数(uint64_t Address);
    BYTE 内核拷贝_读字节(uint64_t Address);
    PBYTE 内核拷贝_读字节数组(uint64_t Address, uint64_t MySize);
    BOOL 内核拷贝_写长整数(uint64_t Address, ULONG64 WriteValue);
    BOOL 内核拷贝_写双浮点(uint64_t Address, DOUBLE WriteValue);
    BOOL 内核拷贝_写单浮点(uint64_t Address, FLOAT WriteValue);
    BOOL 内核拷贝_写整数(uint64_t Address, int WriteValue);
    BOOL 内核拷贝_写字节(uint64_t Address, BYTE WriteValue);
    BOOL 内核拷贝_写字节数组(uint64_t Address, unsigned char* WriteValue, int 写入大小);
    //CR3读写
    ULONG64 CR3_读长整数(uint64_t Address);
    DOUBLE CR3_读双浮点(uint64_t Address);
    FLOAT CR3_读单浮点(uint64_t Address);
    int CR3_读整数(uint64_t Address);
    BYTE CR3_读字节(uint64_t Address);
    PBYTE CR3_读字节数组(uint64_t Address, uint64_t MySize);
    BOOL CR3_写长整数(uint64_t Address, ULONG64 WriteValue);
    BOOL CR3_写双浮点(uint64_t Address, DOUBLE WriteValue);
    BOOL CR3_写单浮点(uint64_t Address, FLOAT WriteValue);
    BOOL CR3_写整数(uint64_t Address, int WriteValue);
    BOOL CR3_写字节(uint64_t Address, BYTE WriteValue);
    BOOL CR3_写字节数组(uint64_t Address, unsigned char* WriteValue, int 写入大小);
    BOOL 读物理内存(ULONG64 Address, PVOID& Buffer, SIZE_T Length);
    BOOL 写物理内存(ULONG64 Address, PVOID Buffer, SIZE_T Length);


    //绘制函数
    typedef void(*功能回调)(void);
    //参数1:类名 参数2:标题名 参数3:回调 参数4:字体路径 参数5:字体大小 参数6:垂直同步 参数7:菜单样式 0为黑色,1为白色，2为蓝色，3为典雅
    int 创建绘制窗口(LPCSTR class_name, LPCSTR title_name, 功能回调 Fun, const char* Fontsname, float Fonts_size, bool Synclnterval, int Menustyle);
    void 绘制射线(const float x1, const float y1, const float x2, const float y2, Color color, float thickness);
    void 绘制文本(const float x, const float y, const char* 绘制文本, Color color, bool outline = false, float fontSize = 15.0f);
    void 绘制空心圆(const float x, const float y, float radius, int numSegments, Color color, float thickness);
    void 绘制实心圆(const float x, const float y, float radius, int numSegments, Color color);
    void 绘制矩形(const float 左边, const float 顶边, const float 宽度, const float 高度, Color color, float thickness);
    void 绘制实心矩形(const float 左边, const float 顶边, const float 宽度, const float 高度, Color color);

    void 黑色风格();
    void 经典风格();
    void 白色风格();
    void 典雅风格();
    void 暗紫色风格();

    bool 开始绘制(const char* name, bool* p_open = NULL, int flags = 0);
    void 设置窗口透明度(float alpha);
    bool 选择框(const char* label, bool* v);
    bool 按钮(const char* label);
    void 彩色文本(const 颜色转换& col, const char* fmt, ...);
    void 相同行();
    bool 列表开始(const char* str_id, int columns, int flags = 0, float inner_width = 0.0f);
    bool 列表换行();
    void 列表结束();
    bool 选择列表(const char* label, int* current_item, const char* const items[], int items_count, int popup_max_height_in_items = -1);
    bool 选择列表(const char* label, int* current_item, const char* items_separated_by_zeros, int popup_max_height_in_items = -1);
    void 文本(const char* fmt, ...);
    bool 整数滑动条(const char* label, int* v, int v_min, int v_max, const char* format = NULL, int flags = 0);
    bool 小数滑动条(const char* label, float* v, float v_min, float v_max, const char* format = NULL, int flags = 0);
    bool 单选框(const char* label, int* v, int v_button);
    void 结束绘制();
    //提供的调用函数
    int 求距离(D3D坐标 自身坐标, D3D坐标 对象坐标);
    void 读矩阵(uint64_t 矩阵地址, float(&返回矩阵)[4][4]);
    template<typename 类型>
    类型 读(uint64_t 地址)
    {
        if (地址 == 0) return 0;
        if (is_same<类型, int>::value)
            return MDL_读整数(地址);
        if (is_same<类型, uint64_t>::value)
            return MDL_读长整数(地址);
        if (is_same<类型, double>::value)
            return MDL_读双浮点(地址);
        if (is_same<类型, float>::value)
            return MDL_读单浮点(地址);
        if (is_same<类型, BYTE>::value)
            return MDL_读字节(地址);
    }

    template<typename 类型>
    类型 读(uint64_t 地址, uint64_t 读取长度)
    {
        if (地址 == 0) return 0;
        if (is_same<类型, PBYTE>::value)
            return MDL_读字节数组(地址, 读取长度);
    }

    template<typename 类型>
    bool 写(uint64_t 地址, 类型 写入值)
    {
        if (地址 == 0) return false;
        if constexpr (is_same<类型, int>::value)
            return CR3_写整数(地址, 写入值);
        if constexpr (is_same<类型, uint64_t>::value)
            return CR3_写长整数(地址, 写入值);
        if constexpr (is_same<类型, double>::value)
            return CR3_写双浮点(地址, 写入值);
        if constexpr (is_same<类型, float>::value)
            return CR3_写单浮点(地址, 写入值);
        if constexpr (is_same<类型, BYTE>::value)
            return CR3_写字节(地址, 写入值);
        return FALSE;
    }
    template<typename 类型>
    bool 写(uint64_t 地址, 类型 写入值, int 写入长度)
    {
        if constexpr (is_same<类型, PBYTE>::value)
            return CR3_写字节数组(地址, 写入值, 写入长度);
        return FALSE;
    }
};