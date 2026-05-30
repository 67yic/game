#define WIDTH		1024			// 屏幕宽
#define HEIGHT		576				// 屏幕高
#define MAPW		(WIDTH *2)		// 地图宽
#define MAPH		(HEIGHT *2)	// 地图高
#define FNUM        20			// FOOD 数量
#define DISTANCE(x1, y1, x2, y2)	(sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)))

struct FOOD
{
	bool		eat;
	COLORREF	color;		// 颜色
	int			x, y;		// 坐标
	char		type;
};
struct bullet {
	double x, y, hit, vx, vy, owner;
};
vector<bullet> bullets;
class PLANE					// 定义小球结构
{
public:
	bool		aim;		// 阵营
	COLORREF	color;		// 颜色
	int			life, x, y, r, put_bullet, vx, vy, v;		// 坐标
	void plane_bullet(int k) {
		if (put_bullet == (aim ? (20 + r / 50) : 6)) {//角色子弹
			if (r > 50) {
				put_bullet = 0;
				bullet apw = { x,y,r / 10,vx * k * 7,vy * k * 7, aim };
				r -= 4;
				bullets.push_back(apw);
			}
			else put_bullet = 0;
		}
		else put_bullet++;
		if (aim == 0 && put_bullet > 20) put_bullet = 0;
	}
	void shouted(bullet& shout) {
		if (shout.owner != aim) {

			int p = shout.hit;
			shout.hit -= r;
			r -= p;
		}
		/*else {
			r += shout.hit/4;
			shout.hit = 0;
		}*/
	}

	PLANE(bool aim, const COLORREF& color, int life, int x, int y, int r, int put_bullet = 0)
		: aim(aim), color(color), life(life), x(x), y(y), r(r), put_bullet(put_bullet)
	{
	}
};

vector<PLANE> planes;

FOOD food[FNUM];								// 食物
PLANE mover(0, RGB(0, 100, 0), 10, WIDTH / 2, HEIGHT / 2, 20);	// 玩家

DWORD* pBuffer;						// 显示缓冲区指针
int enemy = 0;
int lx = -20, ly = MAPH + 20, rx = MAPW + 20, ry = -20;		// 墙的位置
int relx = -20, rely = MAPH + 20, rerx = MAPW + 20, rery = -20;		// 墙的位置
float asp = 1;						// 缩放因子
float Time = 0;						// 时间

void move(PLANE* ball)
{
	if (ball->r <= 0)	ball->life = false;
	if (ball->life == false)			// 判定游戏是否接束
	{
		HWND hwnd = GetHWnd();
		MessageBox(hwnd, _T("你被吃了"), _T("游戏结束"), MB_OK | MB_ICONEXCLAMATION);	// 结束
		closegraph();
		exit(0);
	}

	if (ball->r > 180)	// 是否吃掉所以 planes
	{
		HWND hwnd = GetHWnd();
		MessageBox(hwnd, _T("恭喜过关"), _T("游戏结束"), MB_OK | MB_ICONEXCLAMATION);	// 结束
		closegraph();
		exit(0);
	}
	for (int i = 1; i < planes.size(); i++)	// 玩家吃 planes 判定
	{
		if (ball->r >= planes[i].r)
		{
			if (planes[i].life == 0) continue;

			if (DISTANCE(ball->x, ball->y, planes[i].x, planes[i].y) < (4 / 5.0 * (ball->r + planes[i].r)) / asp)
			{
				planes[i].life = 0;		// 吃掉
				ball->r += enemy / asp;
			}
		}
	}
	for (int n = 0; n < FNUM; n++)			// 玩家吃食物
	{
		if (food[n].eat == 0) continue;

		if (DISTANCE(ball->x, ball->y, food[n].x, food[n].y) < ball->r / asp)
		{
			ball->r += 1;			// 增加面积
			food[n].eat = 0;				// 食物被吃
		}
	}

	if (enemy < ball->r / 10) {//层级挑战
		enemy++;

	}while (planes.size() <= enemy / asp) {
		int x = rand() % (MAPW - int(planes[0].r + 0.5)) + int(planes[0].r + 0.5);
		int y = rand() % (MAPH - int(planes[0].r + 0.5)) + int(planes[0].r + 0.5);
		PLANE pl(1, RGB(100, 100, 100), 1, x, y, ball->r - asp, 0);
		planes.push_back(pl);
	}

	if (ball->r > 50 * asp)asp++;

	static int mx = 0, my = 0;			// 记录偏移量,造墙，移动
	ball->vx = 0, ball->vy = 0;
	int px = max(ball->r / 6, 4), py = max(ball->r / 6, 4);
	if (GetAsyncKeyState(65) & 0x8000) {
		ball->x -= min(abs(relx - ball->x), px) / asp;
		mx += min(abs(rery - ball->y), px) / asp;
		ball->vx -= min(abs(relx - ball->x), px) / asp;
	}	//左边
	if (GetAsyncKeyState(87) & 0x8000) {
		ball->y -= min(abs(rery - ball->y), py) / asp;
		ball->vy -= min(abs(rery - ball->y), py) / asp;
		my += min(abs(relx - ball->x), py) / asp;
	}	//上面
	if (GetAsyncKeyState(83) & 0x8000) {
		ball->y += min(abs(rely - ball->y), py) / asp;
		ball->vy += min(abs(rely - ball->y), py) / asp;
		my -= min(abs(rely - ball->y), py) / asp;
	}	//下面
	if (GetAsyncKeyState(68) & 0x8000) {
		ball->x += min(abs(rerx - ball->x), px) / asp;
		ball->vx += min(abs(rerx - ball->x), px) / asp;
		mx -= min(abs(rerx - ball->x), px) / asp;
	}	//右边
	if (GetAsyncKeyState(77) & 0x8000) {
		ball->plane_bullet(1);
	}
	if (GetAsyncKeyState(78) & 0x8000) {
		ball->plane_bullet(-1);
	}
	if (GetAsyncKeyState(73) & 0x8000) { my += max(2, ball->r / 4); }//上，视角移动
	if (GetAsyncKeyState(74) & 0x8000) { mx += max(2, ball->r / 4); }//右
	if (GetAsyncKeyState(75) & 0x8000) { my -= max(2, ball->r / 4); }//下
	if (GetAsyncKeyState(76) & 0x8000) { mx -= max(2, ball->r / 4); }//左
	setorigin(mx, my);					// 坐标修正
}

