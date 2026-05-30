#include<stdio.h>
#include<iostream>
#include<easyx.h>
#include<conio.h>
using namespace std;

#define pi 3.14
struct ball {

	int x;
	int y;
	int vx;
	int vy;
	COLORREF color;
};
//批量绘图
//BeginBatchDraw() 开始
// ...
// FlushBatchDrew()中间先输出一部分
//EndBatchDraw()结束
int main() {
	initgraph(800, 600);
	setorigin(400, 300);
	setaspectratio(1, -1);
	setbkcolor(WHITE);
	setlinecolor(BLACK);
	cleardevice();
	ball a[100];
	int n, m,v;
	int r = 10;
	for (int i = 0; i < 100; i++) {
		m = -400 + r;
		n = 400 - r;
        a[i].x = rand() % (n - m + 1) + m;
		m = -300 + r;
		n = 300 - r;
		a[i].y = rand() % (n - m + 1) + m;
		m = 3;
		n = 8;
		v = rand() % (n - m + 1) + m;
		double theta;
		theta = rand() % 360;
		a[i].vx = v * cos(theta * pi / 180);
		a[i].vy=v* sin(theta * pi / 180);
		a[i].color = HSVtoRGB((float)(rand() % 360), 0.8f, 0.9f);
}
	timeBeginPeriod(1);
	LARGE_INTEGER startcount, endcount, F;
	QueryPerformanceFrequency(&F);
	BeginBatchDraw();
	while (1) {
		Sleep(1);
		QueryPerformanceCounter(&startcount);
		for (int i = 0; i < 100; i++) {
			setfillcolor(a[i].color);
			fillcircle(a[i].x, a[i].y, r);
}

		QueryPerformanceCounter(&endcount);
		long long elapse = (endcount.QuadPart - startcount.QuadPart) * 1000000 / F.QuadPart;
		while (elapse < 20000) {
			QueryPerformanceCounter(&endcount);
			elapse = (endcount.QuadPart - startcount.QuadPart) * 1000000 / F.QuadPart;
		}
		FlushBatchDraw();
		
		cleardevice();
		for (int i = 0; i < 100; i++) {
			if (a[i].x > 400 - r || a[i].x < -400 + r) {
				a[i].vx = -a[i].vx;
			}
			if (a[i].y > 300 - r || a[i].y < -300 + r) {
				a[i].vy = -a[i].vy;
			}
			a[i].x += a[i].vx;
			a[i].y += a[i].vy;

		}
}
	timeEndPeriod(1);
	EndBatchDraw();
	getchar();
	closegraph();
    return 0;
}