#include "驱动导入.h"  //导入头文件
#pragma comment(lib,"DrunkenDreamLib.lib") //第二个是填写lib文件的路径
DrunkenDreamDriver mydr;  //这里定义驱动的类名为mydr
void 回调()
{

    bool dr = TRUE;
    mydr.设置窗口透明度(0);
    mydr.开始绘制(u8"DrunkenDream");
    mydr.彩色文本(颜色转换(255,0,0,0),u8"666我爱中国");
    float a = 0;
    mydr.小数滑动条("cs", &a, 0.0f, 100.0f);
    mydr.结束绘制();

}
int main()
{
    bool state = mydr.安装驱动(19950); //安装驱动
    /*
    printf("%d\n", state);
    DWORD PID = mydr.取进程ID("Everything.exe");//取进程ID
    mydr.设置进程ID(PID);//设置要读写的进程ID
    ULONG64 模块地址 = mydr.取模块地址("Everything.exe");//取模块地址直接传模块名即可
    //这里调用读写 比如你想读无符号长整数型(uint64_t)  就是 mmy.读<uint64_t>(地址);
    //默认是调用的MDL读，Cr3写，如果想用别的读写方式，可以自行调用，看目录下功能一览里
    int 句柄 = mydr.内核拷贝_读整数(模块地址);
    //这里调用了一下修改窗口标题  
    printf("PID:%d\n", PID);
    printf("模块地址:%llu\n", 模块地址);
    printf("模块句柄:%d\n", 句柄);
    printf("模块地址:%llu\n", 模块地址);
    mydr.鼠标相对移动(100, 100);
    //这里调用读写 比如你想读无符号长整数型(uint64_t)  就是 mmy.读<uint64_t>(地址);
    //默认是调用的MDL读，Cr3写，如果想用别的读写方式，可以自行调用，看目录下功能一览里
    PBYTE 返回值 = mydr.读<PBYTE>(模块地址, 8);
    */
    ///printf("句柄:%s\n", 返回值);
    mydr.创建绘制窗口("Notepad", "output_array.c - Notepad", &回调, "C:\\Windows\\Fonts\\MSYH.ttc", 17, 1, 2);
    getchar();
    //mydr.写<PBYTE>(模块地址 + 9, 返回值);
    getchar();
    return 0;
}