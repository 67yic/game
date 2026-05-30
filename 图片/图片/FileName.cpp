#include<iostream>
#include<stdio.h>
#include<easyx.h>
//image对象
//loadimage()将图像存入image对象 (  ,  ,0,0//不拉伸对象,true)//调整image对象的大小
//putimage()加载图片
int main() {
	initgraph(800, 600);
	IMAGE img;
	loadimage(&img, "./玛琪玛.png");
	putimage(0, 0, &img);
	getchar();
	closegraph();

	return 0;
}