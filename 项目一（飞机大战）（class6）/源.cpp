#define _CRT_SECURE_NO_WARNINGS 
#include<stdio.h>

#include<windows.h>
#include<easyx.h>
#include<time.h>
#include<stdlib.h>
#include<math.h>

#include<conio.h>
#pragma comment(lib,"winmm.lib")

#define screenwidth 400
#define screenheight 800

#define planesize 50

#define enemynul 8

#define enemyspeed 1.0

#define bulletnul 10

typedef struct pos
{
	int x;
	int y;
}pos;
typedef struct plane
{
	pos planePos;
	pos planeBullets[bulletnul];
	int bulletlen;
	int bulletSpeed;
}plane;
plane myplane;
plane enemyPlanes[enemynul];
int enemyPlaneLen;
static time_t startTime, endTimer;
IMAGE img[3];
int score = 0;
void initgame();
void drawgame();
void updategame();
void initEnemyPlane();
void destroyEnemyPlane();
void destroyBullet();
int areInterSecting(pos c1, pos c2, int radius);




int main()
{
	loadimage(&img[0], "tu/背景图.jpg",screenwidth,screenheight);
	loadimage(&img[1], "tu/7800.jpg", planesize, planesize);
	loadimage(&img[2], "tu/7811.jpg", planesize, planesize);


	initgame();
	while (1)
	{
		drawgame();
		updategame();
		Sleep(1000 / 60);

	}
	getchar();
	getchar();
	return 0;
}
void initgame()
{
	initgraph(screenwidth, screenheight);
	score = 0;
	srand((unsigned)time(NULL));

	myplane.bulletlen = 0;
	myplane.bulletSpeed = 3;
	myplane.planePos = { screenwidth/2-planesize/2,screenheight-planesize };
	enemyPlaneLen = 0;
	startTime = time(NULL);

}
void drawgame()
{
	BeginBatchDraw();
	putimage(0, 0, &img[0]);
	putimage(myplane.planePos.x - planesize / 3, myplane.planePos.y - planesize / 3, &img[1],SRCAND);
	for(int i = 0; i < enemyPlaneLen;i++)
	{
		putimage(enemyPlanes[i].planePos.x - planesize / 2, enemyPlanes[i].planePos.y - planesize / 2, &img[2],SRCAND);
	}
	setfillcolor(WHITE);
	for (int i = 0; i < myplane.bulletlen; i++)
	{
		solidcircle(myplane.planeBullets[i].x, myplane.planeBullets[i].y, planesize / 4);

	}
	//绘制分数
	//矩形框绘制
	RECT rect = { 0,planesize,screenwidth,screenheight };
	//文字背景透明
	setbkmode(TRANSPARENT);
	char str[30] = { 0 };
	
	sprintf(str, "分数：%d", score);
	drawtext(str, &rect, DT_TOP | DT_CENTER);
	
	EndBatchDraw();

}
//飞机移动
void updategame()
{
	if (GetAsyncKeyState('W') & 0x8000)
	{
		myplane.planePos.y -= 4;
	}
	if (GetAsyncKeyState('S') & 0x8000)
	{
		myplane.planePos.y += 4;
	}
	if (GetAsyncKeyState('A') & 0x8000)
	{
		myplane.planePos.x -= 4;
	}
	if (GetAsyncKeyState('D') & 0x8000)
	{
		myplane.planePos.x += 4;
	}
	//发射子弹
	//判断有无按键操作
	//获取按键操作
	// 替换原有空格检测代码
	if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
		if (myplane.bulletlen < bulletnul) {
			PlaySound("img/1.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NOWAIT);
			myplane.planeBullets[myplane.bulletlen] = myplane.planePos;
			myplane.bulletlen++;
		}
	}


	for (int i = 0; i < enemyPlaneLen; i++)
	{
		enemyPlanes[i].planePos.y += 2;

	}
	for (int i = 0; i < myplane.bulletlen; i++)
	{
		myplane.planeBullets[i].y -= myplane.bulletSpeed;

	}
	initEnemyPlane();
	destroyEnemyPlane();
	destroyBullet();

	
}
//生成敌机
void initEnemyPlane()
{
	endTimer=time(NULL);
	double elapsedtime = difftime(endTimer, startTime);
	if (elapsedtime >= enemyspeed)
	{
		if (enemyPlaneLen < enemynul)
		{
			//生成敌机
			int x = (rand() % (screenwidth - 2 * planesize)) + planesize;
			int y = -planesize;
			enemyPlanes[enemyPlaneLen].planePos.x = x;
			enemyPlanes[enemyPlaneLen].planePos.y = y;
			enemyPlaneLen++;
		}
		startTime = endTimer;
	}

}
//销毁敌机
void destroyEnemyPlane()
{
	//判断敌机是否撞到飞机
	for (int i = 0; i < enemyPlaneLen; i++)
	{
		if (areInterSecting(myplane.planePos, enemyPlanes[i].planePos, planesize/3+planesize/3))
		{
			if (IDYES == MessageBox(GetHWnd(), "游戏结束，是否要重新开始游戏", "提示", MB_YESNO))
			{
				initgame();
			}
			else
			{
				exit(0);
			}
		}
		if (enemyPlanes[i].planePos.y > screenheight)
		{
			for (int j = i; j < enemyPlaneLen; j++)
			{
				enemyPlanes[j] = enemyPlanes[j + 1];

			}
			enemyPlaneLen--;
			i--;//如果有飞机同时出屏幕，都要删除
		}

	}

}
void destroyBullet()
{
	for (int i = 0; i < myplane.bulletlen; i++)
	{
		for (int j = 0; j < enemyPlaneLen; j++)
		{
			if (areInterSecting(myplane.planeBullets[i], enemyPlanes[j].planePos, planesize / 4 + planesize / 2))
			{
				for (int x = i; x < myplane.bulletlen; x++)
				{
					myplane.planeBullets[x] = myplane.planeBullets[x + 1];
				}
				for (int x = j; x < enemyPlaneLen; x++)
				{
					enemyPlanes[x] = enemyPlanes[x + 1];
				}
				enemyPlaneLen--;
				myplane.bulletlen--;
				j--;
				score += 100;

			}
		}
		if (myplane.planeBullets[i].y < 0)
		{
			for (int x = i; x < myplane.bulletlen; x++)
			{
				myplane.planeBullets[x] = myplane.planeBullets[x + 1];
			}
			myplane.bulletlen--;
			i--;
			
		}
		

	}
	
}
//判断飞机是否相交
int areInterSecting(pos c1,pos c2, int radius)
{
	return abs(c1.x - c2.x) <= radius && abs(c1.y - c2.y) <= radius;
}