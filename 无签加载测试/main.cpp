#include "无签导入.h"
#pragma comment(lib,"DrunkenDream.lib")
DrunkenDream Drv;
int main()
{
	bool a = Drv.驱动模式开(588);
	printf("内核加载完毕，当前处于可加载驱动状态，再按回车关闭 a is%d\n",a);
	//中间安装驱动
	system("pause");
	a= Drv.驱动模式关();
	printf("内核关闭 a is%d\n",a);
	system("pause");
	return 0;
}