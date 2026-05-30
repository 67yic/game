#include<easyx.h>
#include<stdio.h>
#include<math.h>
#define windowwidth 800
#define windowhigh 600
#define maxwindow 5
#define ballonradius 30

struct ball {
	int x;
	int y;
	int r;
	int v;
	COLORREF color;
};
ball generation() {
	ball b;
	int n, m;
	m = 100;
	n = 700;
	b.x = rand() % (n - m + 1) + m;
	b.y = windowhigh;
	b.r = ballonradius;
	m = 1;
	n = 3;
	b.v = rand() % (n - m + 1) + m;
	b.color = RGB(rand() % 256, rand() % 256, rand() % 256);
	return b;
}
int main() {
	initgraph(windowwidth, windowhigh);
	setbkcolor(WHITE);
	cleardevice();
	ball allball[maxwindow];
	for (int i = 0; i < maxwindow; i++) {
		allball[i] = generation();
}
	int current = maxwindow;
	int mousex = 0, mousey = 0;
	timeBeginPeriod(1);
	LARGE_INTEGER startCount, endCount, F;
	QueryPerformanceFrequency(&F);
	BeginBatchDraw();
	int i;
	while (1) {
		QueryPerformanceFrequency(&startCount);
		cleardevice();
		for (i = 0; i < maxwindow; i++) {
			setfillcolor(allball[i].color);
			solidcircle(allball[i].x, allball[i].y, allball[i].r);
		}

		for (i = 0; i < maxwindow; i++) 
			allball[i].y -= allball[i].v;

			int j = 0;
			while (i < current) {
				int y = allball[i].y;
				if (y < -ballonradius) {
					for (int j = i; j < current - 1; i++)
						allball[j] = allball[j + 1];
					current--;

				}
				else {
					i++;
				}
}
			if (current < maxwindow) {
				allball[current] = generation();
				current++;

			}
			setlinecolor(RGB(237, 178, 29));
			setlinestyle(PS_SOLID, 3);
			circle(mousex, mousey, 20);
			line(mousex - 20, mousey, mousex + 20, mousey);
			line(mousex, mousey - 20, mousex, mousey + 20);
			QueryPerformanceCounter(&endCount);
			long long elapse = (endCount.QuadPart - startCount.QuadPart) * 1000000 / F.QuadPart;
			while (elapse < 1000000 / 60) {
				Sleep(1);
				ExMessage msg;
				bool isOK = peekmessage(&msg, EX_MOUSE);
				if (isOK == true) {

					if (msg.message == WM_MOUSEMOVE) {
						mousex = msg.x;
						mousey = msg.y;
					}
					else if (msg.message == WM_LBUTTONDOWN) {
						i = 0;
						while (i < current) {
							int ballx = allball[i].x;
							int bally = allball[i].y;
							int distance = (int)sqrt(pow(bally - msg.y, 2) + pow(ballx - msg.x, 2));

							if (distance < ballonradius) {
								for (int j = i; i < current - 1; j++)
									allball[j] = allball[j + 1];
								current--;
							}
							else {
								i++;
							}



						}




					}



				}


				QueryPerformanceCounter(&endCount);
				elapse = (endCount.QuadPart - startCount.QuadPart) * 1000000 / F.QuadPart;


			}

			FlushBatchDraw();


	}

	EndBatchDraw();
	timeEndPeriod(1);
	closegraph();

	return 0;
   
}