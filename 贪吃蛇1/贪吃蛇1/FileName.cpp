#include<iostream>
#include<stdio.h>
#include<easyx.h>
#include<conio.h>
#include<time.h>
#define nodewide 40
using namespace std;
struct node {
	int x;
	int y;
};
enum direcation {
	eup,
	edown,
	eleft,
	eright
};
void paintgrid() {
	for (int y = 0; y < 600; y += nodewide) {
		line(0, y, 800, y);
	}
	for (int x = 0; x < 800; x += nodewide) {
		line(x, 0, x, 600);
	}
}
void paintsnake(node* snake, int n) {
	int left, top, right, bottom;
	for (int i = 0; i < n; i++) {
		left = snake[i].x * nodewide;
		top = snake[i].y * nodewide;
		right = (snake[i].x + 1) * nodewide;
		bottom = (snake[i].y + 1) * nodewide;
		solidrectangle(left, top, right, bottom);
	}
}
node snakemove(node* snake, int n, int direcation) {
	int i;
	node tail = snake[n - 1];
	for (i = n - 1; i > 0; i--) {
		snake[i] = snake[i - 1];
	}
	node newhead;
	newhead = snake[0];
	if (direcation == eup) {
		newhead.y--;
	}
	else if (direcation == edown) {
		newhead.y++;
	}
	else if (direcation == eleft) {
		newhead.x--;
	}
	else if (direcation == eright) {
		newhead.x++;
	}
	snake[0] = newhead;
	return tail;
}
void changedirecation(enum direcation* d) {
	if (_kbhit() != 0) {
		char c = _getch();
		switch (c) {
		case'w':
			*d = eup;
			break;
		case's':
			*d = edown;
			break;
		case'a':
			*d = eleft;
			break;
		case'd':
			*d = eright;
			break;
		}
	}
}
node creatfood(node* snake, int length) {
	node food;
	while (1) {
		food.x = rand() % (800 / nodewide);
		food.y = rand() % (600 / nodewide);
		int i, flag = 0;
		for (i = 0; i < length; i++) {
			if (food.x == snake[i].x && food.y == snake[i].y) {
				flag++;
			}
		}
		if (flag == 0)
			break;
		else
			continue;
	}
	return food;
}
void printfood(node food) {
	int left = food.x * nodewide;
	int top = food.y * nodewide;
	int right = (food.x + 1) * nodewide;
	int bottom = (food.y + 1) * nodewide;
	setfillcolor(YELLOW);
	solidrectangle(left, top, right, bottom);
	setfillcolor(WHITE);

}
bool end1(node* snake) {
	if ((snake[0].x > 19 || snake[0].x < 0) || (snake[0].y > 14 || snake[0].y < 0))
		return true;
	else
		return false;
}
bool end2(node* snake, int length) {
	int i;
	for (i = 1; i < length; i++) {
		if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
			return true;
		}
	}
	if (i == length)
		return false;
}
void reset(node* snake, enum direcation* d, node* food, int* length) {
	snake[0] = { 5,7 };
	snake[1] = { 4,7 };
	snake[2] = { 3,7 };
	snake[3] = { 2,7 };
	snake[4] = { 1,7 };
	*length = 5;
	*food = creatfood(snake, *length);
	*d = eright;


}
int nandu(int n) {
	if (n == 1)
		return 500;
	else if (n == 2)
		return 300;
	else if (n == 3)
		return 100;
	else if (n == 4)
		return 50;


}
int main() {
	node snake[100] = { {5,7},{4,7},{3,7},{2,7},{1,7} };
	int length = 5, n, a;
	node food;
	cout << "请选择难度：1-简单  2-中等  3-困难  4大师";
	cin >> n;
	a = nandu(n);
	srand(unsigned int(time(NULL)));
	food = creatfood(snake, length);
	initgraph(800, 600);
	setbkcolor(RGB(164, 225, 202));
	enum direcation d = eright;
	cleardevice();
	//paintgrid();
	//paintsnake(snake, 5);
	int flag = 0;
	while (1) {
		if (end1(snake) || end2(snake, length))
		{
			reset(snake, &d, &food, &length);
			flag++;
		}
		if (flag == 3) {
			cleardevice();
			settextcolor(BLACK);
			const char* text = "游戏结束";
			outtextxy(0, 0, text);
			break;
		}
		cleardevice();
		paintgrid();
		paintsnake(snake, length);
		printfood(food);
		Sleep(a);
		changedirecation(&d);
		node lasttail = snakemove(snake, length, d);
		if (snake[0].x == food.x && snake[0].y == food.y) {

			if (length < 100) {
				snake[length] = lasttail;
				length++;

			}

			food = creatfood(snake, length);
		}


	}

	getchar();
	closegraph();

	return 0;
}