void Food()
{
	for (int i = 0; i < FNUM; i++)			// 食物重新生成
	{
		if (food[i].eat == 0)
		{
			food[i].eat = 1;
			food[i].color = RGB(rand() % 256, rand() % 256, rand() % 256);
			food[i].x = rand() % (MAPW - 20);
			food[i].y = rand() % (MAPH - 20);
			food[i].type = rand() % 10 + 1;
		}
	}
}

void draw()
{
	clearcliprgn();
	setlinestyle(PS_SOLID | PS_JOIN_BEVEL, 20);	// 改笔的颜色、状态
	setlinecolor(RGB(0, 0, 0));
	line(relx, rely, relx, rery);	// 左竖
	line(relx, rely, rerx, rely);	// 上横
	line(relx, rery, rerx, rery);	// 下横
	line(rerx, rery, rerx, rely);	// 右竖
	setlinecolor(WHITE);			// 改笔颜色   状态
	setlinestyle(PS_NULL);

	for (int i = 0; i < FNUM; i++)	// 画出食物
	{
		if (food[i].eat == 0) continue;
		setfillcolor(food[i].color);
		solidellipse(food[i].x, food[i].y, food[i].x + 2, food[i].y + 4);
	}

	setfillcolor(planes[0].color);		// 画玩家
	fillcircle(planes[0].x, planes[0].y, int(planes[0].r + 1.5) / asp);

	//setlinestyle(PS_NULL);		// 恢复笔
	wchar_t str[32];
	swprintf_s(str, L"%dg", planes[0].r);
	settextcolor(RGB(255, 255, 255));			// 改字体
	outtextxy(planes[0].x - 5, planes[0].y - 5, str);

	for (int i = 1; i < planes.size(); i++)	// 画 planes
	{
		if (planes[i].life == 0) continue;
		setfillcolor(planes[i].color);
		fillcircle(planes[i].x, planes[i].y, int(planes[i].r + 0.5) / asp);
		wchar_t str[32];
		swprintf_s(str, L"%dg", planes[i].r);
		settextstyle(12, 0, _T("宋体"));
		settextcolor(BLUE);		// 改字体
		outtextxy(planes[i].x - 10, planes[i].y - 10, str);
	}

	setfillcolor(BLACK);
	for (int i = 0; i < bullets.size(); i++)	// 画 子弹
	{
		fillcircle(bullets[i].x, bullets[i].y, 5);
	}
}

void setall()
{
	srand((unsigned)time(NULL));		// 随机数
	planes[0].color = RGB(rand() % 256, rand() % 256, rand() % 256);	// 随机颜色
	planes[0].life = 1;					// 统统赋初值
	planes[0].x = int(WIDTH * 0.5);
	planes[0].y = int(HEIGHT * 0.5);
	planes[0].r = 5;
	pBuffer = GetImageBuffer(NULL);	// 获取显示缓冲区指针
	setbkcolor(WHITE);				// 白色背景
	cleardevice();					// 初始化背景
	settextcolor(LIGHTRED);			// 改字体
	setbkmode(TRANSPARENT);
	settextstyle(16, 0, _T("宋体"));
}

