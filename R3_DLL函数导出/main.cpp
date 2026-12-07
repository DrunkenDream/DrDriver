#include "驱动导出.h"  //将导出的头文件.h引用即可
DrunkenDreamDriver mmy;  //这里驱动  定义自己的类名，我这里定义的mmy，到时候调用读写就是mmy.读<>之类的
void 回调()
{
    bool dr = TRUE;
    mmy.设置窗口透明度(99);
    mmy.开始绘制(u8"DrunkenDream",NULL,NULL);
    mmy.彩色文本(颜色转换(255, 0, 0, 0), u8"666我爱中国");
    float a = 0;
    mmy.小数滑动条("cs", &a, 0.0f, 100.0f);
    mmy.结束绘制();
}
int main()
{
    //安装驱动(DLL文件)
    //推荐DLL使用的话可以将DLL换成二进制塞到自己源码里，到时候生成到C盘，然后直接安装驱动在C盘
    //或者将DLL与EXE放在同一目录下，打包exe运行时取绝对路径，当前目录然后加载DLL驱动  第一个参数是Key卡密
    bool state = mmy.安装驱动(13196,L"C:\\Users\\31759\\Desktop\\驱动读写\\x64\\Release\\DrunkenDreamDLL.dll");
    //直接调用取进程ID即可
    printf("安装:%d\n", state);
    DWORD PID = mmy.取进程ID("Everything.exe");
    printf("PID:%d\n", PID);
    //设置要读写的的进程ID
    mmy.设置进程ID(PID);
    //这里调用取模块地址
    ULONG64 模块地址 = mmy.取模块地址("Everything.exe");
    printf("模块地址:%llu\n", 模块地址);
    //这里调用读写 比如你想读无符号长整数型(uint64_t)  就是 mmy.读<uint64_t>(地址);
    //默认是调用的MDL读，Cr3写，如果想用别的读写方式，可以自行调用，看目录下功能一览里
    DWORD 返回值 = mmy.内核拷贝_读整数(模块地址);
    printf("模块地址:%d\n", 返回值);

    mmy.创建绘制窗口("Notepad", "更新日志.txt - Notepad", &回调, "C:\\Windows\\Fonts\\MSYH.ttc", 17, 1, 3);
    printf("句柄:%s\n", 返回值);
    getchar();
    //这里是卸载驱动
    mmy.卸载驱动();
    return 0;
    
}
