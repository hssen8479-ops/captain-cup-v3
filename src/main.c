#include <genesis.h>

#define MAX_GUTS 100

static s16 playerX = 120;
static s16 playerY = 110;
static u16 guts = MAX_GUTS;

static void updateHud(void)
{
    char buf[32];
    sprintf(buf, "GUTS: %3u/%3u (INF)", guts, MAX_GUTS);
    VDP_drawText(buf, 2, 2);
}

int main(bool hard)
{
    VDP_setScreenWidth320();
    VDP_drawText("CAPTAIN CUP V3", 12, 1);
    updateHud();

    while (TRUE)
    {
        u16 joy = JOY_readJoypad(JOY_1);

        if (joy & BUTTON_LEFT && playerX > 16)   playerX -= 2;
        if (joy & BUTTON_RIGHT && playerX < 288) playerX += 2;
        if (joy & BUTTON_UP && playerY > 40)    playerY -= 2;
        if (joy & BUTTON_DOWN && playerY < 192) playerY += 2;

        // تفعيل حركة خاصة مع الحفاظ على الطاقة غير المحدودة
        if (joy & (BUTTON_A | BUTTON_B | BUTTON_C))
        {
            guts = MAX_GUTS;
            VDP_drawText("SPECIAL SHOT! ", 2, 4);
        }
        else
        {
            guts = MAX_GUTS;
            VDP_drawText("              ", 2, 4);
        }

        updateHud();
        SYS_doVBlankProcess();
    }

    return 0;
}