void delay(DWORD ms)				// 绝对延时
{
	static DWORD oldtime = GetTickCount();

	while (GetTickCount() - oldtime < ms)
		Sleep(1);

	oldtime = GetTickCount();
}

void start()
{
	setbkcolor(WHITE);		// 白色背景
	cleardevice();			// 初始化背景
	settextcolor(RED);		// 改字体
	setbkmode(TRANSPARENT);
	settextstyle(128, 0, _T("宋体"));
	outtextxy(140, 20, _T("吃足180克！"));
	settextstyle(32, 0, _T("宋体"));
	settextcolor(BLUE);		// 改字体
	outtextxy(304, 240, _T("W上移　S下移　A左移　D右移"));
	outtextxy(112, 340, _T("躲避追捕　　　获取实力　　　绝地反击　　　愈战愈强"));
	outtextxy(354, 290, _T("50g 之后   N M 发射子弹"));
	settextstyle(32, 0, _T("宋体"));
	outtextxy(384, 500, _T("按shift键开始游戏"));
	bool k = 1;
	while (k) {
		if (GetAsyncKeyState(16) & 0x8000) {
			k = 0;
			delay(20);
		}
	}
}

void AI()
{
	for (int i = 1; i < planes.size(); i++)
	{
		if (planes[i].life) {
			planes[i].vx = planes[i].vy = 0;
			planes[i].v = max(2, planes[i].r / 10) / asp;
			if (planes[i].r > planes[0].r)			// planes 吃玩家
			{
				if (DISTANCE(planes[0].x, planes[0].y, planes[i].x, planes[i].y) < (2 / 3.0 * planes[i].r + planes[0].r) / asp)
				{
					planes[i].r += (planes[0].r * planes[0].r) / planes[i].r;
					planes[0].life = 0;
					planes[0].r = 0;
				}
			}

			for (int j = 1; j < planes.size(); j++)	// planes 吃 planes
			{
				if (planes[i].r > planes[j].r)
				{
					if (planes[j].life == 0) continue;

					if (DISTANCE(planes[i].x, planes[i].y, planes[j].x, planes[j].y) < (4 / 5.0 * planes[i].r + planes[j].r) / asp)
					{
						planes[i].r += 9 * asp / 2;		// 面积增加，planes融合会增加游戏难度！
						planes[j].life = 0;
						planes[j].r = 0;
					}
				}
			}

			double min_DISTANCE = 10000000;
			int min = -1;
			if (planes[i].r > planes[0].r && DISTANCE(planes[i].x, planes[i].y, planes[0].x, planes[0].y) < 256) {
				//if () {//追杀
				planes[i].vx = min(planes[i].v, abs(planes[i].x - planes[0].x));
				planes[i].vy = min(planes[i].v, abs(planes[i].y - planes[0].y));
				if (planes[i].x < planes[0].x) planes[i].x += planes[i].vx;
				else if (planes[i].x > planes[0].x) {
					planes[i].x -= planes[i].vx;
					planes[i].vx = -planes[i].vx;
				}
				if (planes[i].y < planes[0].y) planes[i].y += planes[i].vy;
				else if (planes[i].y > planes[0].y) {
					planes[i].y -= planes[i].vy;
					planes[i].vy = -planes[i].vy;
				}
				//}
				planes[i].plane_bullet(1);
			}
			else if (planes[i].r < planes[0].r && DISTANCE(planes[i].x, planes[i].y, planes[0].x, planes[0].y) < 256) {
				if (planes.size() > 2) {
					for (int k = 1; k < planes.size(); k++)		// AI 靠近 AI
					{
						if (planes[i].r > planes[k].r && i != k)
						{
							if (DISTANCE(planes[i].x, planes[i].y, planes[k].x, planes[k].y) < min_DISTANCE)
							{
								min_DISTANCE = DISTANCE(planes[i].x, planes[i].y, planes[k].x, planes[k].y);
								min = k;
							}
						}
					}
					if (min >= 0 && planes.size() > 2 && min_DISTANCE < DISTANCE(planes[min].x, planes[min].y, planes[0].x, planes[0].y)) {
						planes[i].vx = min(planes[i].v + asp, abs(planes[i].x - planes[min].x));
						planes[i].vy = min(planes[i].v + asp, abs(planes[i].y - planes[min].y));
						if (planes[i].x < planes[min].x) planes[i].x += planes[i].vx;
						else if (planes[i].x > planes[min].x) planes[i].x -= planes[i].vx;
						if (planes[i].y < planes[min].y) planes[i].y += planes[i].vy;
						else if (planes[i].y > planes[min].y) planes[i].y -= planes[i].vy;
					}
					else {
						planes[i].vx = min(planes[i].v + asp, abs(planes[i].x - planes[0].x));
						planes[i].vy = min(planes[i].v + asp, abs(planes[i].y - planes[0].y));
						if (planes[i].x < planes[0].x) {
							planes[i].x -= planes[i].vx;
							planes[i].vx = -planes[i].vx;
						}
						else if (planes[i].x > planes[0].x) planes[i].x += planes[i].vx;
						if (planes[i].y < planes[0].y) {
							planes[i].y -= planes[i].vy;
							planes[i].vy = -planes[i].vy;
						}
						else if (planes[i].y > planes[0].y) planes[i].y += planes[i].vy;
						planes[i].plane_bullet(-1);
					}
					//逃脱与反打
				}
				else {
					min_DISTANCE = 10000000;
					for (int k = 0; k < FNUM; k++)
					{
						if (min_DISTANCE > DISTANCE(planes[i].x, planes[i].y, food[k].x, food[k].y))
						{
							min_DISTANCE = DISTANCE(planes[i].x, planes[i].y, food[k].x, food[k].y);
							min = k;
						}
					}//捕食

					planes[i].vx = min(planes[i].v + asp, abs(planes[i].x - food[min].x));
					planes[i].vy = min(planes[i].v + asp, abs(planes[i].y - food[min].y));
					if (planes[i].x < food[min].x) planes[i].x += planes[i].vx;
					else if (planes[i].x > food[min].x) planes[i].x -= planes[i].vx;
					if (planes[i].y < food[min].y) planes[i].y += planes[i].vy;
					else if (planes[i].y > food[min].y) planes[i].y -= planes[i].vy;
				}
			}
			else {
				min_DISTANCE = 10000000;
				for (int k = 0; k < FNUM; k++)
				{
					if (min_DISTANCE > DISTANCE(planes[i].x, planes[i].y, food[k].x, food[k].y))
					{
						min_DISTANCE = DISTANCE(planes[i].x, planes[i].y, food[k].x, food[k].y);
						min = k;
					}
				}//捕食
				if (planes[i].x < food[min].x) planes[i].x += min(planes[i].v + asp, abs(planes[i].x - food[min].x));
				else if (planes[i].x > food[min].x) planes[i].x -= min(planes[i].v + asp, abs(planes[i].x - food[min].x));
				if (planes[i].y < food[min].y) planes[i].y += min(planes[i].v + asp, abs(planes[i].y - food[min].y));
				else if (planes[i].y > food[min].y) planes[i].y -= min(planes[i].v + asp, abs(planes[i].y - food[min].y));
			}

			for (int n = 0; n < FNUM; n++)		// planes 吃食物
			{
				if (food[n].eat == 0) continue;

				if (DISTANCE(planes[i].x, planes[i].y, food[n].x, food[n].y) < planes[i].r)
				{
					planes[i].r++;
					food[n].eat = 0;
				}
			}
		}
		else {
			planes.erase(planes.begin() + i);
			i--;
		}
	}
}

