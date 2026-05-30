#include<easyx.h>
#include<stdio.h>

#include<math.h>

#define windowwide 800
#define windowhigh 600
#define maxwindow 5
#define radius 30

struct balloon {
	int x;
	int y;
	int v;
	int r;
	COLORREF color;
};
balloon generation() {
	balloon a;
	int m = 100;
	int n = 700;
	a.x = rand() % (n - m + 1) + m;
	m = 3;
	n = 8;
	a.v = rand() % (n - m + 1) + m;
	a.r = radius;
	a.y = windowhigh;
	a.color = RGB(rand() % 256, rand() % 256, rand() % 256);
	return a;
}
int main() {
	initgraph(windowwide, windowhigh);
	setbkcolor(WHITE);
	cleardevice();
	balloon b[maxwindow];
	int i;
	for (i = 0; i < maxwindow; i++)
		b[i] = generation();
	timeBeginPeriod(1);
	LARGE_INTEGER startcount, endcount, F;
	QueryPerformanceFrequency(&F);

	int current = maxwindow;
	int mousex = 0, mousey = 0;
	BeginBatchDraw();
	while (1) {
		QueryPerformanceCounter(&startcount);
		cleardevice();
		for (i = 0; i < maxwindow; i++) {
			setfillcolor(b[i].color);
			solidcircle(b[i].x, b[i].y, b[i].r);
		}
		for (i = 0; i < maxwindow; i++) {
			b[i].y -= b[i].v;
		}
		i = 0;
		while (i < current) {
			int y = b[i].y;
			if (y < -radius) {
				for (int j = i; j < current - 1; j++) {
					b[j] = b[j + 1];
				}
				current--;
			}
			else {
				i++;
			}
		}
		if (current < maxwindow) {
			b[current] = generation();
			current++;
		}
		setlinecolor(RGB(237, 178, 29));
		setlinestyle(PS_SOLID, 3);
		circle(mousex, mousey, 20);
		line(mousex - 20, mousey, mousex + 20, mousey);
		line(mousex, mousey - 20, mousex, mousey + 20);
		QueryPerformanceCounter(&endcount);
		long long elpsa = (endcount.QuadPart - startcount.QuadPart) * 1000000 / F.QuadPart;
		while (elpsa < 1000000/50) {
			Sleep(1);
			ExMessage msg;
			bool isok = peekmessage(&msg, EX_MOUSE);
			if (isok == true) {
				if (msg.message == WM_MOUSEMOVE) {
					mousex = msg.x;
					mousey = msg.y;
				}
			}
			else if (msg.message == WM_LBUTTONDOWN) {
				i = 0;
				while (i < current) {
					int ballx = b[i].x;
					int bally = b[i].y;
					int distance = (int)sqrt(pow(bally - msg.y, 2) + pow(ballx - msg.x, 2));
					if (distance < radius) {
						for (int j = i; j < current - 1; j++) {
							b[j] = b[j + 1];
						}
						current--;
					}
					else {
						i++;
					}
					

				}




			}
			QueryPerformanceCounter(&endcount);
			elpsa = (endcount.QuadPart - startcount.QuadPart) * 1000000 / F.QuadPart;
		}
		

		FlushBatchDraw();
	}
	timeEndPeriod(1);
	EndBatchDraw();
	getchar();
	closegraph();


	return 0;
}