
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <stdio.h>

PSP_MODULE_INFO("WAR OF THE KNIGHTS", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int main(void)
{
    pspDebugScreenInit();

    SceCtrlData pad;
    int started = 0;

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    while (1)
    {
        pspDebugScreenClear();

        pspDebugScreenSetTextColor(0xFFFFFFFF);

        pspDebugScreenSetXY(8, 5);
        pspDebugScreenPrintf("WAR OF THE KNIGHTS");

        pspDebugScreenSetXY(11, 12);

        if (!started)
        {
            pspDebugScreenPrintf("> START GAME");

            pspDebugScreenSetXY(8, 20);
            pspDebugScreenPrintf("PRESS X TO START");
        }
        else
        {
            pspDebugScreenPrintf("GAME STARTED!");

            pspDebugScreenSetXY(8, 20);
            pspDebugScreenPrintf("WELCOME, KNIGHT!");
        }

        sceCtrlReadBufferPositive(&pad, 1);

        if (!started && (pad.Buttons & PSP_CTRL_CROSS))
        {
            started = 1;
        }

        sceKernelDelayThread(100000);
    }

    return 0;
}