void bullet_mv()
{
	for (int i = 0; i < bullets.size(); i++)//消失
	{
		if ((bullets[i].hit <= 0) || (bullets[i].x >= MAPW || bullets[i].x <= 0 || bullets[i].y >= MAPH || bullets[i].y <= 0) || (bullets[i].vy || bullets[i].vx) == 0) {
			bullets.erase(bullets.begin() + i);
			i--;
		}
	}
	for (int i = 0; i < bullets.size(); i++)//移动
	{
		bullets[i].x += bullets[i].vx;
		bullets[i].y += bullets[i].vy;
	}
	for (int i = 0; i < bullets.size(); i++)//命中
	{
		if (bullets[i].hit > 0) {
			for (int j = 0; j < planes.size(); j++)
			{
				if (planes[j].life > 0 &&
					(bullets[i].owner != planes[j].aim && (bullets[i].y - planes[j].y) * (bullets[i].y - planes[j].y) + (bullets[i].x - planes[j].x) * (bullets[i].x - planes[j].x) <= planes[j].r * planes[j].r / asp / asp) ||
					(bullets[i].owner == planes[j].aim && (bullets[i].y - planes[j].y) * (bullets[i].y - planes[j].y) + (bullets[i].x - planes[j].x) * (bullets[i].x - planes[j].x) <= planes[j].r * planes[j].r / asp / asp / asp)) {
					planes[j].shouted(bullets[i]);
					break;
				}
			}
		}

	}
}

void eat_100() {
	planes.push_back(mover);
	initgraph(WIDTH, HEIGHT);
	start();
	setall();				// 游戏初始化

	BeginBatchDraw();
	while (true)
	{
		move(&planes[0]);		// 玩家移动
		AI();
		Food();
		bullet_mv();
		draw();				// 绘图
		FlushBatchDraw();	// 显示缓存的绘制内容
		delay(20);			// 绝对延迟
	}
}

#undef WIDTH
#undef HEIGHT
#undef MAPW
#undef MAPH
#undef FNUM
#undef DISTANCE