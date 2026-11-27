
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspgum.h>
#include <math.h>

PSP_MODULE_INFO("WAR OF THE KNIGHTS", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_W 480
#define SCREEN_H 272
#define BUF_W 512

static unsigned int __attribute__((aligned(16))) list[262144];

typedef struct {
    unsigned int color;
    float x, y, z;
} Vertex;

static Vertex cube[] = {
    // Cara frontal
    {0xff3333cc,-1,-1, 1},{0xff3333cc, 1,-1, 1},{0xff3333cc, 1, 1, 1},
    {0xff3333cc,-1,-1, 1},{0xff3333cc, 1, 1, 1},{0xff3333cc,-1, 1, 1},
    // Cara trasera
    {0xffcc6633, 1,-1,-1},{0xffcc6633,-1,-1,-1},{0xffcc6633,-1, 1,-1},
    {0xffcc6633, 1,-1,-1},{0xffcc6633,-1, 1,-1},{0xffcc6633, 1, 1,-1},
    // Derecha
    {0xff33cc33, 1,-1, 1},{0xff33cc33, 1,-1,-1},{0xff33cc33, 1, 1,-1},
    {0xff33cc33, 1,-1, 1},{0xff33cc33, 1, 1,-1},{0xff33cc33, 1, 1, 1},
    // Izquierda
    {0xffcc3333,-1,-1,-1},{0xffcc3333,-1,-1, 1},{0xffcc3333,-1, 1, 1},
    {0xffcc3333,-1,-1,-1},{0xffcc3333,-1, 1, 1},{0xffcc3333,-1, 1,-1},
    // Arriba
    {0xff33cccc,-1, 1, 1},{0xff33cccc, 1, 1, 1},{0xff33cccc, 1, 1,-1},
    {0xff33cccc,-1, 1, 1},{0xff33cccc, 1, 1,-1},{0xff33cccc,-1, 1,-1},
    // Abajo
    {0xff666666,-1,-1,-1},{0xff666666, 1,-1,-1},{0xff666666, 1,-1, 1},
    {0xff666666,-1,-1,-1},{0xff666666, 1,-1, 1},{0xff666666,-1,-1, 1}
};

static void drawCube(float x, float y, float z,
                     float sx, float sy, float sz)
{
    ScePspFVector3 pos = {x, y, z};
    ScePspFVector3 scale = {sx, sy, sz};

    sceGumPushMatrix();
    sceGumTranslate(&pos);
    sceGumScale(&scale);

    sceGumDrawArray(
        GU_TRIANGLES,
        GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_3D,
        36, 0, cube
    );

    sceGumPopMatrix();
}

int main(void)
{
    SceCtrlData pad;

    float playerX = 0.0f;
    float playerZ = 0.0f;
    float rotation = 0.0f;

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_DIGITAL);

    void *fbp0 = guGetStaticVramBuffer(
        BUF_W, SCREEN_H, GU_PSM_8888);

    void *fbp1 = guGetStaticVramBuffer(
        BUF_W, SCREEN_H, GU_PSM_8888);

    void *zbp = guGetStaticVramBuffer(
        BUF_W, SCREEN_H, GU_PSM_4444);

    sceGuInit();

    sceGuStart(GU_DIRECT, list);

    sceGuDrawBuffer(GU_PSM_8888, fbp0, BUF_W);
    sceGuDispBuffer(SCREEN_W, SCREEN_H, fbp1, BUF_W);
    sceGuDepthBuffer(zbp, BUF_W);

    sceGuOffset(2048 - SCREEN_W / 2,
                2048 - SCREEN_H / 2);

    sceGuViewport(2048, 2048, SCREEN_W, SCREEN_H);
    sceGuDepthRange(65535, 0);

    sceGuScissor(0, 0, SCREEN_W, SCREEN_H);
    sceGuEnable(GU_SCISSOR_TEST);

    sceGuDepthFunc(GU_GEQUAL);
    sceGuEnable(GU_DEPTH_TEST);
    sceGuDisable(GU_CULL_FACE);

    sceGuFinish();
    sceGuSync(GU_SYNC_FINISH, GU_SYNC_WHAT_DONE);

    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);

    while (1)
    {
        sceCtrlReadBufferPositive(&pad, 1);

        if (pad.Buttons & PSP_CTRL_UP)
            playerZ -= 0.12f;

        if (pad.Buttons & PSP_CTRL_DOWN)
            playerZ += 0.12f;

        if (pad.Buttons & PSP_CTRL_LEFT)
            playerX -= 0.12f;

        if (pad.Buttons & PSP_CTRL_RIGHT)
            playerX += 0.12f;

        if (pad.Buttons & PSP_CTRL_LTRIGGER)
            rotation -= 0.04f;

        if (pad.Buttons & PSP_CTRL_RTRIGGER)
            rotation += 0.04f;

        if (playerX < -5) playerX = -5;
        if (playerX > 5) playerX = 5;
        if (playerZ < -5) playerZ = -5;
        if (playerZ > 5) playerZ = 5;

        sceGuStart(GU_DIRECT, list);

        sceGuClearColor(0xffa0b8d0);
        sceGuClearDepth(0);
        sceGuClear(
            GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT
        );

        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();
        sceGumPerspective(65.0f, 16.0f / 9.0f,
                          0.5f, 100.0f);

        sceGumMatrixMode(GU_VIEW);
        sceGumLoadIdentity();

        ScePspFVector3 eye = {0, 5, 11};
        ScePspFVector3 center = {0, 0, 0};
        ScePspFVector3 up = {0, 1, 0};

        sceGumLookAt(&eye, &center, &up);

        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        // Terreno
        drawCube(0, -1.4f, 0, 8, 0.3f, 8);

        // Arboles
        drawCube(-4, 0, -3, 0.35f, 1.5f, 0.35f);
        drawCube(-4, 2, -3, 1.1f, 1.1f, 1.1f);

        drawCube(4, 0, -4, 0.35f, 1.5f, 0.35f);
        drawCube(4, 2, -4, 1.1f, 1.1f, 1.1f);

        drawCube(-5, 0, 3, 0.35f, 1.5f, 0.35f);
        drawCube(-5, 2, 3, 1.1f, 1.1f, 1.1f);

        drawCube(5, 0, 3, 0.35f, 1.5f, 0.35f);
        drawCube(5, 2, 3, 1.1f, 1.1f, 1.1f);

        // Caballero
        ScePspFVector3 player = {
            playerX, 0, playerZ
        };

        ScePspFVector3 bodyScale = {
            0.45f, 0.7f, 0.3f
        };

        sceGumPushMatrix();
        sceGumTranslate(&player);

        ScePspFVector3 rot = {0, rotation, 0};
        sceGumRotateXYZ(&rot);

        // Cuerpo
        sceGumPushMatrix();
        sceGumTranslate(&(ScePspFVector3){0, 0, 0});
        sceGumScale(&bodyScale);
        sceGumDrawArray(
            GU_TRIANGLES,
            GU_COLOR_8888 | GU_VERTEX_32BITF |
            GU_TRANSFORM_3D,
            36, 0, cube
        );
        sceGumPopMatrix();

        // Cabeza y casco
        drawCube(0, 1.05f, 0, 0.35f, 0.35f, 0.35f);

        // Brazos
        drawCube(-0.65f, 0.1f, 0, 0.2f, 0.5f, 0.2f);
        drawCube(0.65f, 0.1f, 0, 0.2f, 0.5f, 0.2f);

        // Piernas
        drawCube(-0.23f, -0.85f, 0, 0.2f, 0.45f, 0.25f);
        drawCube(0.23f, -0.85f, 0, 0.2f, 0.45f, 0.25f);

        sceGumPopMatrix();

        sceGuFinish();
        sceGuSync(GU_SYNC_FINISH, GU_SYNC_WHAT_DONE);

        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }

    sceGuTerm();
    sceKernelExitGame();

    return 0;
}
