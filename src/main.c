#include <pspkernel.h>
#include <pspdebug.h>

PSP_MODULE_INFO("WAR OF THE KNIGHTS", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int main(void)
{
    pspDebugScreenInit();

    pspDebugScreenPrintf(
        "WAR OF THE KNIGHTS - PSP\n"
    );

    pspDebugScreenPrintf(
        "Welcome, Knight!\n"
    );

    pspDebugScreenPrintf(
        "First PSP project.\n"
    );

    sceKernelSleepThread();

    return 0;
}
