
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>

PSP_MODULE_INFO("WAR OF THE KNIGHTS", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int main(void)
{
    SceCtrlData pad;

    int started = 0;
    int playerX = 5;
    int playerY = 8;

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_DIGITAL);

    pspDebugScreenInit();

    while (1)
    {
        sceCtrlReadBufferPositive(&pad, 1);

        if (!started)
        {
            pspDebugScreenClear();

            pspDebugScreenSetXY(10, 5);
            pspDebugScreenPrintf("WAR OF THE KNIGHTS");

            pspDebugScreenSetXY(15, 12);
            pspDebugScreenPrintf("START GAME");

            pspDebugScreenSetXY(10, 20);
            pspDebugScreenPrintf("PRESS X");

            if (pad.Buttons & PSP_CTRL_CROSS)
                started = 1;
        }
        else
        {
            if (pad.Buttons & PSP_CTRL_UP && playerY > 1)
                playerY--;

            if (pad.Buttons & PSP_CTRL_DOWN && playerY < 15)
                playerY++;

            if (pad.Buttons & PSP_CTRL_LEFT && playerX > 1)
                playerX--;

            if (pad.Buttons & PSP_CTRL_RIGHT && playerX < 48)
                playerX++;

            pspDebugScreenClear();

            pspDebugScreenSetXY(10, 2);
            pspDebugScreenPrintf("THE BATTLEFIELD");

            pspDebugScreenSetXY(5, 5);
            pspDebugScreenPrintf("K = KNIGHT     E = ENEMY");

            for (int y = 0; y < 17; y++)
            {
                pspDebugScreenSetXY(5, 7 + y);

                for (int x = 0; x < 50; x++)
                {
                    char tile = '.';

                    if (x == 0 || x == 49 || y == 0 || y == 16)
                        tile = '#';

                    if (x == playerX && y == playerY)
                        tile = 'K';

                    if (x == 40 && y == 8)
                        tile = 'E';

                    pspDebugScreenPrintf("%c", tile);
                }
            }

            pspDebugScreenSetXY(5, 26);
            pspDebugScreenPrintf("MOVE: D-PAD");

            pspDebugScreenSetXY(5, 28);
            pspDebugScreenPrintf("EXPLORE THE BATTLEFIELD!");
        }

        sceKernelDelayThread(100000);
    }

    return 0;
}
