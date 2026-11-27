
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>

PSP_MODULE_INFO("WAR OF THE KNIGHTS", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define MAP_W 40
#define MAP_H 14
#define ENEMIES 3

typedef struct {
    int x, y, alive;
} Enemy;

int main(void)
{
    SceCtrlData pad;
    unsigned int oldButtons = 0;

    int px = 3, py = 7;
    int hp = 5, score = 0;
    int attack = 0, cooldown = 0;
    int state = 0, tick = 0;

    int dx = 1, dy = 0;

    Enemy enemies[ENEMIES] = {
        {25, 4, 1},
        {32, 9, 1},
        {20, 11, 1}
    };

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_DIGITAL);
    pspDebugScreenInit();

    while (1)
    {
        sceCtrlReadBufferPositive(&pad, 1);
        unsigned int pressed = pad.Buttons & ~oldButtons;
        oldButtons = pad.Buttons;

        pspDebugScreenClear();

        if (state == 0)
        {
            pspDebugScreenSetXY(10, 5);
            pspDebugScreenPrintf("WAR OF THE KNIGHTS");

            pspDebugScreenSetXY(13, 11);
            pspDebugScreenPrintf("PRESS X TO PLAY");

            if (pressed & PSP_CTRL_CROSS)
                state = 1;
        }
        else if (state == 1)
        {
            if (pressed & PSP_CTRL_UP && py > 1)
            {
                py--;
                dx = 0; dy = -1;
            }
            if (pressed & PSP_CTRL_DOWN && py < MAP_H-2)
            {
                py++;
                dx = 0; dy = 1;
            }
            if (pressed & PSP_CTRL_LEFT && px > 1)
            {
                px--;
                dx = -1; dy = 0;
            }
            if (pressed & PSP_CTRL_RIGHT && px < MAP_W-2)
            {
                px++;
                dx = 1; dy = 0;
            }

            if (cooldown > 0) cooldown--;

            if ((pressed & PSP_CTRL_CROSS) && cooldown == 0)
            {
                attack = 2;
                cooldown = 5;

                int ax = px + dx;
                int ay = py + dy;

                for (int i = 0; i < ENEMIES; i++)
                {
                    if (enemies[i].alive &&
                        enemies[i].x == ax &&
                        enemies[i].y == ay)
                    {
                        enemies[i].alive = 0;
                        score += 100;
                    }
                }
            }

            if (attack > 0) attack--;

            tick++;

            if (tick >= 7)
            {
                tick = 0;

                for (int i = 0; i < ENEMIES; i++)
                {
                    if (!enemies[i].alive) continue;

                    if (enemies[i].x < px) enemies[i].x++;
                    else if (enemies[i].x > px) enemies[i].x--;

                    if (enemies[i].y < py) enemies[i].y++;
                    else if (enemies[i].y > py) enemies[i].y--;

                    if (enemies[i].x == px &&
                        enemies[i].y == py)
                    {
                        hp--;
                        enemies[i].x = 35;
                        enemies[i].y = 12;

                        if (hp <= 0)
                            state = 3;
                    }
                }
            }

            int remaining = 0;

            for (int i = 0; i < ENEMIES; i++)
                if (enemies[i].alive) remaining++;

            if (remaining == 0)
                state = 2;

            pspDebugScreenSetXY(5, 1);
            pspDebugScreenPrintf("WAR OF THE KNIGHTS");

            pspDebugScreenSetXY(5, 3);
            pspDebugScreenPrintf("LIFE: %d   SCORE: %d", hp, score);

            for (int y = 0; y < MAP_H; y++)
            {
                pspDebugScreenSetXY(5, 5 + y);

                for (int x = 0; x < MAP_W; x++)
                {
                    char tile = '.';

                    if (x == 0 || x == MAP_W-1 ||
                        y == 0 || y == MAP_H-1)
                        tile = '#';

                    for (int i = 0; i < ENEMIES; i++)
                        if (enemies[i].alive &&
                            enemies[i].x == x &&
                            enemies[i].y == y)
                            tile = 'E';

                    if (attack > 0 &&
                        x == px + dx && y == py + dy)
                        tile = '*';

                    if (x == px && y == py)
                        tile = 'K';

                    pspDebugScreenPrintf("%c", tile);
                }
            }

            pspDebugScreenSetXY(5, 21);
            pspDebugScreenPrintf("D-PAD: MOVE  X: SWORD");

            pspDebugScreenSetXY(5, 23);
            pspDebugScreenPrintf("DEFEAT ALL ENEMIES!");
        }
        else
        {
            pspDebugScreenSetXY(14, 8);

            if (state == 2)
                pspDebugScreenPrintf("VICTORY!");
            else
                pspDebugScreenPrintf("GAME OVER");

            pspDebugScreenSetXY(12, 12);
            pspDebugScreenPrintf("SCORE: %d", score);

            pspDebugScreenSetXY(8, 17);
            pspDebugScreenPrintf("PRESS X TO RESTART");

            if (pressed & PSP_CTRL_CROSS)
            {
                px = 3; py = 7;
                hp = 5; score = 0;
                tick = 0;
                dx = 1; dy = 0;
                cooldown = 0;
                attack = 0;

                enemies[0].x = 25;
                enemies[0].y = 4;
                enemies[1].x = 32;
                enemies[1].y = 9;
                enemies[2].x = 20;
                enemies[2].y = 11;

                for (int i = 0; i < ENEMIES; i++)
                    enemies[i].alive = 1;

                state = 1;
            }
        }

        sceKernelDelayThread(100000);
    }

    return 0;
}
