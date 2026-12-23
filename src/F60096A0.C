extern char D_06065838[];
extern int D_06065878, D_0605be0c, D_06074b4c;
extern struct { int flags, f4; short s8, s10, s12, s14; int hp; } D_06074a40;
extern unsigned short func_0601312c();
/* the compiler's own copy call goes to the game's memcpy, func_06043f48 */
__asm__(".set _memcpy,0x06043f48");
/* the other messages stand in the bytes before this function, from 0x060092f4 on */
#define SAY(s, n) memcpy(D_06065838, (char *)s, n)

/* the player died of cause n: choose the message and show it */
void func_060096ac(int n)
{
    switch (n) {
    case 10:
        if (D_06074b4c > 1)
            SAY(0x060092f4, 33);        /* Player discharges into the water */
        break;
    case 43:
        SAY(0x06009318, 36);            /* Player tries to put the pin back in */
        break;
    case 13:
    case 22:
        if ((func_0601312c() & 15) == 1)
            SAY(0x0600933c, 31);        /* Player becomes bored with life */
        else
            SAY(0x0600935c, 38);        /* Player checks if the weapon is loaded */
        break;
    case 102:
        if (func_0601312c() & 1)
            SAY(0x06009384, 30);        /* Player sleeps with the fishes */
        else
            SAY(0x060093a4, 22);        /* Player sucks it down. */
        break;
    case 104:
        if (func_0601312c() & 1)
            SAY(0x060093bc, 30);        /* Player gulped a load of slime */
        else
            SAY(0x060093dc, 34);        /* Player can't exist on slime alone */
        break;
    case 103:
        if (D_06074a40.hp < -15)
            SAY(0x06009400, 25);        /* Player burst into flames */
        else if (func_0601312c() & 1)
            SAY(0x0600941c, 28);        /* Player turned into hot slag */
        else
            SAY(0x06009438, 30);        /* Player visits the Volcano God */
        break;
    case 243:
        SAY(0x06009458, 27);            /* Player was shot by a Grunt */
        break;
    case 253:
        SAY(0x06009474, 34);            /* Player was eviscerated by a Fiend */
        break;
    case 244:
        SAY(0x06009498, 34);            /* Player was mauled by a Rottweiler */
        break;
    case 18:
        SAY(0x060094bc, 18);            /* Player was spiked */
        break;
    case 245:
        SAY(0x060094d0, 34);            /* Player was blasted by an Enforcer */
        break;
    case 23:
        SAY(0x060094f4, 30);            /* Player was fed to the Rotfish */
        break;
    case 14:
    case 248:
        SAY(0x06009514, 35);            /* Player was slain by a Death Knight */
        break;
    case 247:
        SAY(0x06009538, 31);            /* Player was slashed by a knight */
        break;
    case 246:
        SAY(0x06009558, 32);            /* Player was destroyed by an Ogre */
        break;
    case 76:
        SAY(0x06009578, 30);            /* Player was exploded by a Vore */
        break;
    case 242:
        SAY(0x06009598, 33);            /* Player was smashed by a Shambler */
        break;
    case 250:
        SAY(0x060095bc, 29);            /* Player was slimed by a Spawn */
        break;
    case 75:
        SAY(0x060095dc, 31);            /* Player was scragged by a Scrag */
        break;
    case 249:
        SAY(0x060095fc, 25);            /* Player joins The Zombies */
        break;
    case 70:
    case 74:
        memcpy(D_06065838, (char *)0x06009618, 15);     /* Player blew up */
        break;
    case 101:
        SAY(0x06009628, 25);            /* Player fell to his death */
        break;
    case 77:
        SAY(0x06009644, 18);            /* Player was zapped */
        break;
    case 87:
        SAY(0x06009658, 23);            /* Player ate a lava ball */
        break;
    case 96:
        SAY(0x06009670, 28);            /* Player is lost in the void. */
        break;
    case 146:
        SAY(0x0600968c, 19);            /* Player was crushed */
        break;
    default:
        strcpy(D_06065838, "Player died");
        break;
    }
    D_06065878 = 180;
    D_0605be0c = 0;
}
