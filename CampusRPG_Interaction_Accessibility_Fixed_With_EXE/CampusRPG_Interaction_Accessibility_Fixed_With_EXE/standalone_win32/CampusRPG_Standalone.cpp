// Campus RPG Adventure - self-contained Win32 visual edition
// C++17-style source without external GUI libraries. Built as a native Windows x64 EXE.
// The full project in ../src contains the modular OOP/SFML/SQLite implementation.

extern "C" {
typedef void* HANDLE; typedef void* HWND; typedef void* HINSTANCE; typedef void* HICON; typedef void* HCURSOR; typedef void* HBRUSH; typedef void* HDC; typedef void* HGDIOBJ; typedef void* HFONT; typedef void* HPEN; typedef void* HMENU; typedef void* HBITMAP; typedef unsigned long DWORD; typedef long LONG; typedef unsigned int UINT; typedef unsigned long long ULONGLONG; typedef unsigned long long ULONG_PTR; typedef unsigned long long WPARAM; typedef long long LPARAM; typedef long long LRESULT; typedef int BOOL; typedef unsigned short WORD; typedef unsigned char BYTE; typedef wchar_t WCHAR; typedef const WCHAR* LPCWSTR; typedef WCHAR* LPWSTR; typedef void* LPVOID; typedef const void* LPCVOID; typedef unsigned long COLORREF; typedef unsigned long long SIZE_T; typedef LRESULT (*WNDPROC)(HWND,UINT,WPARAM,LPARAM); typedef DWORD (*LPTHREAD_START_ROUTINE)(LPVOID);
struct POINT{LONG x,y;}; struct RECT{LONG left,top,right,bottom;}; struct PAINTSTRUCT{HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore; BOOL fIncUpdate; BYTE rgbReserved[32];};
struct MSG{HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; DWORD lPrivate;};
struct FILETIME{DWORD dwLowDateTime,dwHighDateTime;}; struct SYSTEMTIME{WORD wYear,wMonth,wDayOfWeek,wDay,wHour,wMinute,wSecond,wMilliseconds;};
struct WIN32_FIND_DATAW{DWORD dwFileAttributes;FILETIME ftCreationTime,ftLastAccessTime,ftLastWriteTime;DWORD nFileSizeHigh,nFileSizeLow,dwReserved0,dwReserved1;WCHAR cFileName[260];WCHAR cAlternateFileName[14];DWORD dwFileType,dwCreatorType;WORD wFinderFlags;};
struct WNDCLASSEXW{UINT cbSize; UINT style; WNDPROC lpfnWndProc; int cbClsExtra; int cbWndExtra; HINSTANCE hInstance; HICON hIcon; HCURSOR hCursor; HBRUSH hbrBackground; LPCWSTR lpszMenuName; LPCWSTR lpszClassName; HICON hIconSm;};
__declspec(dllimport) void __stdcall ExitProcess(UINT);
__declspec(dllimport) HINSTANCE __stdcall GetModuleHandleW(LPCWSTR);
__declspec(dllimport) HANDLE __stdcall CreateThread(LPVOID,SIZE_T,LPTHREAD_START_ROUTINE,LPVOID,DWORD,DWORD*);
__declspec(dllimport) void __stdcall Sleep(DWORD);
__declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE);
__declspec(dllimport) HANDLE __stdcall CreateFileW(LPCWSTR,DWORD,DWORD,LPVOID,DWORD,DWORD,HANDLE);
__declspec(dllimport) BOOL __stdcall ReadFile(HANDLE,LPVOID,DWORD,DWORD*,LPVOID);
__declspec(dllimport) BOOL __stdcall WriteFile(HANDLE,LPCVOID,DWORD,DWORD*,LPVOID);
__declspec(dllimport) BOOL __stdcall CreateDirectoryW(LPCWSTR,LPVOID);
__declspec(dllimport) DWORD __stdcall GetFileAttributesW(LPCWSTR);
__declspec(dllimport) ULONGLONG __stdcall GetTickCount64(void);
__declspec(dllimport) DWORD __stdcall GetModuleFileNameW(HINSTANCE,LPWSTR,DWORD);
__declspec(dllimport) BOOL __stdcall SetCurrentDirectoryW(LPCWSTR);
__declspec(dllimport) HANDLE __stdcall FindFirstFileW(LPCWSTR,WIN32_FIND_DATAW*);
__declspec(dllimport) BOOL __stdcall FindNextFileW(HANDLE,WIN32_FIND_DATAW*);
__declspec(dllimport) BOOL __stdcall FindClose(HANDLE);
__declspec(dllimport) BOOL __stdcall DeleteFileW(LPCWSTR);
__declspec(dllimport) BOOL __stdcall FileTimeToLocalFileTime(const FILETIME*,FILETIME*);
__declspec(dllimport) BOOL __stdcall FileTimeToSystemTime(const FILETIME*,SYSTEMTIME*);

__declspec(dllimport) WORD __stdcall RegisterClassExW(const WNDCLASSEXW*);
__declspec(dllimport) HWND __stdcall CreateWindowExW(DWORD,LPCWSTR,LPCWSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,LPVOID);
__declspec(dllimport) BOOL __stdcall ShowWindow(HWND,int);
__declspec(dllimport) BOOL __stdcall UpdateWindow(HWND);
__declspec(dllimport) int __stdcall GetMessageW(MSG*,HWND,UINT,UINT);
__declspec(dllimport) BOOL __stdcall TranslateMessage(const MSG*);
__declspec(dllimport) LRESULT __stdcall DispatchMessageW(const MSG*);
__declspec(dllimport) LRESULT __stdcall DefWindowProcW(HWND,UINT,WPARAM,LPARAM);
__declspec(dllimport) void __stdcall PostQuitMessage(int);
__declspec(dllimport) HCURSOR __stdcall LoadCursorW(HINSTANCE,LPCWSTR);
#define IDC_ARROW ((LPCWSTR)32512)
__declspec(dllimport) BOOL __stdcall InvalidateRect(HWND,const RECT*,BOOL);
__declspec(dllimport) HDC __stdcall BeginPaint(HWND,PAINTSTRUCT*);
__declspec(dllimport) BOOL __stdcall EndPaint(HWND,const PAINTSTRUCT*);
__declspec(dllimport) BOOL __stdcall GetClientRect(HWND,RECT*);
__declspec(dllimport) int __stdcall MessageBoxW(HWND,LPCWSTR,LPCWSTR,UINT);
__declspec(dllimport) int __stdcall FrameRect(HDC,const RECT*,HBRUSH);
__declspec(dllimport) BOOL __stdcall MessageBeep(UINT);
__declspec(dllimport) BOOL __stdcall SetTimer(HWND,ULONG_PTR,UINT,LPVOID);
__declspec(dllimport) BOOL __stdcall KillTimer(HWND,ULONG_PTR);
__declspec(dllimport) BOOL __stdcall PostMessageW(HWND,UINT,WPARAM,LPARAM);
__declspec(dllimport) HANDLE __stdcall LoadImageW(HINSTANCE,LPCWSTR,UINT,int,int,UINT);

__declspec(dllimport) HBRUSH __stdcall CreateSolidBrush(COLORREF);
__declspec(dllimport) int __stdcall FillRect(HDC,const RECT*,HBRUSH);
__declspec(dllimport) BOOL __stdcall DeleteObject(HGDIOBJ);
__declspec(dllimport) COLORREF __stdcall SetTextColor(HDC,COLORREF);
__declspec(dllimport) int __stdcall SetBkMode(HDC,int);
__declspec(dllimport) int __stdcall DrawTextW(HDC,LPCWSTR,int,RECT*,UINT);
__declspec(dllimport) HFONT __stdcall CreateFontW(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,LPCWSTR);
__declspec(dllimport) HGDIOBJ __stdcall SelectObject(HDC,HGDIOBJ);
__declspec(dllimport) HPEN __stdcall CreatePen(int,int,COLORREF);
__declspec(dllimport) BOOL __stdcall MoveToEx(HDC,int,int,POINT*);
__declspec(dllimport) BOOL __stdcall LineTo(HDC,int,int);
__declspec(dllimport) BOOL __stdcall Rectangle(HDC,int,int,int,int);
__declspec(dllimport) BOOL __stdcall RoundRect(HDC,int,int,int,int,int,int);
__declspec(dllimport) BOOL __stdcall Ellipse(HDC,int,int,int,int);
__declspec(dllimport) int __stdcall SetROP2(HDC,int);
__declspec(dllimport) HDC __stdcall CreateCompatibleDC(HDC);
__declspec(dllimport) HBITMAP __stdcall CreateCompatibleBitmap(HDC,int,int);
__declspec(dllimport) BOOL __stdcall DeleteDC(HDC);
__declspec(dllimport) BOOL __stdcall BitBlt(HDC,int,int,int,int,HDC,int,int,DWORD);
__declspec(dllimport) int __stdcall SaveDC(HDC);
__declspec(dllimport) BOOL __stdcall RestoreDC(HDC,int);
__declspec(dllimport) int __stdcall IntersectClipRect(HDC,int,int,int,int);
__declspec(dllimport) BOOL __stdcall TransparentBlt(HDC,int,int,int,int,HDC,int,int,int,int,UINT);

__declspec(dllimport) BOOL __stdcall PlaySoundW(LPCWSTR,HANDLE,DWORD);

typedef unsigned long long SOCKET;
struct SOCKADDR{unsigned short sa_family; char sa_data[14];};
struct SOCKADDR_IN{short sin_family; unsigned short sin_port; unsigned long sin_addr; char sin_zero[8];};
__declspec(dllimport) int __stdcall WSAStartup(WORD,LPVOID);
__declspec(dllimport) int __stdcall WSACleanup(void);
__declspec(dllimport) SOCKET __stdcall socket(int,int,int);
__declspec(dllimport) int __stdcall connect(SOCKET,const SOCKADDR*,int);
__declspec(dllimport) int __stdcall send(SOCKET,const char*,int,int);
__declspec(dllimport) int __stdcall recv(SOCKET,char*,int,int);
__declspec(dllimport) int __stdcall closesocket(SOCKET);
__declspec(dllimport) unsigned short __stdcall htons(unsigned short);
__declspec(dllimport) unsigned long __stdcall inet_addr(const char*);
}

extern "C" void* memcpy(void* d,const void* s,SIZE_T n){BYTE* dd=(BYTE*)d;const BYTE* ss=(const BYTE*)s;for(SIZE_T i=0;i<n;i++)dd[i]=ss[i];return d;}
extern "C" void* memset(void* d,int c,SIZE_T n){BYTE* dd=(BYTE*)d;for(SIZE_T i=0;i<n;i++)dd[i]=(BYTE)c;return d;}

#define CALLBACK __stdcall
#define WINAPI __stdcall
#define TRUE 1
#define FALSE 0
#define INVALID_HANDLE_VALUE ((HANDLE)(long long)-1)
#define GENERIC_READ 0x80000000u
#define GENERIC_WRITE 0x40000000u
#define FILE_SHARE_READ 0x00000001u
#define CREATE_ALWAYS 2u
#define OPEN_EXISTING 3u
#define FILE_ATTRIBUTE_NORMAL 0x80u
#define FILE_ATTRIBUTE_DIRECTORY 0x10u
#define INVALID_FILE_ATTRIBUTES 0xFFFFFFFFu
#define WM_DESTROY 0x0002u
#define WM_PAINT 0x000Fu
#define WM_ERASEBKGND 0x0014u
#define WM_MOUSEMOVE 0x0200u
#define WM_LBUTTONDOWN 0x0201u
#define WM_LBUTTONUP 0x0202u
#define WM_KEYDOWN 0x0100u
#define WM_KEYUP 0x0101u
#define WM_TIMER 0x0113u
#define WM_CLOSE 0x0010u
#define WM_APP 0x8000u
#define CS_HREDRAW 0x0002u
#define CS_VREDRAW 0x0001u
#define WS_OVERLAPPEDWINDOW 0x00CF0000u
#define WS_VISIBLE 0x10000000u
#define SW_SHOW 5
#define DT_LEFT 0x0000u
#define DT_CENTER 0x0001u
#define DT_RIGHT 0x0002u
#define DT_VCENTER 0x0004u
#define DT_SINGLELINE 0x0020u
#define DT_WORDBREAK 0x0010u
#define DT_NOPREFIX 0x0800u
#define TRANSPARENT 1
#define FW_NORMAL 400
#define FW_SEMIBOLD 600
#define FW_BOLD 700
#define DEFAULT_CHARSET 1
#define OUT_DEFAULT_PRECIS 0
#define CLIP_DEFAULT_PRECIS 0
#define CLEARTYPE_QUALITY 5
#define DEFAULT_PITCH 0
#define FF_DONTCARE 0
#define PS_SOLID 0
#define MB_OK 0
#define MB_ICONINFORMATION 0x40
#define MB_ICONERROR 0x10
#define MB_YESNO 0x04
#define IDYES 6
#define VK_LEFT 0x25
#define VK_UP 0x26
#define VK_RIGHT 0x27
#define VK_DOWN 0x28
#define VK_SHIFT 0x10
#define VK_SPACE 0x20
#define VK_ESCAPE 0x1B
#define SND_ASYNC 0x0001u
#define SND_FILENAME 0x00020000u
#define SND_LOOP 0x0008u
#define SND_NODEFAULT 0x0002u
#define SND_PURGE 0x0040u
#define SRCCOPY 0x00CC0020u
#define IMAGE_BITMAP 0u
#define LR_LOADFROMFILE 0x0010u
#define LR_CREATEDIBSECTION 0x2000u
#define AF_INET 2
#define SOCK_STREAM 1
#define IPPROTO_TCP 6
#define INVALID_SOCKET ((SOCKET)~0ull)
#define SOCKET_ERROR (-1)

static COLORREF RGBc(int r,int g,int b){return (COLORREF)((r)|((g)<<8)|((b)<<16));}
static int loWord(LPARAM p){return (int)(short)(p & 0xffff);} static int hiWord(LPARAM p){return (int)(short)((p>>16)&0xffff);} 
static int wlen(const WCHAR* s){int n=0; while(s&&s[n])++n; return n;} static void wcopy(WCHAR* d,const WCHAR* s,int cap){int i=0;if(cap<=0)return;for(;i<cap-1&&s&&s[i];++i)d[i]=s[i];d[i]=0;} static void wcat(WCHAR* d,const WCHAR* s,int cap){int n=wlen(d),i=0;for(;n<cap-1&&s&&s[i];++i)d[n++]=s[i];d[n]=0;}
static void appendInt(WCHAR* d,int v,int cap){WCHAR t[32];int n=0; if(v==0)t[n++]=L'0'; else {if(v<0){wcat(d,L"-",cap);v=-v;} WCHAR r[24];int k=0;while(v>0&&k<24){r[k++]=(WCHAR)(L'0'+v%10);v/=10;}while(k>0)t[n++]=r[--k];}t[n]=0;wcat(d,t,cap);} 
static bool wequal(const WCHAR* a,const WCHAR* b){int i=0;if(!a||!b)return false;while(a[i]&&b[i]){if(a[i]!=b[i])return false;i++;}return a[i]==b[i];}
static void append2(WCHAR* d,int v,int cap){if(v<10)wcat(d,L"0",cap);appendInt(d,v,cap);}
static void append4(WCHAR* d,int v,int cap){if(v<1000)wcat(d,L"0",cap);if(v<100)wcat(d,L"0",cap);if(v<10)wcat(d,L"0",cap);appendInt(d,v,cap);}
static int clampi(int v,int a,int b){return v<a?a:(v>b?b:v);} static int absi(int v){return v<0?-v:v;} static int maxi(int a,int b){return a>b?a:b;} static bool inside(int x,int y,const RECT& r){return x>=r.left&&x<r.right&&y>=r.top&&y<r.bottom;}

struct LegacyPlayerStateV1{
    int magic;
    int heroIndex,mapX,mapY;
    int level,hp,maxHp,exp,gold,attack;
    int potion,food,equip;
    int quest[3];
    int wins,losses,battles;
    int history[16],historyCount;
    int musicOn;
    int autosaveCount;
    int area,areaX,areaY;
    int interiorTask[6];
    int loot[6];
    int totalTaskDrops;
};
struct PlayerState{
    int magic;
    int heroIndex,mapX,mapY;
    int level,hp,maxHp,exp,gold,attack;
    int potion,food,equip;
    int quest[3];
    int wins,losses,battles;
    int history[16],historyCount;
    int musicOn;
    int autosaveCount;
    int area,areaX,areaY;
    int interiorTask[6];
    int loot[6];
    int totalTaskDrops;
    int chestMask[4];
    int monsterGoldDrops;
    int monsterEquipDrops;
};
struct BattleState{int active,enemyType,enemyHp,enemyMaxHp,enemyAtk,guard,turn,finished,won;};
struct ArenaEnemy{
    int alive,type,hp,maxHp,atk,x,y,attackCooldown,flashTicks,attackFxTicks;
    int aiState,stateTicks,targetX,targetY,hitLocked;
};
struct ArenaProjectile{
    int active,type,x,y,vx,vy,ticks,damage,radius;
};
struct DamagePopup{
    int active,x,y,value,ticks,heal;
};
struct ArenaDropFx{
    int active,x,y,type,value,ticks;
};
struct ArenaState{
    int active,enemyType,enemyCount,aliveCount;
    ArenaEnemy enemy[18];
    ArenaProjectile projectile[72];
    int attackCooldown,blastCooldown,dashCooldown;
    int effectTicks,effectType,effectX,effectY;
    int playerHitFlashTicks,result,shieldTicks;
    DamagePopup popup[48];
    ArenaDropFx dropFx[36];
};
struct MiniGameState{
    int active,taskIndex,mode,itemCount,dragged,mouseX,mouseY,offsetX,offsetY,mistakes;
    int itemX[4],itemY[4],placed[4],targetForItem[4];
    int seqProgress,seqOrder[4];
    int timingPos,timingDir,timingHits,timingTargetStart,timingTargetEnd;
};
struct DialogueState{int active,npcIndex,lineIndex;};
struct TreasureChest{int x,y,tier,collected,rewardType,rewardId,rewardAmount;};

enum SpriteAnim{SPR_IDLE,SPR_WALK,SPR_RUN,SPR_ATTACK,SPR_HURT,SPR_ANIM_COUNT};
struct PlayerSpriteSet{HBITMAP right[SPR_ANIM_COUNT];HBITMAP left[SPR_ANIM_COUNT];};
struct NpcSpriteSet{HBITMAP idle;HBITMAP dialogue;};

enum Screen{SCR_MENU,SCR_LOAD,SCR_MAP,SCR_DORM,SCR_LIBRARY,SCR_ARENA_LEVELS,SCR_ARENA,SCR_INVENTORY,SCR_WAREHOUSE,SCR_SHOP,SCR_QUESTS,SCR_ANALYTICS,SCR_NETWORK};
struct SaveEntry{WCHAR path[300];WCHAR fileName[260];WCHAR timestamp[40];FILETIME writeTime;int valid,heroIndex,level,area,gold;};
struct TaskPoint{int x,y,questIndex;const WCHAR* name;const WCHAR* npc;};
struct InteriorTaskPoint{int x,y,stateIndex;const WCHAR* name;const WCHAR* npc;};
struct NpcDef{Screen screen;int x,y;const WCHAR* name;const WCHAR* role;const WCHAR* line1;const WCHAR* line2;const WCHAR* line3;};
struct ChestDef{Screen screen;int x,y,type;const WCHAR* name;};

static PlayerState gPlayer{}; static BattleState gBattle{}; static ArenaState gArena{}; static MiniGameState gMini{}; static DialogueState gDialogue{}; static TreasureChest gChests[6]{}; static int gChestCount=0; static int gChestRespawnTimer=0; static Screen gScreen=SCR_MENU;
static WCHAR gBgmPath[520]=L""; static int gBgmAvailable=0; static int gBgmPlaying=0;
static SaveEntry gSaveEntries[32]{}; static int gSaveCount=0,gSavePage=0; static WCHAR gCurrentSavePath[300]=L"";
static PlayerSpriteSet gPlayerSprites[3]{}; static NpcSpriteSet gNpcSprites[3]{};
static HBITMAP gChestSprites[4][2]{}; static HBITMAP gCoinSprite=0; static int gSpriteAssetsLoaded=0;

// 前置声明：读取旧存档时需要立即检测并修复被卡在碰撞物内部的角色坐标。
static bool blockedAreaPosition(Screen sc,int x,int y);
static void repairAreaPosition(Screen sc);
static bool playBgm(); static void stopBgm(); static void initArenaEnemy(); static void drawArenaDropFx(HDC dc);
static HWND gHwnd=0; static volatile int gRunning=1;
static WCHAR gToast[180]=L"欢迎来到校园 RPG"; static int gToastTicks=0;
static int gSelectedHero=0; static int gArenaStage=1,gArenaStagePage=0;
static WCHAR gNetStatus[300]=L"尚未连接本地排行榜服务器";
static int gMapX=600,gMapY=760,gMapFacing=2,gMapPulse=0,gLastNearTask=-1,gLastNearNpc=-1;
static int gAreaX=1000,gAreaY=1140,gAreaFacing=3,gLastNearInteriorTask=-1;
static bool gKeys[256]{};

// 大地图世界尺寸。角色坐标始终使用世界坐标，镜头只负责把世界转换到屏幕。
static const int MAP_WORLD_W=2600,MAP_WORLD_H=1600;
static const int DORM_WORLD_W=2000,DORM_WORLD_H=1300;
static const int LIB_WORLD_W=2400,LIB_WORLD_H=1500;
static const int ARENA_WORLD_W=2200,ARENA_WORLD_H=1400;
static const int ARENA_MAX_ENEMIES=18;
static const int ARENA_MAX_STAGE=99;
static const int ARENA_LEVELS_PER_PAGE=9;
static const int ARENA_PROGRESS_SHIFT=24;
static const int ARENA_PROGRESS_MASK=(0x7F<<ARENA_PROGRESS_SHIFT);
// 图书馆安全入口点：旧版的 (1200,1360) 落在底部书架碰撞区内，会导致角色四个方向都无法移动。
static const int LIB_ENTRY_X=1200,LIB_ENTRY_Y=1415;
static const int MAP_VIEW_L=245,MAP_VIEW_T=160,MAP_VIEW_R=1245,MAP_VIEW_B=650;
static const int AREA_VIEW_L=40,AREA_VIEW_T=160,AREA_VIEW_R=1240,AREA_VIEW_B=650;

static const TaskPoint kTaskPoints[3]={
    {900,690,0,L"新生试炼",L"热心学长"},
    {1600,740,1,L"校园勇者",L"社团负责人"},
    {1960,780,2,L"期末终结者",L"竞技场教练"}
};
static const int TASKS_PER_SCENE=20;
static const int kDormTaskSpots[TASKS_PER_SCENE][2]={
    {180,360},{650,520},{1420,520},{1750,650},{1500,850},{1000,900},{420,640},{1160,480},{1820,360},{1030,1140},
    {190,620},{620,720},{1420,720},{1860,720},{420,1020},{980,1040},{1160,1050},{1800,1220},{250,480},{1500,1210}
};
static const int kLibraryTaskSpots[TASKS_PER_SCENE][2]={
    {390,320},{740,320},{1090,320},{1440,320},{1790,320},{2110,620},{1940,620},{1590,1180},{1240,1180},{890,1180},
    {540,1180},{190,620},{390,620},{740,620},{1480,620},{1590,620},{1790,620},{2280,620},{190,1410},{1300,1410}
};

static const NpcDef kNpcs[12]={
    {SCR_MAP,760,760,L"门卫老师",L"校园值班老师",L"第一次来校园吧？沿着主干道走，宿舍、图书馆和竞技场都能到。",L"地图很大，按住 Shift 可以奔跑。遇到发光任务贴纸或人物时记得按 E。",L"别只顾着战斗，任务掉落的材料还能放进仓库，拿去商店卖金币。"},
    {SCR_MAP,1110,900,L"摄影社学姐",L"校园摄影社",L"中央广场和镜湖附近光线最好，我常在这里取景。",L"你完成的任务越多，地图里会不断刷出新的任务点。",L"以后等级高了再来竞技场，怪兽数量和攻击力都会明显增加。"},
    {SCR_MAP,1810,760,L"跑步社阿哲",L"跑步社成员",L"我每天绕校园主路跑三圈。这里的支路很多，不妨自己探索。",L"按住 Shift 冲刺时速度更快，镜头会自动跟随人物。",L"竞技场里的怪兽也会追着你跑，走位可比站着硬打重要多了。"},
    {SCR_MAP,1490,1110,L"湖边研究生",L"科研助理",L"做研究和打怪一样，都要一点一点积累经验。",L"图书馆里有二十种学习任务轮换，每次内容都不一样。",L"遇到不会的任务别急，先看清说明，再按提示完成操作。"},
    {SCR_DORM,420,520,L"室友小周",L"同寝室友",L"最近宿舍事情特别多，你跑图时会看到新的任务贴纸。",L"宿舍任务一共有二十种，完成第 20 个后会从第 1 个重新循环。",L"每次任务的物品、顺序或节奏内容都不同，掉落也会自动进入仓库。"},
    {SCR_DORM,1550,700,L"生活委员",L"宿舍管理协助",L"公共区域最容易乱，看到任务贴纸就顺手帮忙处理一下吧。",L"有些任务要拖拽，有些要按顺序操作，还有些要看准节奏。",L"连续完成任务会获得经验、金币和材料，偶尔还有额外补给。"},
    {SCR_DORM,1880,500,L"宿管老师",L"宿舍管理员",L"安全检查可不能马虎，插线板、门锁和电器都要按规则处理。",L"宿舍里的任务不会做完就消失，而是会在别的位置继续刷新。",L"做满一轮二十个任务后，再来一轮，奖励还会随着循环次数慢慢提高。"},
    {SCR_DORM,1250,1140,L"社团宣传员",L"校园活动志愿者",L"今晚有活动，我正在整理海报、音箱和签到用品。",L"和地图里的 NPC 聊聊，有时能提前知道任务内容和玩法提示。",L"你继续探索吧，我会一直待在这里，有空再来聊。"},
    {SCR_LIBRARY,2240,80,L"图书管理员",L"借阅服务台",L"图书馆不只是借书，分类、修复、盘点和上架都需要人手。",L"这里也有二十种不同任务，完成后下一个任务会换位置出现。",L"任务掉落的古籍、笔记和纪念品可以在仓库查看价值。"},
    {SCR_LIBRARY,760,1400,L"学习委员",L"学习互助组",L"我在准备期末复习资料，你也可以通过任务快速积累经验。",L"顺序任务要按提示一步一步来，点错会重新开始。",L"升级后最大生命和攻击都会成长，去竞技场时会更有底气。"},
    {SCR_LIBRARY,1050,1180,L"研究助理",L"数据库检索区",L"检索资料时，关键词、作者、年份和主题都很重要。",L"节奏任务看起来简单，但要等指针进入绿色区域再操作。",L"完成一轮任务后内容会循环，不过每一轮奖励会根据进度有所提升。"},
    {SCR_LIBRARY,1700,1410,L"交换生艾米",L"外文资料区",L"Hello！我正在整理外文文献。这里有很多不同类型的学习任务。",L"靠近人物按 E 就能聊天，按 E 或空格继续对话，ESC 可以结束。",L"祝你在校园里升级顺利，也别忘了去商店把不需要的材料卖掉。"}
};

static const ChestDef kChests[12]={
    {SCR_MAP,920,850,0,L"木制补给箱"},{SCR_MAP,1420,900,1,L"银纹宝箱"},{SCR_MAP,2360,1420,2,L"黄金宝箱"},{SCR_MAP,260,1080,3,L"秘法宝箱"},
    {SCR_DORM,930,180,0,L"床底木箱"},{SCR_DORM,80,1180,1,L"宿舍银箱"},{SCR_DORM,1530,80,2,L"值日黄金箱"},
    {SCR_LIBRARY,80,1030,0,L"旧书木箱"},{SCR_LIBRARY,1130,780,1,L"馆藏银箱"},{SCR_LIBRARY,2330,1080,3,L"古籍秘法箱"},
    {SCR_ARENA,350,270,1,L"竞技补给箱"},{SCR_ARENA,2060,1160,2,L"冠军黄金箱"}
};
static const int CHEST_COUNT=12;

static int taskModeForIndex(int taskIndex);
static const WCHAR* taskTitleForIndex(int taskIndex);
static const WCHAR* taskNpcForIndex(int taskIndex);
static const WCHAR* taskItemNameForIndex(int taskIndex,int item);
static const WCHAR* taskTargetNameForIndex(int taskIndex,int item);

static const WCHAR* kPlayerSpritePathR[3][SPR_ANIM_COUNT]={
    {L"assets\\sprites\\player\\hero1_idle_r.bmp",L"assets\\sprites\\player\\hero1_walk_r.bmp",L"assets\\sprites\\player\\hero1_run_r.bmp",L"assets\\sprites\\player\\hero1_attack1_r.bmp",L"assets\\sprites\\player\\hero1_hurt_r.bmp"},
    {L"assets\\sprites\\player\\hero2_idle_r.bmp",L"assets\\sprites\\player\\hero2_walk_r.bmp",L"assets\\sprites\\player\\hero2_run_r.bmp",L"assets\\sprites\\player\\hero2_attack1_r.bmp",L"assets\\sprites\\player\\hero2_hurt_r.bmp"},
    {L"assets\\sprites\\player\\hero3_idle_r.bmp",L"assets\\sprites\\player\\hero3_walk_r.bmp",L"assets\\sprites\\player\\hero3_run_r.bmp",L"assets\\sprites\\player\\hero3_attack1_r.bmp",L"assets\\sprites\\player\\hero3_hurt_r.bmp"}
};
static const WCHAR* kPlayerSpritePathL[3][SPR_ANIM_COUNT]={
    {L"assets\\sprites\\player\\hero1_idle_l.bmp",L"assets\\sprites\\player\\hero1_walk_l.bmp",L"assets\\sprites\\player\\hero1_run_l.bmp",L"assets\\sprites\\player\\hero1_attack1_l.bmp",L"assets\\sprites\\player\\hero1_hurt_l.bmp"},
    {L"assets\\sprites\\player\\hero2_idle_l.bmp",L"assets\\sprites\\player\\hero2_walk_l.bmp",L"assets\\sprites\\player\\hero2_run_l.bmp",L"assets\\sprites\\player\\hero2_attack1_l.bmp",L"assets\\sprites\\player\\hero2_hurt_l.bmp"},
    {L"assets\\sprites\\player\\hero3_idle_l.bmp",L"assets\\sprites\\player\\hero3_walk_l.bmp",L"assets\\sprites\\player\\hero3_run_l.bmp",L"assets\\sprites\\player\\hero3_attack1_l.bmp",L"assets\\sprites\\player\\hero3_hurt_l.bmp"}
};
static const WCHAR* kNpcIdlePaths[3]={L"assets\\sprites\\npc\\girl1_idle.bmp",L"assets\\sprites\\npc\\girl2_idle.bmp",L"assets\\sprites\\npc\\girl3_idle.bmp"};
static const WCHAR* kNpcDialoguePaths[3]={L"assets\\sprites\\npc\\girl1_dialogue.bmp",L"assets\\sprites\\npc\\girl2_dialogue.bmp",L"assets\\sprites\\npc\\girl3_dialogue.bmp"};
static const WCHAR* kChestSpritePaths[4][2]={
    {L"assets\\ui\\chests\\wood_closed.bmp",L"assets\\ui\\chests\\wood_open.bmp"},
    {L"assets\\ui\\chests\\silver_closed.bmp",L"assets\\ui\\chests\\silver_open.bmp"},
    {L"assets\\ui\\chests\\gold_closed.bmp",L"assets\\ui\\chests\\gold_open.bmp"},
    {L"assets\\ui\\chests\\magic_closed.bmp",L"assets\\ui\\chests\\magic_open.bmp"}
};
static const WCHAR* kCoinSpritePath=L"assets\\ui\\coin.bmp";
static const int kAnimFrameCount[SPR_ANIM_COUNT]={4,6,6,6,4};
// NPC 精灵表的实际帧数并不相同。旧版固定按 9/11 帧循环，
// Girl_2 和 Girl_3 会周期性访问到图像范围外，TransparentBlt 失败后显示“贴纸缺失”，因此产生闪烁。
static const int kNpcIdleFrameCount[3]={9,7,6};
static const int kNpcDialogueFrameCount[3]={11,6,5};

static HBITMAP loadSpriteBitmap(const WCHAR* path){return (HBITMAP)LoadImageW(0,path,IMAGE_BITMAP,0,0,LR_LOADFROMFILE|LR_CREATEDIBSECTION);}
static void loadSpriteAssets(){
    gSpriteAssetsLoaded=0;
    for(int h=0;h<3;h++)for(int a=0;a<SPR_ANIM_COUNT;a++){
        gPlayerSprites[h].right[a]=loadSpriteBitmap(kPlayerSpritePathR[h][a]);
        gPlayerSprites[h].left[a]=loadSpriteBitmap(kPlayerSpritePathL[h][a]);
        if(gPlayerSprites[h].right[a]&&gPlayerSprites[h].left[a])gSpriteAssetsLoaded++;
    }
    for(int i=0;i<3;i++){
        gNpcSprites[i].idle=loadSpriteBitmap(kNpcIdlePaths[i]);
        gNpcSprites[i].dialogue=loadSpriteBitmap(kNpcDialoguePaths[i]);
        if(gNpcSprites[i].idle&&gNpcSprites[i].dialogue)gSpriteAssetsLoaded++;
    }
    for(int t=0;t<4;t++)for(int st=0;st<2;st++){
        gChestSprites[t][st]=loadSpriteBitmap(kChestSpritePaths[t][st]);
        if(gChestSprites[t][st])gSpriteAssetsLoaded++;
    }
    gCoinSprite=loadSpriteBitmap(kCoinSpritePath);
    if(gCoinSprite)gSpriteAssetsLoaded++;
}
static void freeSpriteAssets(){
    for(int h=0;h<3;h++)for(int a=0;a<SPR_ANIM_COUNT;a++){
        if(gPlayerSprites[h].right[a]){DeleteObject(gPlayerSprites[h].right[a]);gPlayerSprites[h].right[a]=0;}
        if(gPlayerSprites[h].left[a]){DeleteObject(gPlayerSprites[h].left[a]);gPlayerSprites[h].left[a]=0;}
    }
    for(int i=0;i<3;i++){
        if(gNpcSprites[i].idle){DeleteObject(gNpcSprites[i].idle);gNpcSprites[i].idle=0;}
        if(gNpcSprites[i].dialogue){DeleteObject(gNpcSprites[i].dialogue);gNpcSprites[i].dialogue=0;}
    }
    for(int t=0;t<4;t++)for(int st=0;st<2;st++)if(gChestSprites[t][st]){DeleteObject(gChestSprites[t][st]);gChestSprites[t][st]=0;}
    if(gCoinSprite){DeleteObject(gCoinSprite);gCoinSprite=0;}
}
static bool drawSpriteFrame(HDC dc,HBITMAP bmp,int srcFrameW,int srcFrameH,int frame,int dstX,int dstY,int dstW,int dstH){
    if(!bmp)return false;HDC src=CreateCompatibleDC(dc);if(!src)return false;HGDIOBJ old=SelectObject(src,bmp);
    BOOL ok=TransparentBlt(dc,dstX,dstY,dstW,dstH,src,frame*srcFrameW,0,srcFrameW,srcFrameH,(UINT)RGBc(255,0,255));
    SelectObject(src,old);DeleteDC(src);return ok!=0;
}
static bool drawBitmapAsset(HDC dc,HBITMAP bmp,int srcW,int srcH,int dstX,int dstY,int dstW,int dstH){
    if(!bmp)return false;HDC src=CreateCompatibleDC(dc);if(!src)return false;HGDIOBJ old=SelectObject(src,bmp);
    BOOL ok=TransparentBlt(dc,dstX,dstY,dstW,dstH,src,0,0,srcW,srcH,(UINT)RGBc(255,0,255));
    SelectObject(src,old);DeleteDC(src);return ok!=0;
}
static bool movementKeyDown(){return gKeys['W']||gKeys['A']||gKeys['S']||gKeys['D']||gKeys[VK_LEFT]||gKeys[VK_RIGHT]||gKeys[VK_UP]||gKeys[VK_DOWN];}
static int currentPlayerAnim(){
    if(gScreen==SCR_ARENA&&gArena.playerHitFlashTicks>0)return SPR_HURT;
    if(gScreen==SCR_ARENA&&gArena.effectTicks>0&&gArena.effectType!=6&&gArena.effectType!=9)return SPR_ATTACK;
    if(movementKeyDown())return gKeys[VK_SHIFT]?SPR_RUN:SPR_WALK;
    return SPR_IDLE;
}
static HFONT gFontTitle=0,gFontH1=0,gFontBody=0,gFontSmall=0;

static const WCHAR* kHeroNames[3]={L"林风",L"星璃",L"机甲学霸"};
static const WCHAR* kHeroRoles[3]={L"近战剑士",L"远程法师",L"重装机甲"};
static const WCHAR* kHeroSkillNames[3][3]={
    {L"疾风斩",L"剑刃风暴",L"瞬步连斩"},
    {L"星光弹",L"星辰爆破",L"星界闪现"},
    {L"机甲重拳",L"电磁贯穿炮",L"能量护盾"}
};
static const WCHAR* kHeroSkillDesc[3][3]={
    {L"J · 近距离快速斩击，适合追击单个目标",L"K · 旋转剑刃攻击周围多只怪兽",L"L · 向前突进并斩击落点附近敌人"},
    {L"J · 发射远程星光弹，安全消耗目标",L"K · 指定区域爆炸，对周围怪兽造成范围伤害",L"L · 长距离闪现，并在落点造成伤害与少量恢复"},
    {L"J · 近距离重拳，单次伤害高",L"K · 发射直线贯穿炮，可命中同一路径多个敌人",L"L · 开启能量护盾，持续时间内大幅降低受伤"}
};
static const int kEnemyHp[3]={85,140,220}; static const int kEnemyAtk[3]={12,19,28};

static int arenaUnlockedStage(){
    int stage=(gPlayer.chestMask[3]&ARENA_PROGRESS_MASK)>>ARENA_PROGRESS_SHIFT;
    return clampi(stage<1?1:stage,1,ARENA_MAX_STAGE);
}
static void setArenaUnlockedStage(int stage){
    stage=clampi(stage,1,ARENA_MAX_STAGE);
    gPlayer.chestMask[3]=(gPlayer.chestMask[3]&~ARENA_PROGRESS_MASK)|(stage<<ARENA_PROGRESS_SHIFT);
}
static void arenaStageComposition(int stage,int count[3]){
    count[0]=count[1]=count[2]=0;stage=clampi(stage,1,ARENA_MAX_STAGE);
    if(stage<=3){count[stage-1]=1;return;}
    if(stage==4){count[0]=count[1]=count[2]=1;return;}
    if(stage==5){count[0]=2;count[1]=1;count[2]=1;return;}
    if(stage==6){count[0]=1;count[1]=2;count[2]=1;return;}
    if(stage==7){count[0]=1;count[1]=1;count[2]=2;return;}
    if(stage==8){count[0]=2;count[1]=2;count[2]=1;return;}
    if(stage==9){count[0]=1;count[1]=2;count[2]=2;return;}
    count[0]=count[1]=count[2]=2;
    int extra=stage-10;if(extra>12)extra=12;
    for(int i=0;i<extra;i++)count[i%3]++;
}
static int arenaStageEnemyCount(int stage){int c[3];arenaStageComposition(stage,c);return c[0]+c[1]+c[2];}
static int arenaStageAttackBonus(int stage){
    stage=clampi(stage,1,ARENA_MAX_STAGE);
    if(stage<=22)return stage-1;
    return 21+(stage-22)*3;
}
static int arenaStageHighestType(int stage){int c[3];arenaStageComposition(stage,c);return c[2]>0?2:(c[1]>0?1:0);}
static RECT arenaStageCardRect(int slot){int col=slot%3,row=slot/3;RECT r{70+col*405,210+row*125,430+col*405,315+row*125};return r;}

static const WCHAR* kLootNames[6]={L"旧课本残页",L"校园纪念章",L"电子零件",L"学术笔记",L"星辉矿石",L"稀有古籍"};
static const WCHAR* kLootDesc[6]={L"宿舍与学习任务常见掉落",L"校园活动留下的纪念物",L"可回收的精密电子部件",L"高价值学习资料",L"竞技能量凝结成的矿石",L"极少出现的高价值藏品"};
static const int kLootValues[6]={18,30,45,65,90,140};

static void setToast(const WCHAR* s){wcopy(gToast,s,180);gToastTicks=180; if(gHwnd)InvalidateRect(gHwnd,0,FALSE);}
static void spawnTreasureChests(){gChestCount=0;gChestRespawnTimer=0;int count=4+(gMapPulse%3);for(int attempt=0;attempt<120&&gChestCount<count;attempt++){int cx=120+(attempt*317+137)%2380,cy=70+(attempt*211+83)%1500;bool blocked=false;if(cx>280&&cx<740&&cy>250&&cy<585)blocked=true;if(cx>1240&&cx<1760&&cy>230&&cy<600)blocked=true;if(cx>1880&&cx<2480&&cy>920&&cy<1390)blocked=true;int dlx=cx-1090,dly=cy-1185;if(dlx*dlx/(430*430)+dly*dly/(370*370)<1)blocked=true;if(blocked)continue;TreasureChest& ch=gChests[gChestCount];ch.x=cx;ch.y=cy;ch.collected=0;int r=((cx*7+cy*13+attempt*31)%100);if(r<50){ch.tier=0;if(r<25){ch.rewardType=0;ch.rewardId=0;ch.rewardAmount=30+(gMapPulse%21);}else{ch.rewardType=1;ch.rewardId=0;ch.rewardAmount=1;}}else if(r<82){ch.tier=1;if(r<66){ch.rewardType=1;ch.rewardId=1+(attempt%3);ch.rewardAmount=1+(attempt%3);}else{ch.rewardType=2;ch.rewardId=0;ch.rewardAmount=1;}}else{ch.tier=2;if(r<90){ch.rewardType=1;ch.rewardId=3+(attempt%3);ch.rewardAmount=1;}else if(r<96){ch.rewardType=2;ch.rewardId=1;ch.rewardAmount=1;}else{ch.rewardType=0;ch.rewardId=0;ch.rewardAmount=70+(gMapPulse%51);}}gChestCount++;}}
static int chestNearPlayer(){int px=gPlayer.mapX,py=gPlayer.mapY,best=-1,bestD=70*70;for(int i=0;i<gChestCount;i++){if(gChests[i].collected)continue;int dx=px-gChests[i].x,dy=py-gChests[i].y,d=dx*dx+dy*dy;if(d<=bestD){best=i;bestD=d;}}return best;}
static void collectChest(int ci){if(ci<0||ci>=gChestCount||gChests[ci].collected)return;TreasureChest& ch=gChests[ci];ch.collected=1;WCHAR b[220];wcopy(b,L"获得宝箱奖励：",220);if(ch.rewardType==0){gPlayer.gold+=ch.rewardAmount;appendInt(b,ch.rewardAmount,220);wcat(b,L" 金币",220);}else if(ch.rewardType==1){gPlayer.loot[ch.rewardId]+=ch.rewardAmount;gPlayer.totalTaskDrops+=ch.rewardAmount;wcat(b,kLootNames[ch.rewardId],220);wcat(b,L" x",220);appendInt(b,ch.rewardAmount,220);}else{if(ch.rewardId==0){gPlayer.potion+=ch.rewardAmount;wcat(b,L"治疗药水",220);}else if(ch.rewardId==1){gPlayer.food+=ch.rewardAmount;wcat(b,L"能量便当",220);}else{gPlayer.equip+=ch.rewardAmount;wcat(b,L"强化装备",220);}wcat(b,L" x",220);appendInt(b,ch.rewardAmount,220);}setToast(b);}
 
static void initNewGame(){
    gCurrentSavePath[0]=0;
    gPlayer.magic=0x43525049; gPlayer.heroIndex=gSelectedHero; gPlayer.mapX=600; gPlayer.mapY=760; gPlayer.level=1; gPlayer.exp=0; gPlayer.gold=200; gPlayer.potion=3; gPlayer.food=2; gPlayer.equip=0; gPlayer.wins=0; gPlayer.losses=0; gPlayer.battles=0; gPlayer.historyCount=1;gPlayer.history[0]=100;gPlayer.musicOn=1;gPlayer.autosaveCount=0;
    gPlayer.area=0;gPlayer.areaX=1000;gPlayer.areaY=1140;for(int i=0;i<6;i++){gPlayer.interiorTask[i]=0;gPlayer.loot[i]=0;}gPlayer.totalTaskDrops=0;for(int i=0;i<4;i++)gPlayer.chestMask[i]=0;setArenaUnlockedStage(1);gPlayer.monsterGoldDrops=0;gPlayer.monsterEquipDrops=0;
    if(gSelectedHero==0){gPlayer.maxHp=120;gPlayer.attack=18;} else if(gSelectedHero==1){gPlayer.maxHp=100;gPlayer.attack=24;gPlayer.gold=150;} else {gPlayer.maxHp=150;gPlayer.attack=16;}
    gPlayer.hp=gPlayer.maxHp; gPlayer.quest[0]=gPlayer.quest[1]=gPlayer.quest[2]=0;
}
static void ensureDir(){CreateDirectoryW(L"data",0);} 
static int compareFileTimeDesc(const FILETIME& a,const FILETIME& b){if(a.dwHighDateTime>b.dwHighDateTime)return -1;if(a.dwHighDateTime<b.dwHighDateTime)return 1;if(a.dwLowDateTime>b.dwLowDateTime)return -1;if(a.dwLowDateTime<b.dwLowDateTime)return 1;return 0;}
static void formatSaveTime(const FILETIME& ft,WCHAR* out,int cap){FILETIME local{};SYSTEMTIME st{};if(FileTimeToLocalFileTime(&ft,&local)&&FileTimeToSystemTime(&local,&st)){out[0]=0;append4(out,st.wYear,cap);wcat(out,L"-",cap);append2(out,st.wMonth,cap);wcat(out,L"-",cap);append2(out,st.wDay,cap);wcat(out,L"  ",cap);append2(out,st.wHour,cap);wcat(out,L":",cap);append2(out,st.wMinute,cap);}else wcopy(out,L"时间未知",cap);}
static bool readPlayerFile(const WCHAR* path,PlayerState& p){memset(&p,0,sizeof(p));HANDLE h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);if(h==INVALID_HANDLE_VALUE)return false;DWORD r=0;BOOL ok=ReadFile(h,&p,(DWORD)sizeof(p),&r,0);CloseHandle(h);if(!ok||p.magic!=0x43525049)return false;if(r==sizeof(p))return true;if(r==sizeof(LegacyPlayerStateV1)){for(int i=0;i<4;i++)p.chestMask[i]=0;p.monsterGoldDrops=0;p.monsterEquipDrops=0;return true;}return false;}
static void scanSaveDirectory(){ensureDir();gSaveCount=0;WIN32_FIND_DATAW fd{};HANDLE f=FindFirstFileW(L"data\\*.dat",&fd);if(f!=INVALID_HANDLE_VALUE){do{if(!(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)&&gSaveCount<32){SaveEntry& e=gSaveEntries[gSaveCount++];memset(&e,0,sizeof(e));wcopy(e.fileName,fd.cFileName,260);wcopy(e.path,L"data\\",300);wcat(e.path,fd.cFileName,300);e.writeTime=fd.ftLastWriteTime;formatSaveTime(fd.ftLastWriteTime,e.timestamp,40);PlayerState p{};e.valid=readPlayerFile(e.path,p)?1:0;if(e.valid){e.heroIndex=clampi(p.heroIndex,0,2);e.level=maxi(1,p.level);e.area=clampi(p.area,0,3);e.gold=maxi(0,p.gold);}else{e.heroIndex=-1;e.level=0;e.area=0;e.gold=0;}}}while(FindNextFileW(f,&fd));FindClose(f);}for(int i=0;i<gSaveCount;i++)for(int j=i+1;j<gSaveCount;j++)if(compareFileTimeDesc(gSaveEntries[i].writeTime,gSaveEntries[j].writeTime)>0){SaveEntry t=gSaveEntries[i];gSaveEntries[i]=gSaveEntries[j];gSaveEntries[j]=t;}int pages=(gSaveCount+5)/6;if(pages<1)pages=1;gSavePage=clampi(gSavePage,0,pages-1);}
static void createNewSavePath(){ensureDir();ULONGLONG seed=GetTickCount64()%1000000000ull;for(int i=0;i<100;i++){WCHAR p[300]=L"data\\save_";appendInt(p,(int)seed,300);if(i>0){wcat(p,L"_",300);appendInt(p,i,300);}wcat(p,L".dat",300);if(GetFileAttributesW(p)==INVALID_FILE_ATTRIBUTES){wcopy(gCurrentSavePath,p,300);return;}}wcopy(gCurrentSavePath,L"data\\standalone_save.dat",300);}
static void saveGame(){if(gPlayer.magic!=0x43525049)return;ensureDir();if(!gCurrentSavePath[0])createNewSavePath();gPlayer.heroIndex=gSelectedHero;gPlayer.mapX=gMapX;gPlayer.mapY=gMapY;gPlayer.areaX=gAreaX;gPlayer.areaY=gAreaY;gPlayer.autosaveCount++;HANDLE h=CreateFileW(gCurrentSavePath,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);if(h!=INVALID_HANDLE_VALUE){DWORD w=0;WriteFile(h,&gPlayer,(DWORD)sizeof(gPlayer),&w,0);CloseHandle(h);}}
static bool loadGameFromPath(const WCHAR* path){PlayerState p{};if(!readPlayerFile(path,p))return false;gPlayer=p;wcopy(gCurrentSavePath,path,300);gSelectedHero=clampi(p.heroIndex,0,2);gMapX=clampi(p.mapX,30,MAP_WORLD_W-30);gMapY=clampi(p.mapY,40,MAP_WORLD_H-40);if(p.area==1){gAreaX=clampi(p.areaX,30,DORM_WORLD_W-30);gAreaY=clampi(p.areaY,42,DORM_WORLD_H-35);repairAreaPosition(SCR_DORM);}else if(p.area==2){gAreaX=clampi(p.areaX,30,LIB_WORLD_W-30);gAreaY=clampi(p.areaY,42,LIB_WORLD_H-35);repairAreaPosition(SCR_LIBRARY);}else if(p.area==3){gAreaX=clampi(p.areaX,30,ARENA_WORLD_W-30);gAreaY=clampi(p.areaY,42,ARENA_WORLD_H-35);repairAreaPosition(SCR_ARENA);}else{gAreaX=1000;gAreaY=1140;}
    bool oldHistory=gPlayer.historyCount>0;for(int i=0;i<gPlayer.historyCount&&i<16;i++)if(gPlayer.history[i]>=100)oldHistory=false;
    if(oldHistory)for(int i=0;i<gPlayer.historyCount&&i<16;i++)gPlayer.history[i]*=100;
    if(gPlayer.historyCount<=0){gPlayer.historyCount=1;gPlayer.history[0]=gPlayer.level*100+gPlayer.exp;}
    const int cycleSlots[3]={1,2,4};for(int i=0;i<3;i++)if(gPlayer.quest[i]==3){if(gPlayer.interiorTask[cycleSlots[i]]<1)gPlayer.interiorTask[cycleSlots[i]]=1;gPlayer.quest[i]=1;}
    if(((gPlayer.chestMask[3]&ARENA_PROGRESS_MASK)>>ARENA_PROGRESS_SHIFT)<1)setArenaUnlockedStage(clampi(gPlayer.wins+1,1,ARENA_MAX_STAGE));
    return true;}
static void enterLoadedGame(){gLastNearTask=-1;gLastNearInteriorTask=-1;gLastNearNpc=-1;gDialogue.active=0;if(gPlayer.musicOn)playBgm();else stopBgm();if(gPlayer.area==1)gScreen=SCR_DORM;else if(gPlayer.area==2)gScreen=SCR_LIBRARY;else if(gPlayer.area==3){gArenaStage=arenaUnlockedStage();gArenaStagePage=(gArenaStage-1)/ARENA_LEVELS_PER_PAGE;gScreen=SCR_ARENA_LEVELS;}else gScreen=SCR_MAP;setToast(L"存档读取成功");}
static bool playBgm(){
    if(!gPlayer.musicOn)return false;
    if(gBgmPlaying)return true;
    LPCWSTR path=gBgmAvailable?gBgmPath:L"assets\\audio\\bgm.wav";
    BOOL ok=PlaySoundW(path,0,SND_FILENAME|SND_ASYNC|SND_LOOP|SND_NODEFAULT);
    gBgmPlaying=ok?1:0;
    return ok!=0;
}
static void stopBgm(){if(gBgmPlaying)PlaySoundW(0,0,SND_PURGE);gBgmPlaying=0;} static void clickSound(){MessageBeep(0x40);} static void hitSound(){MessageBeep(0x10);} 

static DWORD WINAPI autosaveThread(LPVOID){while(gRunning){Sleep(20000);if(!gRunning)break;if(gPlayer.magic==0x43525049&&gScreen!=SCR_MENU&&gScreen!=SCR_LOAD){saveGame();PostMessageW(gHwnd,WM_APP+1,0,0);}}return 0;}
static DWORD WINAPI eventThread(LPVOID){int k=0;while(gRunning){Sleep(30000);if(!gRunning)break;if(gPlayer.magic==0x43525049&&gScreen!=SCR_ARENA&&gScreen!=SCR_MENU&&gScreen!=SCR_LOAD){if((k++%2)==0){gPlayer.gold+=25;}else{gPlayer.hp=clampi(gPlayer.hp+15,0,gPlayer.maxHp);}PostMessageW(gHwnd,WM_APP+2,(WPARAM)(k%2),0);}}return 0;}

static RECT R(int l,int t,int r,int b){RECT x{l,t,r,b};return x;}
static int viewLeftFor(Screen sc){return sc==SCR_MAP?MAP_VIEW_L:AREA_VIEW_L;}
static int viewTopFor(Screen sc){return sc==SCR_MAP?MAP_VIEW_T:AREA_VIEW_T;}
static int viewRightFor(Screen sc){return sc==SCR_MAP?MAP_VIEW_R:AREA_VIEW_R;}
static int viewBottomFor(Screen sc){return sc==SCR_MAP?MAP_VIEW_B:AREA_VIEW_B;}
static int worldWidthFor(Screen sc){return sc==SCR_MAP?MAP_WORLD_W:(sc==SCR_DORM?DORM_WORLD_W:(sc==SCR_LIBRARY?LIB_WORLD_W:ARENA_WORLD_W));}
static int worldHeightFor(Screen sc){return sc==SCR_MAP?MAP_WORLD_H:(sc==SCR_DORM?DORM_WORLD_H:(sc==SCR_LIBRARY?LIB_WORLD_H:ARENA_WORLD_H));}
static int playerWorldXFor(Screen sc){return sc==SCR_MAP?gMapX:gAreaX;}
static int playerWorldYFor(Screen sc){return sc==SCR_MAP?gMapY:gAreaY;}
static int cameraXFor(Screen sc){int vw=viewRightFor(sc)-viewLeftFor(sc);return clampi(playerWorldXFor(sc)-vw/2,0,worldWidthFor(sc)-vw);}
static int cameraYFor(Screen sc){int vh=viewBottomFor(sc)-viewTopFor(sc);return clampi(playerWorldYFor(sc)-vh/2,0,worldHeightFor(sc)-vh);}
static int sxFor(Screen sc,int wx){return viewLeftFor(sc)+wx-cameraXFor(sc);}
static int syFor(Screen sc,int wy){return viewTopFor(sc)+wy-cameraYFor(sc);}
static RECT worldRect(Screen sc,int l,int t,int r,int b){int cx=cameraXFor(sc),cy=cameraYFor(sc);return R(viewLeftFor(sc)+l-cx,viewTopFor(sc)+t-cy,viewLeftFor(sc)+r-cx,viewTopFor(sc)+b-cy);}
static bool worldPointVisible(Screen sc,int x,int y,int margin){int sx=sxFor(sc,x),sy=syFor(sc,y);return sx>=viewLeftFor(sc)-margin&&sx<=viewRightFor(sc)+margin&&sy>=viewTopFor(sc)-margin&&sy<=viewBottomFor(sc)+margin;}
static int beginWorldClip(HDC dc,Screen sc){int saved=SaveDC(dc);IntersectClipRect(dc,viewLeftFor(sc),viewTopFor(sc),viewRightFor(sc),viewBottomFor(sc));return saved;}
static void endWorldClip(HDC dc,int saved){RestoreDC(dc,saved);}
static void fill(HDC dc,RECT r,COLORREF c){HBRUSH b=CreateSolidBrush(c);FillRect(dc,&r,b);DeleteObject(b);} 
static void solidEllipse(HDC dc,RECT r,COLORREF fillColor,COLORREF borderColor){
    HBRUSH b=CreateSolidBrush(fillColor);HPEN p=CreatePen(PS_SOLID,1,borderColor);
    HGDIOBJ oldB=SelectObject(dc,b);HGDIOBJ oldP=SelectObject(dc,p);
    Ellipse(dc,r.left,r.top,r.right,r.bottom);
    SelectObject(dc,oldP);SelectObject(dc,oldB);DeleteObject(p);DeleteObject(b);
}
static void text(HDC dc,const WCHAR* s,RECT r,HFONT f,COLORREF c,UINT align){HGDIOBJ old=SelectObject(dc,f);SetBkMode(dc,TRANSPARENT);SetTextColor(dc,c);DrawTextW(dc,s,-1,&r,align|DT_NOPREFIX);SelectObject(dc,old);} 
static void line(HDC dc,int x1,int y1,int x2,int y2,COLORREF c,int w){HPEN p=CreatePen(PS_SOLID,w,c);HGDIOBJ o=SelectObject(dc,p);MoveToEx(dc,x1,y1,0);LineTo(dc,x2,y2);SelectObject(dc,o);DeleteObject(p);} 
static void panel(HDC dc,RECT r,COLORREF c){fill(dc,r,c);HBRUSH b=CreateSolidBrush(RGBc(64,83,110));FrameRect(dc,&r,b);DeleteObject(b);} 
static void rectOutline(HDC dc,RECT r,COLORREF c,int w){(void)w;HBRUSH b=CreateSolidBrush(c);FrameRect(dc,&r,b);DeleteObject(b);} 
static void button(HDC dc,RECT r,const WCHAR* label,bool active=true){COLORREF base=active?RGBc(42,104,168):RGBc(68,74,86);fill(dc,r,base);rectOutline(dc,r,active?RGBc(100,185,255):RGBc(100,105,115),1);text(dc,label,r,gFontBody,RGBc(244,248,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);} 
static void statText(HDC dc,const WCHAR* label,int v,int x,int y,COLORREF c){WCHAR buf[80];wcopy(buf,label,80);appendInt(buf,v,80);text(dc,buf,R(x,y,x+190,y+28),gFontBody,c,DT_LEFT|DT_VCENTER|DT_SINGLELINE);} 
static void bar(HDC dc,RECT r,int v,int maxv,COLORREF c,const WCHAR* label){fill(dc,r,RGBc(48,56,69));RECT f=r;f.right=r.left+(r.right-r.left)*clampi(v,0,maxv)/(maxv?maxv:1);fill(dc,f,c);rectOutline(dc,r,RGBc(120,132,150),1);WCHAR b[80];wcopy(b,label,80);wcat(b,L" ",80);appendInt(b,v,80);wcat(b,L"/",80);appendInt(b,maxv,80);text(dc,b,r,gFontSmall,RGBc(250,250,250),DT_CENTER|DT_VCENTER|DT_SINGLELINE);} 
static void roundedFill(HDC dc,RECT r,COLORREF fillColor,COLORREF borderColor,int radius){
    HBRUSH b=CreateSolidBrush(fillColor);HPEN p=CreatePen(PS_SOLID,1,borderColor);HGDIOBJ ob=SelectObject(dc,b);HGDIOBJ op=SelectObject(dc,p);
    RoundRect(dc,r.left,r.top,r.right,r.bottom,radius,radius);
    SelectObject(dc,op);SelectObject(dc,ob);DeleteObject(p);DeleteObject(b);
}
static void drawStickerLabel(HDC dc,RECT r,const WCHAR* title,const WCHAR* sub,COLORREF accent){
    RECT shadow=R(r.left+5,r.top+6,r.right+5,r.bottom+6);roundedFill(dc,shadow,RGBc(34,43,49),RGBc(34,43,49),14);
    roundedFill(dc,r,RGBc(248,244,228),accent,14);
    fill(dc,R(r.left+8,r.top+8,r.left+18,r.bottom-8),accent);
    text(dc,title,R(r.left+28,r.top+5,r.right-10,r.top+31),gFontBody,RGBc(48,55,64),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    if(sub&&sub[0])text(dc,sub,R(r.left+28,r.top+29,r.right-10,r.bottom-5),gFontSmall,RGBc(104,111,120),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
}
static void drawTreeWorld(HDC dc,Screen sc,int x,int y,int scale){
    if(!worldPointVisible(sc,x,y,70))return;int sx=sxFor(sc,x),sy=syFor(sc,y);
    fill(dc,R(sx-4*scale,sy+10*scale,sx+4*scale,sy+34*scale),RGBc(107,74,47));
    solidEllipse(dc,R(sx-21*scale,sy-20*scale,sx+5*scale,sy+12*scale),RGBc(54,127,77),RGBc(35,92,56));
    solidEllipse(dc,R(sx-5*scale,sy-25*scale,sx+23*scale,sy+10*scale),RGBc(66,145,86),RGBc(35,92,56));
    solidEllipse(dc,R(sx-16*scale,sy-38*scale,sx+15*scale,sy-4*scale),RGBc(75,158,91),RGBc(35,92,56));
}
static void drawBenchWorld(HDC dc,Screen sc,int x,int y){
    if(!worldPointVisible(sc,x,y,60))return;int sx=sxFor(sc,x),sy=syFor(sc,y);
    fill(dc,R(sx-28,sy-8,sx+28,sy+2),RGBc(153,96,55));fill(dc,R(sx-28,sy+5,sx+28,sy+13),RGBc(171,108,60));
    fill(dc,R(sx-22,sy+13,sx-16,sy+28),RGBc(79,72,70));fill(dc,R(sx+16,sy+13,sx+22,sy+28),RGBc(79,72,70));
}
static void drawLampWorld(HDC dc,Screen sc,int x,int y){
    if(!worldPointVisible(sc,x,y,55))return;int sx=sxFor(sc,x),sy=syFor(sc,y);
    fill(dc,R(sx-3,sy-25,sx+3,sy+28),RGBc(73,77,84));solidEllipse(dc,R(sx-11,sy-36,sx+11,sy-16),RGBc(255,231,145),RGBc(112,91,54));
}

static void drawHeader(HDC dc,const WCHAR* title,const WCHAR* subtitle){fill(dc,R(0,0,1280,82),RGBc(15,25,42));text(dc,L"CAMPUS RPG",R(28,12,300,50),gFontH1,RGBc(94,190,255),DT_LEFT|DT_VCENTER|DT_SINGLELINE);text(dc,title,R(320,10,990,52),gFontH1,RGBc(240,245,252),DT_LEFT|DT_VCENTER|DT_SINGLELINE);text(dc,subtitle,R(320,47,1050,74),gFontSmall,RGBc(154,171,195),DT_LEFT|DT_VCENTER|DT_SINGLELINE);button(dc,R(1090,20,1240,60),gPlayer.musicOn?L"♫ 音乐：开":L"♫ 音乐：关",true);} 
static void drawSidebar(HDC dc){
    fill(dc,R(0,82,220,720),RGBc(18,29,46));
    const WCHAR* names[8]={L"校园地图",L"背包管理",L"任务仓库",L"虚拟商店",L"任务系统",L"数据分析",L"网络排行",L"保存并返回"};
    Screen scr[8]={SCR_MAP,SCR_INVENTORY,SCR_WAREHOUSE,SCR_SHOP,SCR_QUESTS,SCR_ANALYTICS,SCR_NETWORK,SCR_MENU};
    for(int i=0;i<8;i++){
        RECT rr=R(18,98+i*53,202,142+i*53);bool sel=gScreen==scr[i];
        roundedFill(dc,rr,sel?RGBc(45,104,165):RGBc(27,42,62),sel?RGBc(89,176,245):RGBc(42,59,80),10);
        text(dc,names[i],rr,gFontBody,sel?RGBc(255,255,255):RGBc(182,196,215),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }
    text(dc,L"WASD / 方向键移动",R(20,548,205,574),gFontSmall,RGBc(145,177,211),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    text(dc,L"Shift 奔跑 · E 任务",R(20,578,205,604),gFontSmall,RGBc(145,177,211),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    text(dc,L"空格 地点互动",R(20,608,205,634),gFontSmall,RGBc(145,177,211),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    text(dc,L"任务掉落 → 仓库 → 商店出售",R(16,650,208,696),gFontSmall,RGBc(246,194,83),DT_CENTER|DT_WORDBREAK);
} 

static void drawPlayerStrip(HDC dc){panel(dc,R(245,95,1245,145),RGBc(29,43,62));WCHAR b[100];wcopy(b,L"角色：",100);wcat(b,kHeroNames[gSelectedHero],100);text(dc,b,R(265,105,450,136),gFontBody,RGBc(235,242,250),DT_LEFT|DT_VCENTER|DT_SINGLELINE);statText(dc,L"等级 ",gPlayer.level,470,106,RGBc(103,195,255));if(gCoinSprite)drawBitmapAsset(dc,gCoinSprite,96,96,590,98,26,26);statText(dc,L"金币 ",gPlayer.gold,620,106,RGBc(246,194,83));bar(dc,R(790,110,1000,132),gPlayer.hp,gPlayer.maxHp,RGBc(79,205,133),L"HP");bar(dc,R(1020,110,1220,132),gPlayer.exp,100,RGBc(101,161,255),L"EXP");}

static void drawMenu(HDC dc){
    fill(dc,R(0,0,1280,720),RGBc(11,18,31));fill(dc,R(0,0,1280,720),RGBc(14,25,44));
    text(dc,L"校园 RPG 冒险游戏",R(0,55,1280,120),gFontTitle,RGBc(235,245,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    text(dc,L"选择角色 · 查看专属技能 · 开始校园冒险",R(0,120,1280,158),gFontH1,RGBc(94,184,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    panel(dc,R(170,185,1110,625),RGBc(24,37,56));
    text(dc,L"角色选择",R(205,205,555,245),gFontH1,RGBc(236,242,250),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    for(int i=0;i<3;i++){
        RECT rr=R(205,260+i*92,555,338+i*92);
        roundedFill(dc,rr,gSelectedHero==i?RGBc(42,104,168):RGBc(35,50,70),gSelectedHero==i?RGBc(118,202,255):RGBc(62,80,101),14);
        drawSpriteFrame(dc,gPlayerSprites[i].right[SPR_IDLE],42,42,(gMapPulse/5)%4,220,rr.top-3,82,82);
        text(dc,kHeroNames[i],R(315,rr.top+8,535,rr.top+38),gFontH1,RGBc(245,249,253),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
        text(dc,kHeroRoles[i],R(315,rr.top+42,535,rr.bottom-6),gFontSmall,RGBc(177,205,229),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    }
    int hero=clampi(gSelectedHero,0,2);
    roundedFill(dc,R(590,220,1075,550),RGBc(29,44,64),RGBc(75,139,194),16);
    WCHAR title[100];wcopy(title,kHeroNames[hero],100);wcat(title,L" · ",100);wcat(title,kHeroRoles[hero],100);
    text(dc,title,R(620,238,1045,278),gFontH1,RGBc(242,248,255),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    text(dc,L"三种专属技能",R(620,282,1045,315),gFontBody,RGBc(112,196,255),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    for(int s=0;s<3;s++){
        int y=325+s*68;
        WCHAR skillTitle[100];WCHAR key[8]={0};key[0]=(WCHAR)(L'J'+s);key[1]=0;wcopy(skillTitle,key,100);wcat(skillTitle,L"  ",100);wcat(skillTitle,kHeroSkillNames[hero][s],100);
        text(dc,skillTitle,R(620,y,1020,y+28),gFontBody,RGBc(247,209,113),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
        text(dc,kHeroSkillDesc[hero][s],R(640,y+28,1045,y+62),gFontSmall,RGBc(205,220,236),DT_LEFT|DT_WORDBREAK);
    }
    text(dc,L"点击左侧角色卡片，可立即查看对应的三种专属技能。",R(590,560,1075,592),gFontSmall,RGBc(142,166,191),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    button(dc,R(285,645,535,690),L"创建角色并开始");button(dc,R(745,645,995,690),L"读取存档继续");
} 
static RECT saveCardRect(int slot){int col=slot%2,row=slot/2;return R(105+col*550,145+row*150,625+col*550,270+row*150);}
static const WCHAR* areaNameForSave(int area){return area==1?L"宿舍":(area==2?L"图书馆":(area==3?L"竞技场":L"校园"));}
static void drawLoadSaves(HDC dc){fill(dc,R(0,0,1280,720),RGBc(12,20,34));text(dc,L"读取存档",R(0,50,1280,105),gFontTitle,RGBc(235,245,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);text(dc,L"选择存档卡片继续游戏；点击卡片右上角 × 可删除",R(0,102,1280,132),gFontBody,RGBc(139,178,213),DT_CENTER|DT_VCENTER|DT_SINGLELINE);if(gSaveCount<=0){panel(dc,R(350,245,930,455),RGBc(24,37,56));text(dc,L"暂无存档记录",R(380,285,900,355),gFontH1,RGBc(190,205,222),DT_CENTER|DT_VCENTER|DT_SINGLELINE);text(dc,L"返回主菜单创建一个新角色后，存档会自动出现在这里。",R(390,355,890,410),gFontSmall,RGBc(125,148,174),DT_CENTER|DT_VCENTER|DT_WORDBREAK);button(dc,R(520,625,760,675),L"返回");return;}int start=gSavePage*6;int visible=gSaveCount-start;if(visible>6)visible=6;for(int i=0;i<visible;i++){SaveEntry& e=gSaveEntries[start+i];RECT cr=saveCardRect(i);RECT sh=R(cr.left+5,cr.top+6,cr.right+5,cr.bottom+6);roundedFill(dc,sh,RGBc(9,14,24),RGBc(9,14,24),18);COLORREF accent=e.valid?RGBc(71,157,227):RGBc(211,83,91);roundedFill(dc,cr,RGBc(27,42,62),accent,18);fill(dc,R(cr.left,cr.top,cr.left+8,cr.bottom),accent);WCHAR title[120]=L"";if(e.valid)wcopy(title,kHeroNames[e.heroIndex],120);else wcopy(title,L"损坏的存档",120);text(dc,title,R(cr.left+24,cr.top+14,cr.right-64,cr.top+47),gFontH1,e.valid?RGBc(242,248,255):RGBc(255,179,184),DT_LEFT|DT_VCENTER|DT_SINGLELINE);roundedFill(dc,R(cr.right-48,cr.top+13,cr.right-14,cr.top+47),RGBc(119,44,52),RGBc(239,102,111),10);text(dc,L"×",R(cr.right-48,cr.top+10,cr.right-14,cr.top+47),gFontH1,RGBc(255,236,238),DT_CENTER|DT_VCENTER|DT_SINGLELINE);WCHAR info[150]=L"";if(e.valid){wcopy(info,L"等级 Lv.",150);appendInt(info,e.level,150);wcat(info,L"   ·   所在地：",150);wcat(info,areaNameForSave(e.area),150);}else wcopy(info,L"文件内容无法识别，点击卡片可尝试读取",150);text(dc,info,R(cr.left+24,cr.top+52,cr.right-18,cr.top+80),gFontBody,RGBc(181,199,220),DT_LEFT|DT_VCENTER|DT_SINGLELINE);WCHAR time[120]=L"保存时间：";wcat(time,e.timestamp,120);text(dc,time,R(cr.left+24,cr.top+84,cr.right-18,cr.top+112),gFontSmall,RGBc(128,155,184),DT_LEFT|DT_VCENTER|DT_SINGLELINE);}button(dc,R(80,650,250,695),L"返回");int pages=(gSaveCount+5)/6;if(pages>1){button(dc,R(440,650,575,695),L"上一页",gSavePage>0);WCHAR pg[80]=L"第 ";appendInt(pg,gSavePage+1,80);wcat(pg,L" / ",80);appendInt(pg,pages,80);wcat(pg,L" 页",80);text(dc,pg,R(575,650,705,695),gFontBody,RGBc(190,210,230),DT_CENTER|DT_VCENTER|DT_SINGLELINE);button(dc,R(705,650,840,695),L"下一页",gSavePage<pages-1);}}
static int taskNearPlayer(){
    int best=-1,bestD=82*82;
    for(int i=0;i<3;i++){int dx=gMapX-kTaskPoints[i].x,dy=gMapY-kTaskPoints[i].y;int d=dx*dx+dy*dy;if(d<bestD){bestD=d;best=i;}}
    return best;
}
static int locationNearPlayer(){
    const int px[3]={510,1485,2175},py[3]={610,625,875};
    for(int i=0;i<3;i++){int dx=gMapX-px[i],dy=gMapY-py[i];if(dx*dx+dy*dy<=58*58)return i;}
    return -1;
}
static void drawTaskPoint(HDC dc,const TaskPoint& t){
    if(!worldPointVisible(SCR_MAP,t.x,t.y,150))return;
    int st=gPlayer.quest[t.questIndex],x=sxFor(SCR_MAP,t.x),y=syFor(SCR_MAP,t.y);
    COLORREF c=st==0?RGBc(255,194,74):(st==1?RGBc(84,178,255):(st==2?RGBc(84,222,139):RGBc(138,151,164)));
    int pulse=3+(gMapPulse<20?gMapPulse/4:(40-gMapPulse)/4);
    solidEllipse(dc,R(x-31-pulse,y-31-pulse,x+31+pulse,y+31+pulse),RGBc(38,63,63),c);
    solidEllipse(dc,R(x-23,y-23,x+23,y+23),RGBc(248,244,226),c);
    const WCHAR* mark=st==0?L"!":(st==1?L"…":(st==2?L"?":L"✓"));
    text(dc,mark,R(x-25,y-29,x+25,y+23),gFontH1,c,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    int tagLeft=x-95,tagRight=x+95,tagTop=y-102,tagBottom=y-48;
    if(t.questIndex==2){tagLeft=x-125;tagRight=x+65;}
    RECT tag=R(tagLeft,tagTop,tagRight,tagBottom);drawStickerLabel(dc,tag,t.name,t.npc,c);
    roundedFill(dc,R(x-62,y+32,x+62,y+56),RGBc(31,45,58),c,10);
    text(dc,L"按 E 互动",R(x-60,y+32,x+60,y+55),gFontSmall,RGBc(247,250,252),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
}
static int randomRange(int low,int high,int salt){
    if(high<=low)return low;ULONGLONG x=GetTickCount64()+(ULONGLONG)(salt+1)*1103515245ull+(ULONGLONG)(gPlayer.autosaveCount+1)*12345ull;
    x^=x<<13;x^=x>>7;x^=x<<17;return low+(int)(x%(ULONGLONG)(high-low+1));
}
static int chestScreenSlot(Screen sc){return sc==SCR_MAP?0:(sc==SCR_DORM?1:(sc==SCR_LIBRARY?2:(sc==SCR_ARENA?3:-1)));}
static bool chestOpened(int index){int slot=chestScreenSlot(kChests[index].screen);return slot>=0&&(gPlayer.chestMask[slot]&(1<<index))!=0;}
static void drawChestWorld(HDC dc,int index){
    const ChestDef& c=kChests[index];if(c.screen!=gScreen||!worldPointVisible(gScreen,c.x,c.y,130))return;
    int x=sxFor(gScreen,c.x),y=syFor(gScreen,c.y),opened=chestOpened(index)?1:0,pulse=3+(gMapPulse<20?gMapPulse/5:(40-gMapPulse)/5);
    COLORREF edge=c.type==0?RGBc(177,133,76):(c.type==1?RGBc(214,231,249):(c.type==2?RGBc(255,222,126):RGBc(255,211,154)));
    if(!opened)solidEllipse(dc,R(x-30-pulse,y+8-pulse,x+30+pulse,y+24+pulse),RGBc(34,43,53),edge);
    else solidEllipse(dc,R(x-32,y+10,x+32,y+24),RGBc(34,43,53),RGBc(105,116,129));
    HBITMAP bmp=gChestSprites[clampi(c.type,0,3)][opened?1:0];
    if(!drawBitmapAsset(dc,bmp,128,128,x-44,y-52,88,88)){
        roundedFill(dc,R(x-36,y-10,x+36,y+29),RGBc(152,92,49),edge,8);
    }
    int px=gScreen==SCR_MAP?gMapX:gAreaX,py=gScreen==SCR_MAP?gMapY:gAreaY;int dx=px-c.x,dy=py-c.y;
    if(opened){
        text(dc,L"已拾取",R(x-62,y+38,x+62,y+62),gFontSmall,RGBc(168,181,197),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }else if(dx*dx+dy*dy<=120*120){
        drawStickerLabel(dc,R(x-108,y+46,x+108,y+102),c.name,L"靠近自动拾取",edge);
    }
}
static void drawChestsForCurrentScreen(HDC dc){for(int i=0;i<CHEST_COUNT;i++)if(kChests[i].screen==gScreen)drawChestWorld(dc,i);}
static void rewardChest(int index){
    int slot=chestScreenSlot(kChests[index].screen);if(slot<0||chestOpened(index))return;gPlayer.chestMask[slot]|=(1<<index);
    int type=kChests[index].type,gold=0;WCHAR b[260];wcopy(b,L"拾取 ",260);wcat(b,kChests[index].name,260);wcat(b,L"：",260);
    if(type==0){gold=randomRange(28,58,index);gPlayer.gold+=gold;gPlayer.potion++;wcat(b,L"金币 +",260);appendInt(b,gold,260);wcat(b,L"，治疗药水 +1",260);}
    else if(type==1){gold=randomRange(70,115,index);gPlayer.gold+=gold;gPlayer.food++;int loot=randomRange(0,2,index+31);gPlayer.loot[loot]++;gPlayer.totalTaskDrops++;wcat(b,L"金币 +",260);appendInt(b,gold,260);wcat(b,L"，能量便当 +1，",260);wcat(b,kLootNames[loot],260);wcat(b,L" +1",260);}
    else if(type==2){gold=randomRange(145,225,index);gPlayer.gold+=gold;gPlayer.equip++;wcat(b,L"金币 +",260);appendInt(b,gold,260);wcat(b,L"，强化装备 +1",260);}
    else {gold=randomRange(105,165,index);gPlayer.gold+=gold;gPlayer.equip++;int loot=randomRange(4,5,index+67);gPlayer.loot[loot]++;gPlayer.totalTaskDrops++;wcat(b,L"金币 +",260);appendInt(b,gold,260);wcat(b,L"，强化装备 +1，",260);wcat(b,kLootNames[loot],260);wcat(b,L" +1",260);}
    setToast(b);clickSound();saveGame();
}
static void checkChestPickup(){
    if(gPlayer.magic!=0x43525049||gMini.active||gDialogue.active)return;if(gScreen!=SCR_MAP&&gScreen!=SCR_DORM&&gScreen!=SCR_LIBRARY&&gScreen!=SCR_ARENA)return;
    int px=gScreen==SCR_MAP?gMapX:gAreaX,py=gScreen==SCR_MAP?gMapY:gAreaY;
    for(int i=0;i<CHEST_COUNT;i++)if(kChests[i].screen==gScreen&&!chestOpened(i)){int dx=px-kChests[i].x,dy=py-kChests[i].y;if(dx*dx+dy*dy<=85*85){rewardChest(i);break;}}
}

static void drawAvatarFallback(HDC dc,int x,int y,int facing){
    solidEllipse(dc,R(x-15,y+15,x+15,y+26),RGBc(36,50,55),RGBc(36,50,55));
    COLORREF body=gSelectedHero==0?RGBc(76,160,235):(gSelectedHero==1?RGBc(195,112,224):RGBc(240,155,70));
    fill(dc,R(x-11,y-4,x+11,y+18),body);roundedFill(dc,R(x-12,y-25,x+12,y-2),RGBc(248,211,177),RGBc(90,62,52),8);
    fill(dc,R(x-7,y-31,x+7,y-23),gSelectedHero==2?RGBc(70,77,92):RGBc(66,48,43));
    if(facing==0)fill(dc,R(x-17,y+1,x-10,y+15),body);else if(facing==1)fill(dc,R(x+10,y+1,x+17,y+15),body);
    else if(facing==2){fill(dc,R(x-9,y+17,x-2,y+31),RGBc(45,62,88));fill(dc,R(x+2,y+17,x+9,y+31),RGBc(45,62,88));}
    else {fill(dc,R(x-9,y+16,x-2,y+28),RGBc(45,62,88));fill(dc,R(x+2,y+16,x+9,y+28),RGBc(45,62,88));}
}
static void drawAvatar(HDC dc,int x,int y,int facing){
    solidEllipse(dc,R(x-25,y+19,x+25,y+32),RGBc(36,50,55),RGBc(36,50,55));
    int hero=clampi(gSelectedHero,0,2),anim=currentPlayerAnim(),count=kAnimFrameCount[anim];
    int frame=(gMapPulse/3)%count;bool left=(facing==0||facing==3);HBITMAP bmp=left?gPlayerSprites[hero].left[anim]:gPlayerSprites[hero].right[anim];
    if(!drawSpriteFrame(dc,bmp,42,42,frame,x-42,y-52,84,84))drawAvatarFallback(dc,x,y,facing);
}
static void drawPlayerOnMap(HDC dc){drawAvatar(dc,sxFor(SCR_MAP,gMapX),syFor(SCR_MAP,gMapY),gMapFacing);}
static void drawPlayerInArea(HDC dc){drawAvatar(dc,sxFor(gScreen,gAreaX),syFor(gScreen,gAreaY),gAreaFacing);}

static void drawRoadWorld(HDC dc,Screen sc,int x1,int y1,int x2,int y2,int width){
    line(dc,sxFor(sc,x1),syFor(sc,y1),sxFor(sc,x2),syFor(sc,y2),RGBc(132,126,111),width+12);
    line(dc,sxFor(sc,x1),syFor(sc,y1),sxFor(sc,x2),syFor(sc,y2),RGBc(206,197,173),width);
    line(dc,sxFor(sc,x1),syFor(sc,y1),sxFor(sc,x2),syFor(sc,y2),RGBc(238,229,204),3);
}
static void drawFlowerBedWorld(HDC dc,Screen sc,int x,int y,int w,int h,COLORREF accent){
    RECT r=worldRect(sc,x-w/2,y-h/2,x+w/2,y+h/2);roundedFill(dc,r,RGBc(91,120,74),RGBc(56,92,62),16);
    for(int yy=r.top+14;yy<r.bottom-8;yy+=25)for(int xx=r.left+16;xx<r.right-10;xx+=28){
        solidEllipse(dc,R(xx-5,yy-5,xx+5,yy+5),accent,RGBc(242,226,185));
    }
}
static void drawFountainWorld(HDC dc,Screen sc,int x,int y){
    if(!worldPointVisible(sc,x,y,140))return;int sx=sxFor(sc,x),sy=syFor(sc,y);
    solidEllipse(dc,R(sx-75,sy-40,sx+75,sy+42),RGBc(115,145,151),RGBc(216,207,176));
    solidEllipse(dc,R(sx-58,sy-30,sx+58,sy+28),RGBc(75,164,206),RGBc(177,231,246));
    fill(dc,R(sx-8,sy-42,sx+8,sy+8),RGBc(168,164,146));
    solidEllipse(dc,R(sx-22,sy-55,sx+22,sy-19),RGBc(104,188,225),RGBc(217,246,255));
}
static void drawSportsFieldWorld(HDC dc,Screen sc,int l,int t,int r,int b){
    RECT sr=worldRect(sc,l,t,r,b);roundedFill(dc,sr,RGBc(74,145,89),RGBc(228,211,165),18);
    rectOutline(dc,R(sr.left+18,sr.top+18,sr.right-18,sr.bottom-18),RGBc(244,236,204),2);
    line(dc,(sr.left+sr.right)/2,sr.top+20,(sr.left+sr.right)/2,sr.bottom-20,RGBc(244,236,204),2);
    solidEllipse(dc,R((sr.left+sr.right)/2-42,(sr.top+sr.bottom)/2-42,(sr.left+sr.right)/2+42,(sr.top+sr.bottom)/2+42),RGBc(74,145,89),RGBc(244,236,204));
}
static void drawCampusBuilding(HDC dc,RECT wr,COLORREF wall,COLORREF roof,const WCHAR* name,const WCHAR* sub){
    RECT sr=worldRect(SCR_MAP,wr.left,wr.top,wr.right,wr.bottom);
    RECT sh=R(sr.left+20,sr.top+24,sr.right+20,sr.bottom+24);roundedFill(dc,sh,RGBc(45,72,63),RGBc(45,72,63),22);
    roundedFill(dc,sr,wall,RGBc(68,77,82),22);
    // 2.5D facade depth
    fill(dc,R(sr.right-26,sr.top+20,sr.right,sr.bottom-18),RGBc(106,102,99));
    fill(dc,R(sr.left+10,sr.bottom-34,sr.right-10,sr.bottom),RGBc(112,91,78));
    roundedFill(dc,R(sr.left-10,sr.top-16,sr.right+10,sr.top+62),roof,RGBc(76,70,70),18);
    fill(dc,R(sr.left+6,sr.top+2,sr.right-6,sr.top+16),RGBc(255,255,255));
    // rows of windows
    int usable=(sr.right-sr.left)-80;int cols=clampi(usable/95,3,6);int gap=usable/cols;
    for(int row=0;row<2;row++)for(int col=0;col<cols;col++){
        int wx=sr.left+45+col*gap;int wy=sr.top+90+row*68;
        roundedFill(dc,R(wx,wy,wx+48,wy+38),RGBc(130,196,224),RGBc(60,87,101),5);
        line(dc,wx+24,wy+2,wx+24,wy+36,RGBc(228,245,251),1);
    }
    int cx=(sr.left+sr.right)/2;
    roundedFill(dc,R(cx-44,sr.bottom-82,cx+44,sr.bottom),RGBc(74,61,58),RGBc(53,47,46),10);
    fill(dc,R(cx-58,sr.bottom-92,cx+58,sr.bottom-76),roof);
    drawStickerLabel(dc,R(cx-135,sr.top+36,cx+135,sr.top+99),name,sub,roof);
}
static COLORREF npcColorForIndex(int idx){
    const COLORREF colors[6]={RGBc(72,151,214),RGBc(210,112,155),RGBc(94,177,127),RGBc(219,155,74),RGBc(143,106,204),RGBc(79,177,183)};
    return colors[idx%6];
}
static int npcNearPlayer(){
    if(gScreen!=SCR_MAP&&gScreen!=SCR_DORM&&gScreen!=SCR_LIBRARY)return -1;
    int px=gScreen==SCR_MAP?gMapX:gAreaX,py=gScreen==SCR_MAP?gMapY:gAreaY;
    int best=-1,bestD=90*90;
    for(int i=0;i<12;i++)if(kNpcs[i].screen==gScreen){int dx=px-kNpcs[i].x,dy=py-kNpcs[i].y,d=dx*dx+dy*dy;if(d<=bestD){best=i;bestD=d;}}
    return best;
}
static void drawNpcCharacter(HDC dc,int idx){
    const NpcDef& n=kNpcs[idx];if(n.screen!=gScreen||!worldPointVisible(gScreen,n.x,n.y,130))return;
    int x=sxFor(gScreen,n.x),y=syFor(gScreen,n.y);COLORREF c=npcColorForIndex(idx);
    solidEllipse(dc,R(x-25,y+22,x+25,y+35),RGBc(45,54,62),RGBc(34,42,49));
        int variant=idx%3;
    int idleCount=kNpcIdleFrameCount[variant];
    int frame=idleCount>0?(gMapPulse/4)%idleCount:0;
    // 先画当前有效动画帧；极端情况下单帧失败时回退到第 0 帧，避免错误文字闪烁。
    if(!drawSpriteFrame(dc,gNpcSprites[variant].idle,48,88,frame,x-36,y-90,72,132))
        drawSpriteFrame(dc,gNpcSprites[variant].idle,48,88,0,x-36,y-90,72,132);
    roundedFill(dc,R(x-82,y+42,x+82,y+68),RGBc(31,45,58),c,10);text(dc,n.name,R(x-80,y+43,x+80,y+66),gFontSmall,RGBc(247,250,252),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    if(npcNearPlayer()==idx){roundedFill(dc,R(x-72,y-126,x+72,y-98),RGBc(250,242,200),RGBc(120,91,43),12);text(dc,L"按 E 对话",R(x-70,y-124,x+70,y-100),gFontSmall,RGBc(71,61,43),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}
}
static void drawNpcsForCurrentScreen(HDC dc){for(int i=0;i<12;i++)if(kNpcs[i].screen==gScreen)drawNpcCharacter(dc,i);}
static void closeDialogue(){gDialogue.active=0;gDialogue.npcIndex=-1;gDialogue.lineIndex=0;memset(gKeys,0,sizeof(gKeys));InvalidateRect(gHwnd,0,FALSE);}
static void startNpcDialogue(int idx){
    if(idx<0||idx>=12)return;gDialogue.active=1;gDialogue.npcIndex=idx;gDialogue.lineIndex=0;memset(gKeys,0,sizeof(gKeys));clickSound();InvalidateRect(gHwnd,0,FALSE);
}
static const WCHAR* dialogueLine(const NpcDef& n,int line){return line==0?n.line1:(line==1?n.line2:n.line3);}
static void advanceDialogue(){
    if(!gDialogue.active)return;if(gDialogue.lineIndex<2){gDialogue.lineIndex++;clickSound();InvalidateRect(gHwnd,0,FALSE);}
    else {WCHAR b[140];wcopy(b,L"与 ",140);wcat(b,kNpcs[gDialogue.npcIndex].name,140);wcat(b,L" 的对话结束",140);closeDialogue();setToast(b);}
}
static void drawDialogueOverlay(HDC dc){
    if(!gDialogue.active||gDialogue.npcIndex<0||gDialogue.npcIndex>=12)return;const NpcDef& n=kNpcs[gDialogue.npcIndex];COLORREF c=npcColorForIndex(gDialogue.npcIndex);
    panel(dc,R(215,478,1245,706),RGBc(18,28,43));
    roundedFill(dc,R(240,500,390,680),RGBc(35,48,62),c,18);
    int portraitVariant=gDialogue.npcIndex%3;
    int dialogueCount=kNpcDialogueFrameCount[portraitVariant];
    int portraitFrame=dialogueCount>0?(gMapPulse/4)%dialogueCount:0;
    if(!drawSpriteFrame(dc,gNpcSprites[portraitVariant].dialogue,48,88,portraitFrame,265,500,100,183))
        drawSpriteFrame(dc,gNpcSprites[portraitVariant].dialogue,48,88,0,265,500,100,183);
    text(dc,n.name,R(405,500,880,535),gFontH1,RGBc(247,250,252),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    text(dc,n.role,R(405,535,880,565),gFontSmall,c,DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    text(dc,dialogueLine(n,gDialogue.lineIndex),R(405,575,1205,650),gFontBody,RGBc(226,236,246),DT_LEFT|DT_WORDBREAK);
    WCHAR page[40];wcopy(page,L"对话 ",40);appendInt(page,gDialogue.lineIndex+1,40);wcat(page,L"/3",40);text(dc,page,R(1010,505,1205,535),gFontSmall,RGBc(161,184,207),DT_RIGHT|DT_VCENTER|DT_SINGLELINE);
    text(dc,L"E / 空格：继续    ·    ESC：结束对话    ·    鼠标左键：继续",R(430,660,1195,690),gFontSmall,RGBc(246,205,110),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
}

static void drawMap(HDC dc){
    drawHeader(dc,L"高级校园探索地图",L"多层建筑、广场、支路和景观区；镜头跟随人物移动，空格进入建筑，E 互动");
    drawSidebar(dc);drawPlayerStrip(dc);
    fill(dc,R(MAP_VIEW_L,MAP_VIEW_T,MAP_VIEW_R,MAP_VIEW_B),RGBc(62,121,82));rectOutline(dc,R(MAP_VIEW_L,MAP_VIEW_T,MAP_VIEW_R,MAP_VIEW_B),RGBc(106,165,119),1);
    int saved=beginWorldClip(dc,SCR_MAP);
    fill(dc,worldRect(SCR_MAP,0,0,MAP_WORLD_W,MAP_WORLD_H),RGBc(76,141,93));

    // 主干道 + 次级支路 + 环湖步道，形成更多可走路线
    drawRoadWorld(dc,SCR_MAP,0,710,MAP_WORLD_W,710,112);
    drawRoadWorld(dc,SCR_MAP,615,0,615,MAP_WORLD_H,128);
    drawRoadWorld(dc,SCR_MAP,1505,0,1505,MAP_WORLD_H,128);
    drawRoadWorld(dc,SCR_MAP,2185,0,2185,MAP_WORLD_H,120);
    drawRoadWorld(dc,SCR_MAP,150,390,2450,390,58);
    drawRoadWorld(dc,SCR_MAP,210,1050,760,1050,58);
    drawRoadWorld(dc,SCR_MAP,1450,1040,2520,1040,58);
    drawRoadWorld(dc,SCR_MAP,360,1390,1840,1390,52);
    drawRoadWorld(dc,SCR_MAP,910,770,910,1470,48);
    drawRoadWorld(dc,SCR_MAP,1230,690,1230,1510,48);
    drawRoadWorld(dc,SCR_MAP,1780,420,1780,1000,48);
    drawRoadWorld(dc,SCR_MAP,2320,620,2320,1510,48);

    // 中央广场和高级景观建模
    RECT plaza=worldRect(SCR_MAP,930,550,1280,870);roundedFill(dc,plaza,RGBc(181,176,157),RGBc(128,122,108),36);
    for(int k=0;k<6;k++)line(dc,plaza.left+25,plaza.top+34+k*42,plaza.right-25,plaza.top+34+k*42,RGBc(210,204,185),1);
    drawFountainWorld(dc,SCR_MAP,1105,710);
    drawFlowerBedWorld(dc,SCR_MAP,820,840,260,130,RGBc(240,142,169));
    drawFlowerBedWorld(dc,SCR_MAP,1390,840,250,130,RGBc(255,206,107));
    drawSportsFieldWorld(dc,SCR_MAP,80,1120,650,1530);

    // 建筑
    drawCampusBuilding(dc,R(280,250,740,585),RGBc(220,159,112),RGBc(166,102,74),L"学生宿舍",L"生活任务 · 多种玩法 · 无限刷新");
    drawCampusBuilding(dc,R(1240,230,1760,600),RGBc(151,190,218),RGBc(72,119,166),L"中央图书馆",L"学习任务 · 多种玩法 · 无限刷新");
    drawCampusBuilding(dc,R(1880,920,2480,1390),RGBc(199,111,119),RGBc(129,68,80),L"竞技场",L"多类型怪兽 · 实时追击 · 击杀经验");

    // 湖泊、桥和休闲区
    RECT lake=worldRect(SCR_MAP,790,930,1390,1440);solidEllipse(dc,lake,RGBc(76,164,207),RGBc(166,229,247));
    int bridgeY=syFor(SCR_MAP,1170);fill(dc,R(sxFor(SCR_MAP,760),bridgeY-18,sxFor(SCR_MAP,1420),bridgeY+18),RGBc(162,116,72));
    for(int bx=sxFor(SCR_MAP,790);bx<sxFor(SCR_MAP,1390);bx+=36)line(dc,bx,bridgeY-15,bx,bridgeY+15,RGBc(215,169,111),2);
    int lx=sxFor(SCR_MAP,1090),ly=syFor(SCR_MAP,1030);drawStickerLabel(dc,R(lx-120,ly-35,lx+120,ly+25),L"镜湖景观带",L"木桥 · 环湖步道",RGBc(77,169,207));

    // 装饰
    const int trees[36][2]={{120,210},{180,520},{160,980},{310,850},{820,180},{930,440},{1020,820},{1180,790},{1820,180},{1940,420},{2350,260},{2490,620},{1800,760},{1660,980},{1580,1330},{1450,1450},{720,1440},{420,1320},{210,1450},{2320,1530},{2500,1120},{1100,150},{770,590},{1340,820},{1710,560},{2050,620},{2370,770},{350,1050},{980,1520},{1320,1520},{1880,1480},{2470,1480},{70,760},{2530,820},{1840,1120},{1540,1120}};
    for(int i=0;i<36;i++)drawTreeWorld(dc,SCR_MAP,trees[i][0],trees[i][1],1);
    const int benches[12][2]={{820,620},{1040,620},{1680,650},{1840,650},{760,820},{1300,820},{1880,820},{2320,820},{1000,900},{1220,900},{1710,1080},{2280,1110}};
    for(int i=0;i<12;i++)drawBenchWorld(dc,SCR_MAP,benches[i][0],benches[i][1]);
    const int lamps[16][2]={{760,690},{980,690},{1210,690},{1690,690},{1900,690},{2340,690},{610,900},{1505,900},{2185,900},{1505,1270},{910,1080},{1230,1080},{1780,520},{1780,920},{2320,1180},{615,1260}};
    for(int i=0;i<16;i++)drawLampWorld(dc,SCR_MAP,lamps[i][0],lamps[i][1]);

    // 入口贴纸
    const int ex[3]={510,1485,2175},ey[3]={610,625,875};const WCHAR* en[3]={L"宿舍入口",L"图书馆入口",L"竞技场入口"};
    const int exoff[3]={0,0,0},eyoff[3]={-52,-52,-78};
    for(int i=0;i<3;i++){int x=sxFor(SCR_MAP,ex[i])+exoff[i],y=syFor(SCR_MAP,ey[i])+eyoff[i];roundedFill(dc,R(x-68,y-26,x+68,y+26),RGBc(255,238,164),RGBc(126,99,45),13);text(dc,en[i],R(x-64,y-23,x+64,y),gFontSmall,RGBc(75,62,39),DT_CENTER|DT_VCENTER|DT_SINGLELINE);text(dc,L"空格进入",R(x-64,y,x+64,y+21),gFontSmall,RGBc(117,83,38),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}
    for(int i=0;i<3;i++)drawTaskPoint(dc,kTaskPoints[i]);
    drawChestsForCurrentScreen(dc);
    drawNpcsForCurrentScreen(dc);for(int ci=0;ci<gChestCount;ci++){TreasureChest& ch=gChests[ci];if(ch.collected||!worldPointVisible(gScreen,ch.x,ch.y,60))continue;int cx=sxFor(gScreen,ch.x),cy=syFor(gScreen,ch.y);COLORREF cc[3]={RGBc(184,143,74),RGBc(168,131,198),RGBc(219,169,56)};roundedFill(dc,R(cx-16,cy-8,cx+16,cy+14),cc[ch.tier],RGBc(92,67,32),6);roundedFill(dc,R(cx-6,cy-14,cx+6,cy-8),RGBc(139,103,47),RGBc(92,67,32),3);if(chestNearPlayer()==ci){roundedFill(dc,R(cx-40,cy-40,cx+40,cy-28),RGBc(250,242,200),RGBc(120,91,43),8);text(dc,L"按空格收集",R(cx-38,cy-41,cx+38,cy-27),gFontSmall,RGBc(71,61,43),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}}
    drawPlayerOnMap(dc);
    endWorldClip(dc,saved);

    panel(dc,R(260,168,650,232),RGBc(25,43,55));
    text(dc,L"WASD / 方向键移动 · Shift 奔跑",R(275,174,635,199),gFontSmall,RGBc(224,236,246),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    text(dc,L"E 任务 · 空格进入地点 · 靠近宝箱自动拾取",R(270,201,640,226),gFontSmall,RGBc(172,205,226),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    WCHAR pos[120];wcopy(pos,L"世界坐标 X:",120);appendInt(pos,gMapX,120);wcat(pos,L" Y:",120);appendInt(pos,gMapY,120);
    panel(dc,R(985,170,1225,225),RGBc(25,43,55));text(dc,pos,R(995,180,1215,210),gFontSmall,RGBc(245,210,111),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    int nearNpc=npcNearPlayer();int near=taskNearPlayer();
    if(nearNpc>=0){WCHAR info[190];wcopy(info,L"遇到 NPC：",190);wcat(info,kNpcs[nearNpc].name,190);wcat(info,L" · 按 E 对话",190);panel(dc,R(390,585,1090,635),RGBc(36,54,70));text(dc,info,R(405,593,1075,627),gFontBody,RGBc(166,225,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}
    else if(near>=0){int st=gPlayer.quest[near];WCHAR info[190];wcopy(info,L"发现任务贴纸：",190);wcat(info,kTaskPoints[near].name,190);wcat(info,L" · ",190);wcat(info,st==0?L"按 E 接受":(st==1?L"按 E 查看进度":L"按 E 领取并刷新下一轮"),190);panel(dc,R(390,585,1090,635),RGBc(36,54,70));text(dc,info,R(405,593,1075,627),gFontBody,RGBc(252,238,173),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}
    else {int loc=locationNearPlayer();if(loc>=0){const WCHAR* info[3]={L"宿舍入口：按空格进入多元任务地图",L"图书馆入口：按空格进入多元任务地图",L"竞技场入口：按空格进入追击战斗地图"};panel(dc,R(390,585,1090,635),RGBc(36,54,70));text(dc,info[loc],R(405,593,1075,627),gFontBody,RGBc(225,238,250),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}}
}

static void drawFullPlayerStrip(HDC dc){
    panel(dc,R(40,95,1240,145),RGBc(29,43,62));
    WCHAR b[100];wcopy(b,L"角色：",100);wcat(b,kHeroNames[gSelectedHero],100);
    text(dc,b,R(65,105,280,136),gFontBody,RGBc(235,242,250),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    statText(dc,L"等级 ",gPlayer.level,300,106,RGBc(103,195,255));
    if(gCoinSprite)drawBitmapAsset(dc,gCoinSprite,96,96,425,98,26,26);statText(dc,L"金币 ",gPlayer.gold,455,106,RGBc(246,194,83));
    bar(dc,R(650,110,930,132),gPlayer.hp,gPlayer.maxHp,RGBc(79,205,133),L"HP");
    bar(dc,R(960,110,1210,132),gPlayer.exp,100,RGBc(101,161,255),L"EXP");
}
static int interiorSceneIndex(){return gScreen==SCR_DORM?0:(gScreen==SCR_LIBRARY?1:-1);}
static int interiorCounterSlot(){return gScreen==SCR_DORM?0:3;}
static int interiorDoneCount(){int slot=interiorCounterSlot();return slot>=0?gPlayer.interiorTask[slot]:0;}
static int currentInteriorTaskType(){int scene=interiorSceneIndex();if(scene<0)return -1;return scene*TASKS_PER_SCENE+(interiorDoneCount()%TASKS_PER_SCENE);}
static InteriorTaskPoint currentInteriorTaskPoint(){
    InteriorTaskPoint t{};int scene=interiorSceneIndex(),done=interiorDoneCount();if(scene<0){t.x=t.y=0;t.stateIndex=-1;t.name=L"";t.npc=L"";return t;}
    int local=done%TASKS_PER_SCENE;int taskIndex=scene*TASKS_PER_SCENE+local;
    if(scene==0){t.x=kDormTaskSpots[local][0];t.y=kDormTaskSpots[local][1];}
    else {t.x=kLibraryTaskSpots[local][0];t.y=kLibraryTaskSpots[local][1];}
    t.stateIndex=taskIndex;t.name=taskTitleForIndex(taskIndex);t.npc=taskNpcForIndex(taskIndex);return t;
}
static void drawInteriorTaskPoint(HDC dc,const InteriorTaskPoint& t){
    if(t.stateIndex<0||!worldPointVisible(gScreen,t.x,t.y,180))return;
    int x=sxFor(gScreen,t.x),y=syFor(gScreen,t.y),pulse=4+(gMapPulse<20?gMapPulse/4:(40-gMapPulse)/4);COLORREF c=gScreen==SCR_DORM?RGBc(255,183,83):RGBc(89,194,255);
    // 立体任务台 + 发光标记
    solidEllipse(dc,R(x-42-pulse,y-28-pulse,x+42+pulse,y+56+pulse),RGBc(39,55,66),c);
    roundedFill(dc,R(x-34,y-12,x+34,y+56),RGBc(250,244,222),c,13);
    fill(dc,R(x-28,y+30,x+28,y+48),RGBc(84,69,63));
    text(dc,L"!",R(x-28,y-19,x+28,y+27),gFontTitle,c,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    const WCHAR* mode=taskModeForIndex(t.stateIndex)==0?L"拖拽整理":(taskModeForIndex(t.stateIndex)==1?L"顺序操作":L"节奏挑战");
    WCHAR sub[120];wcopy(sub,t.npc,120);wcat(sub,L" · ",120);wcat(sub,mode,120);
    drawStickerLabel(dc,R(x-125,y+68,x+125,y+132),t.name,sub,c);
    roundedFill(dc,R(x-70,y+137,x+70,y+162),RGBc(34,48,61),c,10);text(dc,L"靠近按 E",R(x-70,y+137,x+70,y+162),gFontSmall,RGBc(248,250,252),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
}
// 自动任务导航：在超大室内地图中持续显示方向光标、距离与移动光点。
// 角色无需打开菜单，只要进入宿舍或图书馆，就能沿着光标找到当前无限任务。
static int approxGuideDistance(int dx,int dy){
    dx=absi(dx);dy=absi(dy);int hi=maxi(dx,dy),lo=dx+dy-hi;return hi+lo/2;
}
static void guideDirection8(int dx,int dy,int* outX,int* outY){
    int adx=absi(dx),ady=absi(dy),sx=dx<0?-1:(dx>0?1:0),sy=dy<0?-1:(dy>0?1:0);
    if(adx*2<ady){*outX=0;*outY=sy;}
    else if(ady*2<adx){*outX=sx;*outY=0;}
    else {*outX=sx;*outY=sy;}
    if(*outX==0&&*outY==0)*outY=-1;
}
static void drawGuideChevron(HDC dc,int cx,int cy,int dx,int dy,COLORREF c){
    int dirX=0,dirY=0;guideDirection8(dx,dy,&dirX,&dirY);
    int pulse=2+(gMapPulse<20?gMapPulse/5:(40-gMapPulse)/5),len=22+pulse;
    solidEllipse(dc,R(cx-25-pulse,cy-25-pulse,cx+25+pulse,cy+25+pulse),RGBc(31,47,61),c);
    solidEllipse(dc,R(cx-17,cy-17,cx+17,cy+17),RGBc(244,249,252),c);
    int tipX=cx+dirX*len,tipY=cy+dirY*len;
    int baseX=tipX-dirX*13,baseY=tipY-dirY*13,perpX=-dirY,perpY=dirX;
    line(dc,cx-dirX*7,cy-dirY*7,tipX,tipY,c,6);
    line(dc,tipX,tipY,baseX+perpX*10,baseY+perpY*10,c,5);
    line(dc,tipX,tipY,baseX-perpX*10,baseY-perpY*10,c,5);
}
static void drawGuideBreadcrumbs(HDC dc,Screen sc,int targetX,int targetY,COLORREF c){
    int l=viewLeftFor(sc),t=viewTopFor(sc),r=viewRightFor(sc),b=viewBottomFor(sc);
    int px=sxFor(sc,playerWorldXFor(sc)),py=syFor(sc,playerWorldYFor(sc));
    int tx=sxFor(sc,targetX),ty=syFor(sc,targetY),phase=(gMapPulse/4)%7;
    for(int i=1;i<=7;i++){
        int x=px+(tx-px)*i/8,y=py+(ty-py)*i/8;
        if(x<l+18||x>r-18||y<t+18||y>b-18)continue;
        int rad=((i+phase)%7)==0?8:5;
        solidEllipse(dc,R(x-rad,y-rad,x+rad,y+rad),RGBc(245,249,252),c);
    }
}
static void drawTaskGuideOverlay(HDC dc,Screen sc,const InteriorTaskPoint& task){
    if(task.stateIndex<0||(sc!=SCR_DORM&&sc!=SCR_LIBRARY))return;
    COLORREF c=sc==SCR_DORM?RGBc(255,186,75):RGBc(82,198,255);
    int px=playerWorldXFor(sc),py=playerWorldYFor(sc),dx=task.x-px,dy=task.y-py;
    int dist=approxGuideDistance(dx,dy),l=viewLeftFor(sc),t=viewTopFor(sc),r=viewRightFor(sc),b=viewBottomFor(sc);
    int rawX=sxFor(sc,task.x),rawY=syFor(sc,task.y);
    drawGuideBreadcrumbs(dc,sc,task.x,task.y,c);
    bool visible=rawX>=l+55&&rawX<=r-55&&rawY>=t+55&&rawY<=b-55;
    int gx=0,gy=0,arrowDx=dx,arrowDy=dy;
    if(visible){
        gx=clampi(rawX,l+65,r-65);gy=clampi(rawY-92,t+65,b-65);arrowDx=rawX-gx;arrowDy=rawY-gy;
        int ring=38+(gMapPulse<20?gMapPulse/3:(40-gMapPulse)/3),arm=14;
        line(dc,rawX-ring,rawY-ring,rawX-ring+arm,rawY-ring,c,3);line(dc,rawX-ring,rawY-ring,rawX-ring,rawY-ring+arm,c,3);
        line(dc,rawX+ring,rawY-ring,rawX+ring-arm,rawY-ring,c,3);line(dc,rawX+ring,rawY-ring,rawX+ring,rawY-ring+arm,c,3);
        line(dc,rawX-ring,rawY+ring,rawX-ring+arm,rawY+ring,c,3);line(dc,rawX-ring,rawY+ring,rawX-ring,rawY+ring-arm,c,3);
        line(dc,rawX+ring,rawY+ring,rawX+ring-arm,rawY+ring,c,3);line(dc,rawX+ring,rawY+ring,rawX+ring,rawY+ring-arm,c,3);
    }else{
        gx=clampi(rawX,l+62,r-62);gy=clampi(rawY,t+62,b-62);
    }
    drawGuideChevron(dc,gx,gy,arrowDx,arrowDy,c);
    roundedFill(dc,R(r-292,t+10,r-12,t+86),RGBc(27,43,58),c,14);
    text(dc,L"任务导航光标",R(r-275,t+16,r-30,t+42),gFontBody,c,DT_LEFT|DT_VCENTER|DT_SINGLELINE);
    WCHAR info[220];wcopy(info,task.name,220);wcat(info,L" · ",220);
    if(dist<=75)wcat(info,L"已到达，按 E 开始",220);
    else {wcat(info,L"约 ",220);appendInt(info,dist/12+1,220);wcat(info,L" 步 · 跟随光点",220);}
    text(dc,info,R(r-275,t+43,r-30,t+78),gFontSmall,RGBc(232,240,248),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
}
static int interiorTaskNearPlayer(){
    if(gScreen!=SCR_DORM&&gScreen!=SCR_LIBRARY)return -1;InteriorTaskPoint t=currentInteriorTaskPoint();int dx=gAreaX-t.x,dy=gAreaY-t.y;return dx*dx+dy*dy<=65*65?0:-1;
}
static bool nearAreaExit(){
    int ex=gScreen==SCR_DORM?1000:(gScreen==SCR_LIBRARY?1200:120);int ey=gScreen==SCR_DORM?1220:(gScreen==SCR_LIBRARY?1410:1280);int dx=gAreaX-ex,dy=gAreaY-ey;return dx*dx+dy*dy<=75*75;
}
static void drawAreaExit(HDC dc){
    int ex=gScreen==SCR_DORM?1000:(gScreen==SCR_LIBRARY?1200:120);int ey=gScreen==SCR_DORM?1220:(gScreen==SCR_LIBRARY?1410:1280);int x=sxFor(gScreen,ex),y=syFor(gScreen,ey);
    roundedFill(dc,R(x-72,y-25,x+72,y+25),RGBc(255,232,148),RGBc(119,91,43),14);text(dc,L"出口  ·  空格",R(x-72,y-25,x+72,y+25),gFontSmall,RGBc(66,57,43),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
}
static void drawDormMap(HDC dc){
    drawHeader(dc,L"超大宿舍地图",L"自动任务导航已开启：光标、移动光点和距离会持续指向当前任务");drawFullPlayerStrip(dc);
    fill(dc,R(AREA_VIEW_L,AREA_VIEW_T,AREA_VIEW_R,AREA_VIEW_B),RGBc(182,149,114));rectOutline(dc,R(AREA_VIEW_L,AREA_VIEW_T,AREA_VIEW_R,AREA_VIEW_B),RGBc(111,84,62),1);
    int saved=beginWorldClip(dc,SCR_DORM);
    fill(dc,worldRect(SCR_DORM,0,0,DORM_WORLD_W,DORM_WORLD_H),RGBc(188,154,119));
    for(int y=60;y<DORM_WORLD_H;y+=70)line(dc,sxFor(SCR_DORM,20),syFor(SCR_DORM,y),sxFor(SCR_DORM,DORM_WORLD_W-20),syFor(SCR_DORM,y),RGBc(204,171,137),1);
    // 宿舍区域分区：床铺、书桌、休息区、洗衣区
    const RECT beds[8]={R(90,110,350,220),R(520,110,780,220),R(1220,110,1480,220),R(1650,110,1910,220),R(90,780,350,900),R(520,780,780,900),R(1220,780,1480,900),R(1650,780,1910,900)};
    for(int i=0;i<8;i++){RECT sr=worldRect(SCR_DORM,beds[i].left,beds[i].top,beds[i].right,beds[i].bottom);roundedFill(dc,sr,RGBc(90,127,165),RGBc(61,77,93),10);RECT pillow=R(sr.left+12,sr.top+10,sr.left+72,sr.top+42);roundedFill(dc,pillow,RGBc(238,233,210),RGBc(202,196,177),8);}
    const RECT desks[6]={R(280,300,520,430),R(750,300,990,430),R(1080,300,1320,430),R(1500,300,1740,430),R(570,960,830,1080),R(1280,960,1540,1080)};
    for(int i=0;i<6;i++){RECT sr=worldRect(SCR_DORM,desks[i].left,desks[i].top,desks[i].right,desks[i].bottom);roundedFill(dc,sr,RGBc(131,83,51),RGBc(89,58,40),8);fill(dc,R(sr.left+18,sr.top+16,sr.right-18,sr.top+34),RGBc(177,116,73));}
    RECT lounge=worldRect(SCR_DORM,760,520,1240,800);roundedFill(dc,lounge,RGBc(125,91,114),RGBc(88,61,81),24);int lcX=sxFor(SCR_DORM,1000),lcY=syFor(SCR_DORM,650);drawStickerLabel(dc,R(lcX-145,lcY-55,lcX+145,lcY+10),L"公共休息区",L"跑动探索 · 任务会随机换位置",RGBc(177,113,156));
    RECT wash=worldRect(SCR_DORM,1540,930,1910,1180);roundedFill(dc,wash,RGBc(123,151,158),RGBc(77,104,111),18);int wx=sxFor(SCR_DORM,1725),wy=syFor(SCR_DORM,1045);drawStickerLabel(dc,R(wx-120,wy-45,wx+120,wy+15),L"洗衣区",L"生活委员常在这里",RGBc(84,151,169));
    const int plants[10][2]={{420,560},{650,650},{1400,600},{1780,580},{360,1110},{950,1030},{1120,1100},{1850,420},{140,520},{1880,1220}};for(int i=0;i<10;i++)drawTreeWorld(dc,SCR_DORM,plants[i][0],plants[i][1],1);
    InteriorTaskPoint t=currentInteriorTaskPoint();drawInteriorTaskPoint(dc,t);drawChestsForCurrentScreen(dc);drawNpcsForCurrentScreen(dc);for(int ci=0;ci<gChestCount;ci++){TreasureChest& ch=gChests[ci];if(ch.collected||!worldPointVisible(gScreen,ch.x,ch.y,60))continue;int cx=sxFor(gScreen,ch.x),cy=syFor(gScreen,ch.y);COLORREF cc[3]={RGBc(184,143,74),RGBc(168,131,198),RGBc(219,169,56)};roundedFill(dc,R(cx-16,cy-8,cx+16,cy+14),cc[ch.tier],RGBc(92,67,32),6);roundedFill(dc,R(cx-6,cy-14,cx+6,cy-8),RGBc(139,103,47),RGBc(92,67,32),3);if(chestNearPlayer()==ci){roundedFill(dc,R(cx-40,cy-40,cx+40,cy-28),RGBc(250,242,200),RGBc(120,91,43),8);text(dc,L"按空格收集",R(cx-38,cy-41,cx+38,cy-27),gFontSmall,RGBc(71,61,43),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}}drawAreaExit(dc);drawPlayerInArea(dc);endWorldClip(dc,saved);
    int done=interiorDoneCount();WCHAR stat[220];wcopy(stat,L"宿舍已完成：",220);appendInt(stat,done,220);wcat(stat,L" 个 · 20任务循环 ",220);appendInt(stat,done%TASKS_PER_SCENE+1,220);wcat(stat,L"/20 · 当前：",220);wcat(stat,t.name,220);
    panel(dc,R(325,165,955,216),RGBc(36,51,66));text(dc,stat,R(340,171,940,207),gFontBody,RGBc(255,226,154),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    panel(dc,R(365,575,915,625),RGBc(37,54,70));int nearNpc=npcNearPlayer();int near=interiorTaskNearPlayer();
    if(nearNpc>=0){WCHAR b[180];wcopy(b,L"遇到 NPC：",180);wcat(b,kNpcs[nearNpc].name,180);wcat(b,L" · 按 E 对话",180);text(dc,b,R(380,583,900,617),gFontBody,RGBc(166,225,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}
    else if(near>=0){WCHAR b[180];wcopy(b,L"发现任务：",180);wcat(b,t.name,180);wcat(b,L"  ·  按 E 开始挑战",180);text(dc,b,R(380,583,900,617),gFontBody,RGBc(252,238,173),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}
    else if(nearAreaExit())text(dc,L"按空格返回校园地图",R(380,583,900,617),gFontBody,RGBc(230,240,250),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    else text(dc,L"跟随金色导航光标与移动光点前往当前任务；NPC 仍可按 E 对话",R(380,583,900,617),gFontSmall,RGBc(194,218,235),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawTaskGuideOverlay(dc,SCR_DORM,t);
}
static void drawLibraryMap(HDC dc){
    drawHeader(dc,L"超大图书馆地图",L"自动任务导航已开启：跟随蓝色光标与移动光点寻找当前任务");drawFullPlayerStrip(dc);
    fill(dc,R(AREA_VIEW_L,AREA_VIEW_T,AREA_VIEW_R,AREA_VIEW_B),RGBc(126,151,160));rectOutline(dc,R(AREA_VIEW_L,AREA_VIEW_T,AREA_VIEW_R,AREA_VIEW_B),RGBc(72,96,106),1);
    int saved=beginWorldClip(dc,SCR_LIBRARY);fill(dc,worldRect(SCR_LIBRARY,0,0,LIB_WORLD_W,LIB_WORLD_H),RGBc(190,183,157));
    // 多排书架与宽通道
    const RECT shelves[18]={R(120,120,320,520),R(470,120,670,520),R(820,120,1020,520),R(1170,120,1370,520),R(1520,120,1720,520),R(1870,120,2070,520),
        R(120,720,320,1120),R(470,720,670,1120),R(820,720,1020,1120),R(1170,720,1370,1120),R(1520,720,1720,1120),R(1870,720,2070,1120),
        R(2140,150,2310,500),R(2140,760,2310,1110),R(360,1240,730,1360),R(860,1240,1230,1360),R(1360,1240,1730,1360),R(1860,1240,2220,1360)};
    for(int i=0;i<18;i++){RECT sr=worldRect(SCR_LIBRARY,shelves[i].left,shelves[i].top,shelves[i].right,shelves[i].bottom);roundedFill(dc,sr,RGBc(91,61,42),RGBc(57,39,29),8);for(int y=sr.top+34;y<sr.bottom;y+=52)line(dc,sr.left+10,y,sr.right-10,y,RGBc(211,153,88),4);}
    RECT search=worldRect(SCR_LIBRARY,970,550,1430,680);roundedFill(dc,search,RGBc(84,114,128),RGBc(55,80,92),16);int scx=sxFor(SCR_LIBRARY,1200),scy=syFor(SCR_LIBRARY,610);drawStickerLabel(dc,R(scx-145,scy-40,scx+145,scy+25),L"智能检索台",L"资料任务常在附近刷新",RGBc(83,162,195));
    RECT reading=worldRect(SCR_LIBRARY,1760,1160,2320,1420);roundedFill(dc,reading,RGBc(115,143,151),RGBc(70,99,108),20);int rx=sxFor(SCR_LIBRARY,2040),ry=syFor(SCR_LIBRARY,1260);drawStickerLabel(dc,R(rx-130,ry-40,rx+130,ry+25),L"安静自习区",L"完成任务持续获得经验",RGBc(90,184,188));
    const int lamps[12][2]={{390,600},{740,600},{1090,600},{1440,600},{1790,600},{2110,600},{390,1180},{740,1180},{1090,1180},{1440,1180},{1790,1180},{2110,1180}};for(int i=0;i<12;i++)drawLampWorld(dc,SCR_LIBRARY,lamps[i][0],lamps[i][1]);
    InteriorTaskPoint t=currentInteriorTaskPoint();drawInteriorTaskPoint(dc,t);drawChestsForCurrentScreen(dc);drawNpcsForCurrentScreen(dc);for(int ci=0;ci<gChestCount;ci++){TreasureChest& ch=gChests[ci];if(ch.collected||!worldPointVisible(gScreen,ch.x,ch.y,60))continue;int cx=sxFor(gScreen,ch.x),cy=syFor(gScreen,ch.y);COLORREF cc[3]={RGBc(184,143,74),RGBc(168,131,198),RGBc(219,169,56)};roundedFill(dc,R(cx-16,cy-8,cx+16,cy+14),cc[ch.tier],RGBc(92,67,32),6);roundedFill(dc,R(cx-6,cy-14,cx+6,cy-8),RGBc(139,103,47),RGBc(92,67,32),3);if(chestNearPlayer()==ci){roundedFill(dc,R(cx-40,cy-40,cx+40,cy-28),RGBc(250,242,200),RGBc(120,91,43),8);text(dc,L"按空格收集",R(cx-38,cy-41,cx+38,cy-27),gFontSmall,RGBc(71,61,43),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}}drawAreaExit(dc);drawPlayerInArea(dc);endWorldClip(dc,saved);
    int done=interiorDoneCount();WCHAR stat[230];wcopy(stat,L"图书馆已完成：",230);appendInt(stat,done,230);wcat(stat,L" 个 · 20任务循环 ",230);appendInt(stat,done%TASKS_PER_SCENE+1,230);wcat(stat,L"/20 · 当前：",230);wcat(stat,t.name,230);
    panel(dc,R(325,165,955,216),RGBc(36,51,66));text(dc,stat,R(340,171,940,207),gFontBody,RGBc(166,225,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    panel(dc,R(365,575,915,625),RGBc(37,54,70));int nearNpc=npcNearPlayer();int near=interiorTaskNearPlayer();
    if(nearNpc>=0){WCHAR b[180];wcopy(b,L"遇到 NPC：",180);wcat(b,kNpcs[nearNpc].name,180);wcat(b,L" · 按 E 对话",180);text(dc,b,R(380,583,900,617),gFontBody,RGBc(166,225,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}
    else if(near>=0){WCHAR b[180];wcopy(b,L"发现任务：",180);wcat(b,t.name,180);wcat(b,L"  ·  按 E 开始挑战",180);text(dc,b,R(380,583,900,617),gFontBody,RGBc(252,238,173),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}
    else if(nearAreaExit())text(dc,L"按空格返回校园地图",R(380,583,900,617),gFontBody,RGBc(230,240,250),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    else text(dc,L"跟随蓝色导航光标与移动光点穿过书架通道，快速找到当前任务",R(380,583,900,617),gFontSmall,RGBc(194,218,235),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawTaskGuideOverlay(dc,SCR_LIBRARY,t);
}
static void drawArenaEnemy(HDC dc,const ArenaEnemy& e){
    if(!e.alive||!worldPointVisible(SCR_ARENA,e.x,e.y,120))return;int x=sxFor(SCR_ARENA,e.x),y=syFor(SCR_ARENA,e.y);
    COLORREF base=e.type==0?RGBc(232,143,71):(e.type==1?RGBc(151,90,199):RGBc(211,70,82));COLORREF c=e.flashTicks>0?RGBc(255,246,211):base;
    if(e.type==0){
        solidEllipse(dc,R(x-27,y-26,x+27,y+27),c,RGBc(84,50,42));fill(dc,R(x-18,y+18,x-5,y+35),RGBc(76,58,54));fill(dc,R(x+5,y+18,x+18,y+35),RGBc(76,58,54));
        solidEllipse(dc,R(x-17,y-15,x-4,y-3),RGBc(255,244,221),RGBc(75,52,45));solidEllipse(dc,R(x+4,y-15,x+17,y-3),RGBc(255,244,221),RGBc(75,52,45));
    }else if(e.type==1){
        roundedFill(dc,R(x-28,y-23,x+28,y+25),c,RGBc(73,43,91),10);line(dc,x,y-22,x,y+24,RGBc(229,198,255),2);solidEllipse(dc,R(x-10,y-38,x+10,y-18),RGBc(195,130,245),RGBc(245,221,255));
        solidEllipse(dc,R(x-19,y-12,x-6,y+1),RGBc(251,238,255),RGBc(68,42,82));solidEllipse(dc,R(x+6,y-12,x+19,y+1),RGBc(251,238,255),RGBc(68,42,82));
    }else{
        solidEllipse(dc,R(x-31,y-28,x+31,y+30),c,RGBc(83,42,49));
        line(dc,x-20,y-20,x-34,y-42,RGBc(245,215,160),7);line(dc,x+20,y-20,x+34,y-42,RGBc(245,215,160),7);
        solidEllipse(dc,R(x-18,y-14,x-4,y),RGBc(255,231,216),RGBc(70,42,45));solidEllipse(dc,R(x+4,y-14,x+18,y),RGBc(255,231,216),RGBc(70,42,45));
    }
    RECT hp=R(x-40,y-48,x+40,y-40);fill(dc,hp,RGBc(56,45,49));RECT f=hp;f.right=hp.left+(hp.right-hp.left)*clampi(e.hp,0,e.maxHp)/(e.maxHp?e.maxHp:1);fill(dc,f,e.type==0?RGBc(244,158,73):(e.type==1?RGBc(184,102,229):RGBc(232,75,91)));rectOutline(dc,hp,RGBc(233,218,201),1);
    const WCHAR* role=e.type==0?L"近战追击":(e.type==1?L"远程法球":L"蓄力冲锋");roundedFill(dc,R(x-48,y+38,x+48,y+61),RGBc(37,43,55),base,9);text(dc,role,R(x-48,y+38,x+48,y+61),gFontSmall,RGBc(244,246,250),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    if(e.type==0&&e.attackFxTicks>0){line(dc,x-38,y-8,x+42,y+22,RGBc(255,223,159),5);line(dc,x-25,y-25,x+45,y+9,RGBc(255,118,90),3);}
    if(e.type==2&&e.aiState==1){int tx=sxFor(SCR_ARENA,e.targetX),ty=syFor(SCR_ARENA,e.targetY);int pulse=10+(e.stateTicks%18);solidEllipse(dc,R(tx-48-pulse,ty-48-pulse,tx+48+pulse,ty+48+pulse),RGBc(107,52,57),RGBc(255,110,110));line(dc,x,y,tx,ty,RGBc(255,149,112),3);}
    if(e.type==2&&e.aiState==2){line(dc,x,y,sxFor(SCR_ARENA,e.targetX),syFor(SCR_ARENA,e.targetY),RGBc(255,204,126),7);}
}
static void cooldownText(HDC dc,const WCHAR* key,const WCHAR* name,int cd,RECT r){
    WCHAR b[100];wcopy(b,key,100);wcat(b,L" ",100);wcat(b,name,100);if(cd>0){wcat(b,L"  ",100);appendInt(b,(cd+59)/60,100);wcat(b,L"秒",100);}text(dc,b,r,gFontSmall,cd>0?RGBc(135,150,166):RGBc(242,245,250),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
}
static void drawArenaProjectiles(HDC dc){
    for(int i=0;i<72;i++)if(gArena.projectile[i].active&&worldPointVisible(SCR_ARENA,gArena.projectile[i].x,gArena.projectile[i].y,80)){
        ArenaProjectile& p=gArena.projectile[i];int x=sxFor(SCR_ARENA,p.x),y=syFor(SCR_ARENA,p.y);int tx=x-p.vx*4,ty=y-p.vy*4;
        line(dc,tx,ty,x,y,RGBc(210,159,255),6);solidEllipse(dc,R(x-p.radius,y-p.radius,x+p.radius,y+p.radius),RGBc(177,91,235),RGBc(245,218,255));solidEllipse(dc,R(x-5,y-5,x+5,y+5),RGBc(255,237,255),RGBc(255,237,255));
    }
}
static void drawDamagePopups(HDC dc){
    for(int i=0;i<48;i++)if(gArena.popup[i].active){
        DamagePopup& p=gArena.popup[i];if(!worldPointVisible(SCR_ARENA,p.x,p.y,140))continue;
        WCHAR b[60];b[0]=0;if(p.heal==2)wcat(b,L"EXP +",60);else wcat(b,p.heal==1?L"+":L"-",60);appendInt(b,p.value,60);
        int rise=(45-p.ticks)/2;int x=sxFor(SCR_ARENA,p.x),y=syFor(SCR_ARENA,p.y);RECT rr=R(x-75,y-60-rise,x+75,y-20-rise);
        COLORREF c=p.heal==2?RGBc(105,190,255):(p.heal==1?RGBc(109,242,154):RGBc(255,102,102));
        text(dc,b,rr,gFontH1,c,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }
}
static void drawArenaLevelSelect(HDC dc){
    drawHeader(dc,L"竞技场关卡",L"不再手动选择怪兽：每关按战斗力、数量和攻击成长自动编排");drawFullPlayerStrip(dc);
    fill(dc,R(0,150,1280,720),RGBc(18,28,43));
    int unlocked=arenaUnlockedStage(),startStage=gArenaStagePage*ARENA_LEVELS_PER_PAGE+1;
    WCHAR status[180]=L"已解锁至第 ";appendInt(status,unlocked,180);wcat(status,L" 关 · 当前选择第 ",180);appendInt(status,gArenaStage,180);wcat(status,L" 关",180);
    panel(dc,R(320,160,960,202),RGBc(31,48,67));text(dc,status,R(335,166,945,196),gFontBody,RGBc(245,218,135),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    for(int slot=0;slot<ARENA_LEVELS_PER_PAGE;slot++){
        int stage=startStage+slot;if(stage>ARENA_MAX_STAGE)continue;RECT cr=arenaStageCardRect(slot);bool open=stage<=unlocked,selected=stage==gArenaStage;
        COLORREF border=selected?RGBc(255,206,87):(open?RGBc(83,163,220):RGBc(74,82,94));
        roundedFill(dc,cr,open?RGBc(32,49,68):RGBc(29,34,43),border,15);
        WCHAR title[80]=L"第 ";appendInt(title,stage,80);wcat(title,L" 关",80);text(dc,title,R(cr.left+16,cr.top+9,cr.right-16,cr.top+39),gFontH1,open?RGBc(241,247,252):RGBc(120,128,140),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
        int c[3];arenaStageComposition(stage,c);WCHAR comp[150]=L"迟到怪×";appendInt(comp,c[0],150);wcat(comp,L"  作业魔王×",150);appendInt(comp,c[1],150);wcat(comp,L"  期末兽×",150);appendInt(comp,c[2],150);
        text(dc,comp,R(cr.left+16,cr.top+43,cr.right-12,cr.top+70),gFontSmall,open?RGBc(187,213,234):RGBc(100,108,120),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
        WCHAR diff[120]=L"总数 ";appendInt(diff,arenaStageEnemyCount(stage),120);wcat(diff,L" · 攻击成长 +",120);appendInt(diff,arenaStageAttackBonus(stage),120);
        if(stage>22)wcat(diff,L" · 数量封顶",120);text(dc,diff,R(cr.left+16,cr.top+72,cr.right-12,cr.top+98),gFontSmall,open?RGBc(246,196,111):RGBc(100,108,120),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
        if(!open)text(dc,L"未解锁",R(cr.right-95,cr.top+10,cr.right-15,cr.top+38),gFontSmall,RGBc(180,111,120),DT_RIGHT|DT_VCENTER|DT_SINGLELINE);
    }
    int totalPages=(ARENA_MAX_STAGE+ARENA_LEVELS_PER_PAGE-1)/ARENA_LEVELS_PER_PAGE;
    button(dc,R(65,650,255,695),L"返回校园");button(dc,R(380,650,535,695),L"上一页",gArenaStagePage>0);
    WCHAR pg[80]=L"第 ";appendInt(pg,gArenaStagePage+1,80);wcat(pg,L" / ",80);appendInt(pg,totalPages,80);wcat(pg,L" 页",80);text(dc,pg,R(535,650,690,695),gFontBody,RGBc(190,210,230),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    button(dc,R(690,650,845,695),L"下一页",gArenaStagePage<totalPages-1);bool selectedVisible=gArenaStage>=startStage&&gArenaStage<startStage+ARENA_LEVELS_PER_PAGE;button(dc,R(990,650,1215,695),L"进入所选关卡",gArenaStage<=unlocked&&selectedVisible);
}

static void drawArenaMap(HDC dc){
    WCHAR arenaSub[220]=L"第 ";appendInt(arenaSub,gArenaStage,220);wcat(arenaSub,L" 关 · 怪兽按战斗力排列 · 数量最高 18 只 · 达到上限后只提高攻击力",220);drawHeader(dc,L"大型竞技场",arenaSub);drawFullPlayerStrip(dc);
    fill(dc,R(AREA_VIEW_L,AREA_VIEW_T,AREA_VIEW_R,AREA_VIEW_B),RGBc(73,54,64));rectOutline(dc,R(AREA_VIEW_L,AREA_VIEW_T,AREA_VIEW_R,AREA_VIEW_B),RGBc(145,91,101),1);
    int saved=beginWorldClip(dc,SCR_ARENA);fill(dc,worldRect(SCR_ARENA,0,0,ARENA_WORLD_W,ARENA_WORLD_H),RGBc(105,68,77));
    RECT floor=worldRect(SCR_ARENA,60,60,2140,1340);roundedFill(dc,floor,RGBc(91,70,76),RGBc(229,180,127),24);
    for(int x=180;x<2100;x+=240)line(dc,sxFor(SCR_ARENA,x),syFor(SCR_ARENA,80),sxFor(SCR_ARENA,x),syFor(SCR_ARENA,1320),RGBc(104,78,83),1);
    for(int y=160;y<1320;y+=220)line(dc,sxFor(SCR_ARENA,80),syFor(SCR_ARENA,y),sxFor(SCR_ARENA,2120),syFor(SCR_ARENA,y),RGBc(104,78,83),1);
    const int px[8]={600,1100,1600,600,1600,850,1350,1900};const int py[8]={390,320,390,910,910,1180,1120,650};
    for(int i=0;i<8;i++){int x=sxFor(SCR_ARENA,px[i]),y=syFor(SCR_ARENA,py[i]);solidEllipse(dc,R(x-38,y-38,x+38,y+38),RGBc(119,104,99),RGBc(218,191,145));solidEllipse(dc,R(x-19,y-19,x+19,y+19),RGBc(84,75,77),RGBc(194,166,128));}
    drawChestsForCurrentScreen(dc);
    drawAreaExit(dc);
    int playerSX=sxFor(SCR_ARENA,gAreaX),playerSY=syFor(SCR_ARENA,gAreaY);
    if(gArena.playerHitFlashTicks>0)solidEllipse(dc,R(playerSX-38,playerSY-48,playerSX+38,playerSY+41),RGBc(135,49,58),RGBc(255,120,120));
    if(gArena.shieldTicks>0){int pulse=5+(gMapPulse<20?gMapPulse/3:(40-gMapPulse)/3);solidEllipse(dc,R(playerSX-46-pulse,playerSY-58-pulse,playerSX+46+pulse,playerSY+48+pulse),RGBc(45,88,119),RGBc(104,223,255));}
    drawPlayerInArea(dc);for(int i=0;i<gArena.enemyCount;i++)drawArenaEnemy(dc,gArena.enemy[i]);drawArenaProjectiles(dc);drawArenaDropFx(dc);
    if(gArena.effectTicks>0){int pxs=sxFor(SCR_ARENA,gAreaX),pys=syFor(SCR_ARENA,gAreaY),ex=sxFor(SCR_ARENA,gArena.effectX),ey=syFor(SCR_ARENA,gArena.effectY);
        if(gArena.effectType==1){solidEllipse(dc,R(ex-52,ey-52,ex+52,ey+52),RGBc(64,113,155),RGBc(221,241,255));line(dc,ex-58,ey+26,ex+58,ey-28,RGBc(198,235,255),7);}
        else if(gArena.effectType==2){solidEllipse(dc,R(ex-100,ey-100,ex+100,ey+100),RGBc(57,106,128),RGBc(122,225,245));line(dc,ex-90,ey,ex+90,ey,RGBc(203,247,255),6);line(dc,ex,ey-90,ex,ey+90,RGBc(203,247,255),6);}
        else if(gArena.effectType==3){line(dc,ex,ey,pxs,pys,RGBc(126,210,255),12);line(dc,ex,ey,pxs,pys,RGBc(238,250,255),4);}
        else if(gArena.effectType==4){line(dc,pxs,pys,ex,ey,RGBc(191,139,255),7);solidEllipse(dc,R(ex-28,ey-28,ex+28,ey+28),RGBc(122,70,190),RGBc(246,222,255));}
        else if(gArena.effectType==5){solidEllipse(dc,R(ex-105,ey-105,ex+105,ey+105),RGBc(85,58,139),RGBc(230,197,255));line(dc,ex-110,ey,ex+110,ey,RGBc(247,226,255),6);line(dc,ex,ey-110,ex,ey+110,RGBc(247,226,255),6);line(dc,ex-78,ey-78,ex+78,ey+78,RGBc(247,226,255),4);}
        else if(gArena.effectType==6){solidEllipse(dc,R(ex-42,ey-42,ex+42,ey+42),RGBc(73,57,129),RGBc(213,188,255));solidEllipse(dc,R(pxs-42,pys-42,pxs+42,pys+42),RGBc(73,57,129),RGBc(213,188,255));line(dc,ex,ey,pxs,pys,RGBc(188,148,255),5);}
        else if(gArena.effectType==7){solidEllipse(dc,R(ex-65,ey-65,ex+65,ey+65),RGBc(133,85,42),RGBc(255,205,112));line(dc,ex-68,ey,ex+68,ey,RGBc(255,239,190),8);}
        else if(gArena.effectType==8){line(dc,pxs,pys,ex,ey,RGBc(79,220,255),16);line(dc,pxs,pys,ex,ey,RGBc(236,254,255),5);solidEllipse(dc,R(ex-38,ey-38,ex+38,ey+38),RGBc(51,128,159),RGBc(160,241,255));}
        else if(gArena.effectType==9)solidEllipse(dc,R(pxs-62,pys-72,pxs+62,pys+60),RGBc(44,86,117),RGBc(120,232,255));}
    drawDamagePopups(dc);endWorldClip(dc,saved);
    bar(dc,R(250,170,520,195),gPlayer.hp,gPlayer.maxHp,RGBc(79,205,133),L"玩家");
    WCHAR info[180];wcopy(info,L"第 ",180);appendInt(info,gArenaStage,180);wcat(info,L" 关 · 怪兽剩余 ",180);appendInt(info,gArena.aliveCount,180);wcat(info,L"/",180);appendInt(info,gArena.enemyCount,180);wcat(info,L" · 攻击成长 +",180);appendInt(info,arenaStageAttackBonus(gArenaStage),180);text(dc,info,R(420,166,930,202),gFontBody,RGBc(255,214,139),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawStickerLabel(dc,R(940,165,1215,225),L"怪兽攻击图例",L"橙近战 · 紫远程 · 红冲锋",RGBc(226,119,105));
    int stageCount[3];arenaStageComposition(gArenaStage,stageCount);panel(dc,R(250,218,930,258),RGBc(35,49,65));
    WCHAR orderInfo[240]=L"自动编队：迟到怪×";appendInt(orderInfo,stageCount[0],240);wcat(orderInfo,L"   作业魔王×",240);appendInt(orderInfo,stageCount[1],240);wcat(orderInfo,L"   终极期末兽×",240);appendInt(orderInfo,stageCount[2],240);
    text(dc,orderInfo,R(265,222,915,252),gFontBody,RGBc(231,240,252),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    drawStickerLabel(dc,R(940,228,1215,278),gArena.enemyCount>=18?L"18只数量封顶":L"关卡自动增量",gArena.enemyCount>=18?L"后续只提高攻击力":L"数量与攻击同步提升",gArena.enemyCount>=18?RGBc(201,89,104):RGBc(89,166,221));
    int hero=clampi(gSelectedHero,0,2);panel(dc,R(250,615,1030,650),RGBc(31,43,56));cooldownText(dc,L"J",kHeroSkillNames[hero][0],gArena.attackCooldown,R(260,618,435,646));cooldownText(dc,L"K",kHeroSkillNames[hero][1],gArena.blastCooldown,R(440,618,625,646));cooldownText(dc,L"L",kHeroSkillNames[hero][2],gArena.dashCooldown,R(630,618,815,646));cooldownText(dc,L"Q",L"使用药水",0,R(820,618,1015,646));
    if(gArena.result!=0){panel(dc,R(380,300,900,480),RGBc(27,39,52));text(dc,gArena.result==1?L"挑战胜利！":L"挑战失败",R(410,320,870,375),gFontTitle,gArena.result==1?RGBc(96,224,150):RGBc(242,105,119),DT_CENTER|DT_VCENTER|DT_SINGLELINE);text(dc,gArena.result==1?L"胜利！按 N 挑战下一关，按 R 重玩本关，按 B 返回校园":L"挑战失败！按 R 重新挑战，按 B 直接返回校园，也可跑到出口离开",R(430,385,850,445),gFontBody,RGBc(215,226,239),DT_CENTER|DT_WORDBREAK);}
}

static COLORREF lootColor(int i){
    if(i==0)return RGBc(169,126,84);if(i==1)return RGBc(225,177,73);if(i==2)return RGBc(92,172,205);
    if(i==3)return RGBc(116,191,132);if(i==4)return RGBc(162,103,222);return RGBc(232,119,143);
}
static int warehouseTotalValue(){int total=0;for(int i=0;i<6;i++)total+=gPlayer.loot[i]*kLootValues[i];return total;}

static void drawInventory(HDC dc){
    drawHeader(dc,L"背包管理",L"消耗品与装备用于探索和战斗；任务掉落物统一存入“任务仓库”");
    drawSidebar(dc);drawPlayerStrip(dc);panel(dc,R(260,180,1210,610),RGBc(31,46,66));
    const WCHAR* n[3]={L"治疗药水",L"能量便当",L"强化装备"};const WCHAR* d[3]={L"恢复 45 点生命值",L"恢复 25 点生命并增加 5 经验",L"永久增加 5 点攻击力"};int q[3]={gPlayer.potion,gPlayer.food,gPlayer.equip};
    for(int i=0;i<3;i++){int y=220+i*105;fill(dc,R(290,y,1175,y+78),RGBc(40,57,78));roundedFill(dc,R(310,y+12,365,y+62),i==0?RGBc(78,201,132):(i==1?RGBc(246,190,80):RGBc(112,151,220)),RGBc(225,238,248),12);text(dc,n[i],R(390,y+7,650,y+38),gFontH1,RGBc(240,246,252),DT_LEFT|DT_VCENTER|DT_SINGLELINE);text(dc,d[i],R(390,y+40,760,y+68),gFontSmall,RGBc(164,181,203),DT_LEFT|DT_VCENTER|DT_SINGLELINE);WCHAR b[40];wcopy(b,L"数量：",40);appendInt(b,q[i],40);text(dc,b,R(770,y+18,900,y+56),gFontBody,RGBc(230,237,245),DT_CENTER|DT_VCENTER|DT_SINGLELINE);button(dc,R(930,y+18,1030,y+58),L"使用",q[i]>0);button(dc,R(1050,y+18,1150,y+58),L"删除",q[i]>0);}
    WCHAR drops[200];wcopy(drops,L"怪兽随机掉落统计：金币 ",200);appendInt(drops,gPlayer.monsterGoldDrops,200);wcat(drops,L" · 强化装备 ",200);appendInt(drops,gPlayer.monsterEquipDrops,200);wcat(drops,L" 件。任务材料仍自动进入仓库。",200);
    text(dc,drops,R(300,540,1165,590),gFontSmall,RGBc(246,194,83),DT_CENTER|DT_WORDBREAK);
}
static void drawWarehouse(HDC dc){
    drawHeader(dc,L"任务仓库",L"任务掉落物自动存放在这里，可查看数量、单价和总价值");
    drawSidebar(dc);drawPlayerStrip(dc);
    panel(dc,R(260,170,1210,228),RGBc(31,46,66));
    WCHAR summary[180];wcopy(summary,L"累计任务掉落：",180);appendInt(summary,gPlayer.totalTaskDrops,180);wcat(summary,L" 件   ·   仓库总估值：",180);appendInt(summary,warehouseTotalValue(),180);wcat(summary,L" 金币",180);
    text(dc,summary,R(290,180,1180,216),gFontH1,RGBc(246,194,83),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    for(int i=0;i<6;i++){
        int col=i%2,row=i/2;int x=260+col*475,y=250+row*112;
        panel(dc,R(x,y,x+450,y+92),RGBc(35,52,72));roundedFill(dc,R(x+18,y+18,x+78,y+76),lootColor(i),RGBc(230,238,246),14);
        text(dc,kLootNames[i],R(x+95,y+8,x+300,y+36),gFontH1,RGBc(240,246,252),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
        text(dc,kLootDesc[i],R(x+95,y+37,x+310,y+73),gFontSmall,RGBc(164,181,203),DT_LEFT|DT_WORDBREAK);
        WCHAR q[70];wcopy(q,L"数量 ",70);appendInt(q,gPlayer.loot[i],70);text(dc,q,R(x+315,y+12,x+432,y+38),gFontBody,RGBc(229,235,244),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        WCHAR v[90];wcopy(v,L"单价 ",90);appendInt(v,kLootValues[i],90);wcat(v,L" / 总值 ",90);appendInt(v,gPlayer.loot[i]*kLootValues[i],90);text(dc,v,R(x+308,y+45,x+438,y+78),gFontSmall,lootColor(i),DT_CENTER|DT_WORDBREAK);
    }
    text(dc,L"前往“虚拟商店”出售任务掉落物，可把仓库价值兑换成金币。",R(300,590,1170,625),gFontSmall,RGBc(174,207,229),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
}
static void drawShop(HDC dc){
    drawHeader(dc,L"虚拟商店",L"左侧购买补给；右侧出售任务掉落物并换取金币");
    drawSidebar(dc);drawPlayerStrip(dc);
    panel(dc,R(250,175,700,620),RGBc(31,46,66));text(dc,L"补给商店",R(275,190,675,230),gFontH1,RGBc(240,246,252),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    const WCHAR* n[3]={L"治疗药水",L"能量便当",L"强化装备"};int price[3]={35,50,120};
    for(int i=0;i<3;i++){int y=245+i*103;fill(dc,R(275,y,675,y+82),RGBc(40,57,78));text(dc,n[i],R(295,y+8,470,y+38),gFontBody,RGBc(240,246,252),DT_LEFT|DT_VCENTER|DT_SINGLELINE);WCHAR b[60];wcopy(b,L"售价 ",60);appendInt(b,price[i],60);wcat(b,L" 金币",60);text(dc,b,R(295,y+42,470,y+70),gFontSmall,RGBc(246,193,82),DT_LEFT|DT_VCENTER|DT_SINGLELINE);button(dc,R(500,y+20,645,y+63),L"购买",gPlayer.gold>=price[i]);}
    panel(dc,R(720,175,1220,620),RGBc(31,46,66));text(dc,L"任务掉落品收购",R(745,190,1195,230),gFontH1,RGBc(240,246,252),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    for(int i=0;i<6;i++){int y=240+i*55;fill(dc,R(745,y,1195,y+46),RGBc(40,57,78));roundedFill(dc,R(756,y+8,786,y+38),lootColor(i),lootColor(i),8);text(dc,kLootNames[i],R(800,y+4,945,y+42),gFontSmall,RGBc(239,245,251),DT_LEFT|DT_VCENTER|DT_SINGLELINE);WCHAR q[90];wcopy(q,L"×",90);appendInt(q,gPlayer.loot[i],90);wcat(q,L"  价值 ",90);appendInt(q,kLootValues[i],90);text(dc,q,R(945,y+4,1060,y+42),gFontSmall,RGBc(246,193,82),DT_CENTER|DT_VCENTER|DT_SINGLELINE);button(dc,R(1070,y+6,1180,y+40),L"出售 1 个",gPlayer.loot[i]>0);}
    button(dc,R(850,580,1110,615),L"一键出售全部掉落物",warehouseTotalValue()>0);
}
static int systemQuestCycleSlot(int i){return i==0?1:(i==1?2:4);}
static int systemQuestCycle(int i){return gPlayer.interiorTask[systemQuestCycleSlot(i)];}
static int systemQuestTarget(int i){
    int c=systemQuestCycle(i);
    if(i==1)return 3+c*2;
    int n=c+1;return n*(n+1)/2;
}
static int systemQuestProgress(int i){return i==0?gPlayer.wins:(i==1?gPlayer.level:gPlayer.interiorTask[5]);}
static void formatGrowthScore(WCHAR* out,int score,int cap){
    int lv=score/100,ep=score%100;wcopy(out,L"Lv.",cap);appendInt(out,lv,cap);wcat(out,L" +",cap);appendInt(out,ep,cap);wcat(out,L" EXP",cap);
}
static void drawQuests(HDC dc){
    drawHeader(dc,L"任务系统",L"系统任务完成后自动刷新下一轮，目标要求会持续提高");
    drawSidebar(dc);drawPlayerStrip(dc);
    const WCHAR* qn[3]={L"竞技连胜试炼",L"校园成长计划",L"终极兽讨伐令"};
    for(int i=0;i<3;i++){
        int y=180+i*145,cycle=systemQuestCycle(i),target=systemQuestTarget(i),progress=systemQuestProgress(i);
        panel(dc,R(270,y,1210,y+120),RGBc(31,46,66));
        WCHAR title[100];wcopy(title,qn[i],100);wcat(title,L" · 第 ",100);appendInt(title,cycle+1,100);wcat(title,L" 轮",100);
        text(dc,title,R(300,y+10,720,y+42),gFontH1,RGBc(240,246,252),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
        WCHAR desc[260];
        if(i==0){wcopy(desc,L"累计赢得竞技场战斗：",260);appendInt(desc,progress,260);wcat(desc,L"/",260);appendInt(desc,target,260);wcat(desc,L" 场。领取后下一轮胜场要求继续提高。",260);}
        else if(i==1){wcopy(desc,L"角色达到目标等级：Lv.",260);appendInt(desc,progress,260);wcat(desc,L"/Lv.",260);appendInt(desc,target,260);wcat(desc,L"。完成后下一轮等级要求自动 +2。",260);}
        else {wcopy(desc,L"累计击败终极期末兽：",260);appendInt(desc,progress,260);wcat(desc,L"/",260);appendInt(desc,target,260);wcat(desc,L" 次。每轮要求与奖励都会提高。",260);}
        text(dc,desc,R(300,y+50,865,y+103),gFontSmall,RGBc(164,181,203),DT_LEFT|DT_WORDBREAK);
        const WCHAR* st=gPlayer.quest[i]==0?L"未接受":(gPlayer.quest[i]==1?L"进行中":L"可领取");
        roundedFill(dc,R(885,y+15,1045,y+50),gPlayer.quest[i]==2?RGBc(54,134,92):RGBc(48,65,83),RGBc(90,120,145),10);
        text(dc,st,R(885,y+15,1045,y+50),gFontSmall,gPlayer.quest[i]==2?RGBc(192,255,218):RGBc(220,228,238),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        button(dc,R(900,y+68,1175,y+105),gPlayer.quest[i]==0?L"接受任务":(gPlayer.quest[i]==2?L"领取并刷新下一轮":L"查看进度"),true);
    }
    text(dc,L"失败机制：任务操作失误和竞技场战败都会扣除经验；等级不下降，但成长曲线会真实回落。",R(300,625,1180,680),gFontSmall,RGBc(246,194,83),DT_CENTER|DT_WORDBREAK);
}
static void drawAnalytics(HDC dc){
    drawHeader(dc,L"数据可视化",L"经验获得会上升，任务失误和战斗失败会让成长曲线回落");drawSidebar(dc);drawPlayerStrip(dc);
    panel(dc,R(270,180,820,610),RGBc(31,46,66));text(dc,L"等级成长曲线（含失败回落）",R(300,195,790,235),gFontH1,RGBc(240,246,252),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    const int left=330,right=770,top=280,bottom=535;line(dc,left,bottom,right,bottom,RGBc(120,135,155),1);line(dc,left,top,left,bottom,RGBc(120,135,155),1);
    if(gPlayer.historyCount>1){
        int minV=gPlayer.history[0],maxV=gPlayer.history[0];for(int i=1;i<gPlayer.historyCount;i++){if(gPlayer.history[i]<minV)minV=gPlayer.history[i];if(gPlayer.history[i]>maxV)maxV=gPlayer.history[i];}
        int pad=25;minV=maxi(100,minV-pad);maxV+=pad;if(maxV-minV<100)maxV=minV+100;
        WCHAR hi[80],lo[80];formatGrowthScore(hi,maxV,80);formatGrowthScore(lo,minV,80);text(dc,hi,R(335,245,500,275),gFontSmall,RGBc(154,177,201),DT_LEFT|DT_VCENTER|DT_SINGLELINE);text(dc,lo,R(335,540,500,570),gFontSmall,RGBc(154,177,201),DT_LEFT|DT_VCENTER|DT_SINGLELINE);
        for(int i=1;i<gPlayer.historyCount;i++){int x1=left+(i-1)*(right-left)/(gPlayer.historyCount-1),x2=left+i*(right-left)/(gPlayer.historyCount-1);int y1=bottom-(gPlayer.history[i-1]-minV)*(bottom-top)/(maxV-minV),y2=bottom-(gPlayer.history[i]-minV)*(bottom-top)/(maxV-minV);COLORREF c=gPlayer.history[i]<gPlayer.history[i-1]?RGBc(236,96,109):RGBc(94,188,255);line(dc,x1,y1,x2,y2,c,3);solidEllipse(dc,R(x2-4,y2-4,x2+4,y2+4),c,c);}
        int x0=left,y0=bottom-(gPlayer.history[0]-minV)*(bottom-top)/(maxV-minV);solidEllipse(dc,R(x0-4,y0-4,x0+4,y0+4),RGBc(94,188,255),RGBc(94,188,255));
        text(dc,L"蓝色：成长上升   红色：失败扣经验后的回落",R(320,575,785,600),gFontSmall,RGBc(190,208,225),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }else text(dc,L"继续完成任务、战斗或经历失败后，这里会记录真实的波动曲线。",R(340,350,740,420),gFontBody,RGBc(164,181,203),DT_CENTER|DT_WORDBREAK);
    panel(dc,R(850,180,1205,420),RGBc(31,46,66));text(dc,L"战斗统计",R(880,205,1175,245),gFontH1,RGBc(240,246,252),DT_CENTER|DT_VCENTER|DT_SINGLELINE);statText(dc,L"总战斗 ",gPlayer.battles,905,280,RGBc(190,205,224));statText(dc,L"胜利 ",gPlayer.wins,905,325,RGBc(83,213,139));statText(dc,L"失败 ",gPlayer.losses,905,370,RGBc(236,96,109));
    panel(dc,R(850,445,1205,610),RGBc(31,46,66));text(dc,L"当前成长",R(880,465,1175,505),gFontH1,RGBc(240,246,252),DT_CENTER|DT_VCENTER|DT_SINGLELINE);statText(dc,L"等级 ",gPlayer.level,905,515,RGBc(103,194,255));statText(dc,L"当前经验 ",gPlayer.exp,905,550,RGBc(101,161,255));int target=systemQuestTarget(1);statText(dc,L"系统目标 Lv.",target,905,585,RGBc(246,193,82));
}

static int alen(const char* s){int n=0;while(s&&s[n])n++;return n;}
static void intToAscii(int v,char* out,int cap){int n=0;if(cap<=0)return;if(v==0)out[n++]='0';else{char r[24];int k=0;if(v<0){out[n++]='-';v=-v;}while(v>0&&k<24){r[k++]=(char)('0'+v%10);v/=10;}while(k>0&&n<cap-1)out[n++]=r[--k];}out[n]=0;}
static void asciiToWide(const char* in,WCHAR* out,int cap){int i=0;if(cap<=0)return;for(;i<cap-1&&in&&in[i];i++)out[i]=(WCHAR)(unsigned char)in[i];out[i]=0;}
static bool networkRequest(bool submit){BYTE wsa[512]{};if(WSAStartup(0x0202,wsa)!=0){wcopy(gNetStatus,L"WSAStartup 失败",300);return false;}SOCKET s=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);if(s==INVALID_SOCKET){WSACleanup();wcopy(gNetStatus,L"无法创建网络套接字",300);return false;}SOCKADDR_IN a{};a.sin_family=AF_INET;a.sin_port=htons(53000);a.sin_addr=inet_addr("127.0.0.1");if(connect(s,(const SOCKADDR*)&a,sizeof(a))==SOCKET_ERROR){closesocket(s);WSACleanup();wcopy(gNetStatus,L"连接失败：请先双击 CampusRPGServer.exe",300);return false;}char req[80];if(submit){req[0]='S';req[1]='U';req[2]='B';req[3]='M';req[4]='I';req[5]='T';req[6]=' ';char num[32];int score=gPlayer.level*100+gPlayer.wins*80+gPlayer.gold;intToAscii(score,num,32);int i=0;while(num[i]){req[7+i]=num[i];i++;}req[7+i]=0;}else{req[0]='L';req[1]='I';req[2]='S';req[3]='T';req[4]=0;}send(s,req,alen(req),0);char buf[280];int n=recv(s,buf,279,0);if(n>0){buf[n]=0;asciiToWide(buf,gNetStatus,300);}else wcopy(gNetStatus,L"服务器未返回数据",300);closesocket(s);WSACleanup();return n>0;}

static void drawNetwork(HDC dc){drawHeader(dc,L"网络排行榜",L"提交分数并查看本地排行榜");drawSidebar(dc);drawPlayerStrip(dc);panel(dc,R(285,190,1185,590),RGBc(31,46,66));text(dc,L"本地 TCP 排行榜",R(320,220,1150,270),gFontTitle,RGBc(237,244,252),DT_CENTER|DT_VCENTER|DT_SINGLELINE);text(dc,L"使用排行榜前，请先启动同目录下的 CampusRPGServer.exe。",R(355,290,1115,360),gFontBody,RGBc(171,188,211),DT_CENTER|DT_WORDBREAK);WCHAR score[100];wcopy(score,L"当前可提交分数：",100);appendInt(score,gPlayer.level*100+gPlayer.wins*80+gPlayer.gold,100);text(dc,score,R(420,390,1050,445),gFontH1,RGBc(246,193,82),DT_CENTER|DT_VCENTER|DT_SINGLELINE);button(dc,R(450,485,700,535),L"提交分数");button(dc,R(770,485,1020,535),L"刷新排行榜");text(dc,gNetStatus,R(355,545,1115,585),gFontSmall,RGBc(112,196,154),DT_CENTER|DT_WORDBREAK);} 

static void gainExp(int amount);
static int loseExp(int amount);
static const WCHAR* kTaskTitles[2][TASKS_PER_SCENE]={
    {L"整理书桌",L"寻找室友物品",L"宿舍值日",L"寝室安全检查",L"整理衣柜",L"夜间查寝准备",L"晾晒衣物",L"修理台灯",L"整理公共区",L"准备寝室活动",L"补充生活用品",L"分类快递",L"维修宿舍网络",L"打包闲置旧物",L"布置学习角",L"宿舍节能检查",L"准备晨练装备",L"整理床铺",L"补充急救箱",L"期末离寝检查"},
    {L"归还图书",L"查找资料",L"制定自习计划",L"图书分类上架",L"修复破损图书",L"整理期刊",L"检索学术论文",L"预约研讨室",L"下载数字资源",L"处理读者咨询",L"书架盘点",L"古籍保护",L"整理文献引用",L"准备考试资料",L"外文资料检索",L"优化检索关键词",L"新书验收上架",L"图书馆寻宝",L"学术诚信检查",L"闭馆整理"},
};
static const WCHAR* kTaskNpcs[2][TASKS_PER_SCENE]={
    {L"室友小周",L"室友小周",L"生活委员",L"宿管老师",L"室友小周",L"宿管老师",L"生活委员",L"室友小周",L"生活委员",L"社团宣传员",L"生活委员",L"宿管老师",L"室友小周",L"生活委员",L"室友小周",L"宿管老师",L"室友小周",L"生活委员",L"宿管老师",L"宿管老师"},
    {L"图书管理员",L"研究助理",L"学习委员",L"图书管理员",L"图书管理员",L"研究助理",L"研究助理",L"学习委员",L"研究助理",L"图书管理员",L"图书管理员",L"研究助理",L"学习委员",L"学习委员",L"交换生艾米",L"研究助理",L"图书管理员",L"交换生艾米",L"研究助理",L"图书管理员"},
};
static const int kTaskModes[2][TASKS_PER_SCENE]={
    {0,1,2,1,0,2,0,1,2,0,1,2,0,1,2,0,1,2,0,1},
    {0,1,2,0,1,2,0,1,2,0,1,2,0,1,2,0,1,2,0,1},
};
static const WCHAR* kTaskItems[2][TASKS_PER_SCENE][4]={
    {
        {L"课本",L"水杯",L"钥匙",L"耳机"},
        {L"充电器",L"校园卡",L"雨伞",L"水壶"},
        {L"废纸",L"脏衣服",L"拖把",L"空瓶"},
        {L"插线板",L"热水壶",L"窗户",L"门锁"},
        {L"外套",L"运动服",L"袜子",L"鞋盒"},
        {L"名单",L"手电筒",L"钥匙串",L"记录本"},
        {L"毛巾",L"衬衫",L"床单",L"袜子"},
        {L"灯泡",L"螺丝刀",L"电池",L"灯罩"},
        {L"抱枕",L"遥控器",L"杂志",L"纸杯"},
        {L"海报",L"彩带",L"音箱",L"桌牌"},
        {L"洗衣液",L"纸巾",L"垃圾袋",L"肥皂"},
        {L"教材包裹",L"衣物包裹",L"电子包裹",L"食品包裹"},
        {L"网线",L"路由器",L"网卡",L"测试器"},
        {L"旧书",L"旧衣",L"纸箱",L"胶带"},
        {L"台灯",L"笔筒",L"日历",L"便签"},
        {L"空调遥控",L"灯开关",L"水龙头",L"插头"},
        {L"运动鞋",L"毛巾",L"水杯",L"计时器"},
        {L"被子",L"枕头",L"床单",L"睡衣"},
        {L"创可贴",L"消毒棉",L"体温计",L"绷带"},
        {L"书本",L"钥匙",L"电源",L"垃圾"},
    },
    {
        {L"C++教材",L"文学读物",L"高数习题",L"英语词典"},
        {L"关键词",L"作者名",L"年份",L"主题词"},
        {L"预习",L"复习",L"做题",L"总结"},
        {L"算法书",L"诗集",L"经济学",L"地图册"},
        {L"书页",L"胶带",L"封面",L"编号贴"},
        {L"科技期刊",L"文史期刊",L"艺术期刊",L"教育期刊"},
        {L"论文题名",L"DOI",L"作者",L"关键词"},
        {L"时间段",L"房间号",L"人数",L"设备"},
        {L"数据库",L"文献页",L"下载项",L"引用格式"},
        {L"借书问题",L"续借问题",L"座位问题",L"账号问题"},
        {L"A区编号",L"B区编号",L"C区编号",L"D区编号"},
        {L"棉手套",L"除尘刷",L"护页纸",L"恒湿盒"},
        {L"作者",L"年份",L"题名",L"出处"},
        {L"公式表",L"错题集",L"知识图",L"模拟卷"},
        {L"英文题名",L"作者拼写",L"期刊名",L"检索词"},
        {L"核心词",L"同义词",L"限定词",L"排除词"},
        {L"新书箱",L"条形码",L"馆藏章",L"书架签"},
        {L"线索卡",L"地图角",L"书签",L"密码纸"},
        {L"原文段落",L"引用标记",L"参考文献",L"改写说明"},
        {L"遗留书本",L"桌面物品",L"座椅",L"照明"},
    },
};
static const WCHAR* kTaskTargets[2][TASKS_PER_SCENE][4]={
    {
        {L"书架",L"杯垫",L"收纳盒",L"抽屉"},
        {L"插座区",L"卡套",L"门口",L"桌边"},
        {L"垃圾桶",L"洗衣篮",L"清洁区",L"回收箱"},
        {L"断电区",L"安全台",L"关闭窗户",L"锁门"},
        {L"挂衣区",L"叠放区",L"收纳格",L"鞋架"},
        {L"查寝夹",L"工具箱",L"值班台",L"档案柜"},
        {L"毛巾架",L"衣架",L"晾衣杆",L"夹子区"},
        {L"灯座",L"工具盒",L"电池槽",L"装配台"},
        {L"沙发",L"电视柜",L"书架",L"垃圾桶"},
        {L"宣传墙",L"装饰区",L"舞台角",L"签到台"},
        {L"洗衣架",L"储物柜",L"清洁柜",L"洗手台"},
        {L"学习架",L"衣柜区",L"贵重柜",L"取餐台"},
        {L"墙口",L"网络柜",L"电脑",L"工具台"},
        {L"捐赠箱",L"回收袋",L"打包区",L"工具盒"},
        {L"桌角",L"文具区",L"墙面",L"计划板"},
        {L"节能台",L"照明区",L"水池",L"断电区"},
        {L"鞋架",L"背包",L"补水区",L"装备盒"},
        {L"床面",L"床头",L"床垫",L"衣篮"},
        {L"小药盒",L"消毒格",L"检测格",L"急救格"},
        {L"行李箱",L"管理员处",L"断电台",L"垃圾站"},
    },
    {
        {L"计算机架",L"文学架",L"数学架",L"外语架"},
        {L"检索框",L"作者栏",L"年份栏",L"主题栏"},
        {L"第一时段",L"第二时段",L"第三时段",L"第四时段"},
        {L"计算机区",L"文学区",L"社科区",L"地理区"},
        {L"压平台",L"修补台",L"装订台",L"标签区"},
        {L"科技架",L"文史架",L"艺术架",L"教育架"},
        {L"题名框",L"DOI框",L"作者框",L"关键词框"},
        {L"时间表",L"房间表",L"人数栏",L"设备栏"},
        {L"资源入口",L"详情页",L"下载区",L"导出区"},
        {L"借阅台",L"续借台",L"座位台",L"服务台"},
        {L"A区清单",L"B区清单",L"C区清单",L"D区清单"},
        {L"操作台",L"清洁区",L"保护区",L"保存柜"},
        {L"作者位",L"年份位",L"题名位",L"出处位"},
        {L"速查夹",L"复习夹",L"框架板",L"练习袋"},
        {L"题名框",L"作者框",L"期刊框",L"关键词框"},
        {L"主检索框",L"扩展框",L"筛选框",L"排除框"},
        {L"验收台",L"扫码台",L"盖章台",L"上架区"},
        {L"线索板",L"地图册",L"收藏盒",L"解谜台"},
        {L"比对区",L"标注区",L"文献区",L"说明区"},
        {L"归还车",L"失物柜",L"整齐区",L"关闭台"},
    },
};
static int taskSceneForIndex(int taskIndex){return taskIndex>=TASKS_PER_SCENE?1:0;}
static int taskLocalForIndex(int taskIndex){int v=taskIndex%TASKS_PER_SCENE;return v<0?v+TASKS_PER_SCENE:v;}
static int taskModeForIndex(int taskIndex){int sc=taskSceneForIndex(taskIndex),local=taskLocalForIndex(taskIndex);return kTaskModes[sc][local];}
static const WCHAR* taskTitleForIndex(int taskIndex){int sc=taskSceneForIndex(taskIndex),local=taskLocalForIndex(taskIndex);return kTaskTitles[sc][local];}
static const WCHAR* taskNpcForIndex(int taskIndex){int sc=taskSceneForIndex(taskIndex),local=taskLocalForIndex(taskIndex);return kTaskNpcs[sc][local];}
static const WCHAR* taskItemNameForIndex(int taskIndex,int item){int sc=taskSceneForIndex(taskIndex),local=taskLocalForIndex(taskIndex);return kTaskItems[sc][local][clampi(item,0,3)];}
static const WCHAR* taskTargetNameForIndex(int taskIndex,int item){int sc=taskSceneForIndex(taskIndex),local=taskLocalForIndex(taskIndex);return kTaskTargets[sc][local][clampi(item,0,3)];}

static void resetMiniItemPositions(){
    const int sx[4]={280,280,280,280},sy[4]={300,375,450,525};
    for(int i=0;i<4;i++){gMini.itemX[i]=sx[i];gMini.itemY[i]=sy[i];gMini.placed[i]=0;gMini.targetForItem[i]=i;}
    const int order[8][4]={{2,0,3,1},{1,3,0,2},{3,1,2,0},{1,0,3,2},{2,3,1,0},{0,2,1,3},{3,2,0,1},{1,2,0,3}};
    int pattern=taskLocalForIndex(gMini.taskIndex)%8;for(int i=0;i<4;i++)gMini.targetForItem[i]=order[pattern][i];
}
static void resetSequenceTask(){
    const int orders[8][4]={{0,2,1,3},{2,0,3,1},{1,3,0,2},{3,1,2,0},{0,3,1,2},{2,1,3,0},{1,0,2,3},{3,2,0,1}};
    int pattern=(taskLocalForIndex(gMini.taskIndex)*3+taskSceneForIndex(gMini.taskIndex))%8;for(int i=0;i<4;i++)gMini.seqOrder[i]=orders[pattern][i];
    gMini.seqProgress=0;
}
static void resetTimingTask(){
    gMini.timingPos=8+(gMini.taskIndex*11)%25;gMini.timingDir=2;gMini.timingHits=0;
    gMini.timingTargetStart=34+(taskLocalForIndex(gMini.taskIndex)%5)*5;gMini.timingTargetEnd=gMini.timingTargetStart+18;
}
static void startMiniGame(int taskIndex){
    gMini.active=1;gMini.taskIndex=taskIndex;gMini.mode=taskModeForIndex(taskIndex);gMini.itemCount=4;gMini.dragged=-1;gMini.mouseX=0;gMini.mouseY=0;gMini.mistakes=0;
    resetMiniItemPositions();resetSequenceTask();resetTimingTask();memset(gKeys,0,sizeof(gKeys));
    if(gMini.mode==0)setToast(L"拖拽整理：把左侧物品拖到正确目标位置");
    else if(gMini.mode==1)setToast(L"顺序操作：按照顶部给出的步骤依次点击卡片");
    else setToast(L"节奏挑战：指针进入绿色区域时点击执行，连续成功 3 次");
}
static int chooseTaskDrop(int scene,int done,int idx){
    int n=done+1;if(n%11==0)return 5;if(n%7==0)return 4;if(n%5==0)return 3;
    return (done+idx*2+scene)%3;
}
static void completeInteriorTaskReward(int idx){
    if(idx<0||idx>=TASKS_PER_SCENE*2)return;int scene=taskSceneForIndex(idx),slot=scene==0?0:3;int done=gPlayer.interiorTask[slot];int cycle=done/TASKS_PER_SCENE,local=taskLocalForIndex(idx);
    int expReward=(scene==0?18:22)+(local%5)*4+cycle*4;int goldReward=10+(local%4)*6+cycle*3;
    gainExp(expReward);gPlayer.gold+=goldReward;
    int drop=chooseTaskDrop(scene,done,idx);int qty=((done+local)%5==0)?2:1;gPlayer.loot[drop]+=qty;gPlayer.totalTaskDrops+=qty;
    if((done+1)%5==0){if(scene==0)gPlayer.food++;else gPlayer.potion++;}
    gPlayer.interiorTask[slot]=done+1;gMini.active=0;gMini.dragged=-1;gLastNearInteriorTask=-1;
    WCHAR b[300];wcopy(b,scene==0?L"宿舍任务完成：":L"图书馆任务完成：",300);wcat(b,taskTitleForIndex(idx),300);wcat(b,L" · +",300);appendInt(b,expReward,300);wcat(b,L" 经验 +",300);appendInt(b,goldReward,300);wcat(b,L" 金币 · 掉落 ",300);wcat(b,kLootNames[drop],300);wcat(b,L" ×",300);appendInt(b,qty,300);wcat(b,L"（已存入仓库）",300);setToast(b);saveGame();
}
static RECT miniTargetRect(int slot){int y=280+slot*72;return R(815,y,1085,y+54);}
static RECT miniItemRectAt(int x,int y){return R(x-105,y-25,x+105,y+25);}
static RECT seqCardRect(int slot){int col=slot%2,row=slot/2;int x=270+col*360,y=350+row*105;return R(x,y,x+300,y+72);}
static RECT timingActionRect(){return R(455,500,825,560);}
static const WCHAR* miniModeName(int mode){return mode==0?L"拖拽整理":(mode==1?L"顺序操作":L"节奏挑战");}
static void drawMiniGameOverlay(HDC dc){
    if(!gMini.active)return;
    fill(dc,R(0,0,1280,720),RGBc(12,18,28));panel(dc,R(95,60,1185,665),RGBc(29,42,58));
    WCHAR titleBuf[170];wcopy(titleBuf,L"任务挑战：",170);wcat(titleBuf,taskTitleForIndex(gMini.taskIndex),170);
    text(dc,titleBuf,R(135,82,1145,135),gFontTitle,RGBc(240,246,252),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    roundedFill(dc,R(500,145,780,180),RGBc(42,74,96),RGBc(104,194,245),12);text(dc,miniModeName(gMini.mode),R(500,145,780,180),gFontBody,RGBc(241,248,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    const WCHAR* instruction=gMini.mode==0?L"把左侧物品拖到右侧对应位置。放错会复位；全部匹配正确后任务完成。":
        (gMini.mode==1?L"观察顶部目标顺序，然后依次点击下方卡片。点击错误会重新从第一步开始。":L"移动指针进入绿色成功区时点击“执行动作”。累计成功 3 次即可完成。");
    text(dc,instruction,R(165,190,1115,238),gFontBody,RGBc(174,197,219),DT_CENTER|DT_WORDBREAK);

    if(gMini.mode==0){
        text(dc,L"待整理物品",R(165,245,470,278),gFontH1,RGBc(112,201,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        text(dc,L"目标位置",R(785,245,1110,278),gFontH1,RGBc(255,205,112),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        for(int slot=0;slot<4;slot++){int labelIndex=0;for(int i=0;i<4;i++)if(gMini.targetForItem[i]==slot){labelIndex=i;break;}RECT tr=miniTargetRect(slot);roundedFill(dc,tr,RGBc(53,67,82),RGBc(164,132,75),10);text(dc,taskTargetNameForIndex(gMini.taskIndex,labelIndex),tr,gFontBody,RGBc(244,232,193),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}
        for(int i=0;i<gMini.itemCount;i++)if(!gMini.placed[i]){
            int x=gMini.itemX[i],y=gMini.itemY[i];if(gMini.dragged==i){x=gMini.mouseX-gMini.offsetX;y=gMini.mouseY-gMini.offsetY;}
            RECT ir=miniItemRectAt(x,y);roundedFill(dc,ir,gMini.dragged==i?RGBc(67,137,204):RGBc(44,92,138),RGBc(126,194,247),10);text(dc,taskItemNameForIndex(gMini.taskIndex,i),ir,gFontBody,RGBc(248,252,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        }
    }else if(gMini.mode==1){
        text(dc,L"目标顺序",R(170,255,1110,290),gFontH1,RGBc(255,205,112),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        for(int i=0;i<4;i++){
            int item=gMini.seqOrder[i];RECT r=R(190+i*225,300,390+i*225,335);COLORREF c=i<gMini.seqProgress?RGBc(83,211,139):RGBc(53,67,82);
            roundedFill(dc,r,c,RGBc(120,155,183),9);WCHAR b[80];wcopy(b,L"",80);appendInt(b,i+1,80);wcat(b,L". ",80);wcat(b,taskItemNameForIndex(gMini.taskIndex,item),80);text(dc,b,r,gFontSmall,RGBc(248,252,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        }
        for(int i=0;i<4;i++){RECT r=seqCardRect(i);roundedFill(dc,r,RGBc(46,83,119),RGBc(112,187,240),14);text(dc,taskItemNameForIndex(gMini.taskIndex,i),r,gFontH1,RGBc(248,252,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}
    }else{
        text(dc,L"节奏条",R(170,265,1110,305),gFontH1,RGBc(112,201,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        RECT gauge=R(210,335,1070,405);roundedFill(dc,gauge,RGBc(43,53,66),RGBc(92,112,132),18);
        int startX=gauge.left+gMini.timingTargetStart*(gauge.right-gauge.left)/100;
        int endX=gauge.left+gMini.timingTargetEnd*(gauge.right-gauge.left)/100;
        roundedFill(dc,R(startX,gauge.top+8,endX,gauge.bottom-8),RGBc(70,169,105),RGBc(132,232,164),10);
        int markerX=gauge.left+gMini.timingPos*(gauge.right-gauge.left)/100;
        fill(dc,R(markerX-6,gauge.top-8,markerX+6,gauge.bottom+8),RGBc(255,216,103));
        button(dc,timingActionRect(),L"执行动作",true);
        WCHAR h[80];wcopy(h,L"成功次数：",80);appendInt(h,gMini.timingHits,80);wcat(h,L"/3",80);text(dc,h,R(420,575,860,615),gFontH1,RGBc(112,224,158),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }

    WCHAR progress[140];wcopy(progress,L"任务进度：",140);
    if(gMini.mode==0){int done=0;for(int i=0;i<gMini.itemCount;i++)if(gMini.placed[i])done++;appendInt(progress,done,140);wcat(progress,L"/4",140);}
    else if(gMini.mode==1){appendInt(progress,gMini.seqProgress,140);wcat(progress,L"/4",140);}
    else {appendInt(progress,gMini.timingHits,140);wcat(progress,L"/3",140);}
    if(gMini.mistakes>0){wcat(progress,L" · 失误：",140);appendInt(progress,gMini.mistakes,140);}
    text(dc,progress,R(300,620,980,650),gFontSmall,RGBc(202,220,235),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    text(dc,L"ESC 退出当前任务",R(960,620,1140,650),gFontSmall,RGBc(155,174,194),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
}
static void sequenceClick(int x,int y){
    for(int i=0;i<4;i++)if(inside(x,y,seqCardRect(i))){
        if(i==gMini.seqOrder[gMini.seqProgress]){gMini.seqProgress++;clickSound();if(gMini.seqProgress>=4)completeInteriorTaskReward(gMini.taskIndex);}
        else {gMini.mistakes++;gMini.seqProgress=0;int lost=loseExp(4+gPlayer.level/2);WCHAR b[150];wcopy(b,L"顺序错误：扣除 ",150);appendInt(b,lost,150);wcat(b,L" 经验，已从第一步重新开始",150);setToast(b);}
        InvalidateRect(gHwnd,0,FALSE);return;
    }
}
static void timingClick(int x,int y){
    if(!inside(x,y,timingActionRect()))return;
    if(gMini.timingPos>=gMini.timingTargetStart&&gMini.timingPos<=gMini.timingTargetEnd){
        gMini.timingHits++;clickSound();if(gMini.timingHits>=3){completeInteriorTaskReward(gMini.taskIndex);return;}
        int base=18+((gMini.timingHits*27+gMini.taskIndex*9)%58);gMini.timingTargetStart=base;gMini.timingTargetEnd=base+18;
        setToast(L"节奏命中！继续完成下一次");
    }else {gMini.mistakes++;int lost=loseExp(5+gPlayer.level/2);WCHAR b[150];wcopy(b,L"节奏失败：扣除 ",150);appendInt(b,lost,150);wcat(b,L" 经验，请重新把握时机",150);setToast(b);}
    InvalidateRect(gHwnd,0,FALSE);
}
static void miniMouseDown(int x,int y){
    if(!gMini.active)return;gMini.mouseX=x;gMini.mouseY=y;
    if(gMini.mode==1){sequenceClick(x,y);return;}if(gMini.mode==2){timingClick(x,y);return;}
    for(int i=gMini.itemCount-1;i>=0;i--)if(!gMini.placed[i]){RECT ir=miniItemRectAt(gMini.itemX[i],gMini.itemY[i]);if(inside(x,y,ir)){gMini.dragged=i;gMini.offsetX=x-gMini.itemX[i];gMini.offsetY=y-gMini.itemY[i];InvalidateRect(gHwnd,0,FALSE);return;}}
}
static void miniMouseMove(int x,int y){if(!gMini.active||gMini.mode!=0||gMini.dragged<0)return;gMini.mouseX=x;gMini.mouseY=y;InvalidateRect(gHwnd,0,FALSE);}
static void miniMouseUp(int x,int y){
    if(!gMini.active||gMini.mode!=0||gMini.dragged<0)return;int i=gMini.dragged;gMini.dragged=-1;int target=gMini.targetForItem[i];RECT tr=miniTargetRect(target);
    if(inside(x,y,tr)){gMini.placed[i]=1;clickSound();int done=0;for(int k=0;k<gMini.itemCount;k++)if(gMini.placed[k])done++;if(done==gMini.itemCount){completeInteriorTaskReward(gMini.taskIndex);}}
    else {gMini.mistakes++;int lost=loseExp(3+gPlayer.level/3);WCHAR b[150];wcopy(b,L"放错位置：扣除 ",150);appendInt(b,lost,150);wcat(b,L" 经验，物品已回到原位",150);setToast(b);}
    InvalidateRect(gHwnd,0,FALSE);
}

static int growthScore(){return gPlayer.level*100+gPlayer.exp;}
static void recordGrowthHistory(){
    int v=growthScore();if(gPlayer.historyCount>0&&gPlayer.history[gPlayer.historyCount-1]==v)return;
    if(gPlayer.historyCount<16)gPlayer.history[gPlayer.historyCount++]=v;
    else {for(int i=1;i<16;i++)gPlayer.history[i-1]=gPlayer.history[i];gPlayer.history[15]=v;}
}
static void checkQuests(){for(int i=0;i<3;i++)if(gPlayer.quest[i]==1&&systemQuestProgress(i)>=systemQuestTarget(i))gPlayer.quest[i]=2;}
static void gainExp(int amount){
    if(amount<=0)return;gPlayer.exp+=amount;bool leveled=false;
    while(gPlayer.exp>=100){gPlayer.exp-=100;gPlayer.level++;gPlayer.maxHp+=20;gPlayer.attack+=4;gPlayer.hp=gPlayer.maxHp;leveled=true;}
    recordGrowthHistory();checkQuests();if(leveled)setToast(L"升级成功！属性已成长，系统等级任务目标也会继续提高");
}
static int loseExp(int amount){
    if(amount<=0)return 0;int actual=amount;if(actual>gPlayer.exp)actual=gPlayer.exp;gPlayer.exp-=actual;recordGrowthHistory();return actual;
}
static void interactQuestPoint(int i){
    if(i<0||i>=3){setToast(L"请先靠近发光的任务点");return;}
    int target=systemQuestTarget(i),progress=systemQuestProgress(i);
    if(gPlayer.quest[i]==0){gPlayer.quest[i]=1;checkQuests();setToast(L"系统任务已接受！完成后会自动刷新更高要求的下一轮");}
    else if(gPlayer.quest[i]==1){WCHAR b[180];wcopy(b,i==0?L"竞技连胜进度：":(i==1?L"校园成长进度：Lv.":L"终极兽讨伐进度："),180);appendInt(b,progress,180);wcat(b,L"/",180);appendInt(b,target,180);if(i==0)wcat(b,L" 场",180);else if(i==1)wcat(b,L" 级",180);else wcat(b,L" 次",180);setToast(b);}
    else if(gPlayer.quest[i]==2){
        int cycle=systemQuestCycle(i);
        if(i==0){int rewardGold=80+cycle*35,rewardExp=40+cycle*12;gPlayer.gold+=rewardGold;gainExp(rewardExp);}
        else if(i==1){gPlayer.equip++;gPlayer.gold+=40+cycle*20;gainExp(25+cycle*8);}
        else {gPlayer.gold+=300+cycle*110;gainExp(80+cycle*20);}
        gPlayer.interiorTask[systemQuestCycleSlot(i)]=cycle+1;gPlayer.quest[i]=1;checkQuests();
        WCHAR b[220];wcopy(b,L"本轮系统任务完成！下一轮已自动刷新，新的要求：",220);appendInt(b,systemQuestTarget(i),220);wcat(b,i==0?L" 场胜利":(i==1?L" 级":L" 次终极兽讨伐"),220);setToast(b);
    }
    saveGame();
}

static void initArenaEnemy(){
    int composition[3];arenaStageComposition(gArenaStage,composition);
    gArena.active=1;gArena.enemyType=arenaStageHighestType(gArenaStage);gArena.enemyCount=arenaStageEnemyCount(gArenaStage);gArena.aliveCount=gArena.enemyCount;
    const int sx[ARENA_MAX_ENEMIES]={350,650,950,1250,1550,1850,2050,2070,2070,2070,2070,1800,1500,1200,1050,600,350,180};
    const int sy[ARENA_MAX_ENEMIES]={150,150,150,150,150,150,150,350,650,950,1200,1250,1250,1250,1250,1250,1250,700};
    for(int i=0;i<ARENA_MAX_ENEMIES;i++){ArenaEnemy& e=gArena.enemy[i];e.alive=0;e.hp=0;e.maxHp=0;e.flashTicks=0;e.attackFxTicks=0;e.aiState=0;e.stateTicks=0;e.targetX=0;e.targetY=0;e.hitLocked=0;}
    for(int i=0;i<72;i++)gArena.projectile[i].active=0;
    int index=0,stageAtk=arenaStageAttackBonus(gArenaStage);
    for(int type=0;type<3;type++)for(int n=0;n<composition[type]&&index<ARENA_MAX_ENEMIES;n++,index++){
        ArenaEnemy& e=gArena.enemy[index];e.alive=1;e.type=type;
        e.maxHp=kEnemyHp[type]+gPlayer.level*(type==2?18:13)+(gArenaStage-1)*4+n*7;e.hp=e.maxHp;
        e.atk=kEnemyAtk[type]+(gPlayer.level-1)*(type==2?3:2)+stageAtk+n/2;
        e.x=sx[index];e.y=sy[index];e.attackCooldown=45+(index%6)*12;e.flashTicks=0;e.attackFxTicks=0;e.aiState=0;e.stateTicks=0;e.targetX=gAreaX;e.targetY=gAreaY;e.hitLocked=0;
    }
    gArena.attackCooldown=0;gArena.blastCooldown=0;gArena.dashCooldown=0;gArena.effectTicks=0;gArena.effectType=0;gArena.effectX=0;gArena.effectY=0;gArena.playerHitFlashTicks=0;gArena.result=0;gArena.shieldTicks=0;
    for(int i=0;i<48;i++)gArena.popup[i].active=0;for(int i=0;i<36;i++)gArena.dropFx[i].active=0;gBattle.won=0;gBattle.enemyType=gArena.enemyType;
}
static void startArenaStage(int stage){
    gArenaStage=clampi(stage,1,arenaUnlockedStage());gPlayer.area=3;gScreen=SCR_ARENA;gAreaX=300;gAreaY=1200;gAreaFacing=1;memset(gKeys,0,sizeof(gKeys));initArenaEnemy();
    WCHAR b[180]=L"进入竞技场第 ";appendInt(b,gArenaStage,180);wcat(b,L" 关：怪兽按战斗力自动编排",180);setToast(b);saveGame();
}

static void enterArea(int area){
    memset(gKeys,0,sizeof(gKeys));gMini.active=0;gMini.dragged=-1;gDialogue.active=0;gDialogue.npcIndex=-1;gLastNearInteriorTask=-1;gLastNearNpc=-1;gPlayer.area=area;
    if(area==1){gScreen=SCR_DORM;gAreaX=1000;gAreaY=1140;gAreaFacing=3;setToast(L"进入超大宿舍：镜头跟随移动，任务会无限刷新");}
    else if(area==2){gScreen=SCR_LIBRARY;gAreaX=LIB_ENTRY_X;gAreaY=LIB_ENTRY_Y;gAreaFacing=3;repairAreaPosition(SCR_LIBRARY);setToast(L"进入超大图书馆：可正常沿通道移动并寻找无限任务贴纸");}
    else if(area==3){gArenaStage=arenaUnlockedStage();gArenaStagePage=(gArenaStage-1)/ARENA_LEVELS_PER_PAGE;gScreen=SCR_ARENA_LEVELS;setToast(L"进入竞技场关卡页面：怪兽类型与数量由关卡自动安排");}
    saveGame();
}
static void leaveArea(){
    gPlayer.area=0;gScreen=SCR_MAP;memset(gKeys,0,sizeof(gKeys));gDialogue.active=0;gDialogue.npcIndex=-1;gLastNearNpc=-1;gMapX=clampi(gMapX,30,MAP_WORLD_W-30);gMapY=clampi(gMapY,40,MAP_WORLD_H-40);gLastNearTask=-1;setToast(L"已返回超大校园地图");saveGame();
}
static void interactLocation(){
    int loc=locationNearPlayer();
    if(loc==0)enterArea(1);
    else if(loc==1)enterArea(2);
    else if(loc==2)enterArea(3);
    else setToast(L"请先靠近宿舍、图书馆或竞技场入口");
}
static void interactInteriorTask(){
    if(gMini.active)return;if(gScreen!=SCR_DORM&&gScreen!=SCR_LIBRARY)return;
    if(interiorTaskNearPlayer()<0){setToast(L"请先跑到当前发光的任务贴纸旁边");return;}
    startMiniGame(currentInteriorTaskType());
}
static bool rectOverlap(const RECT& a,const RECT& b){return a.left<b.right&&a.right>b.left&&a.top<b.bottom&&a.bottom>b.top;}
static bool blockedMapPosition(int x,int y){
    if(x<28||x>MAP_WORLD_W-28||y<42||y>MAP_WORLD_H-35)return true;RECT p=R(x-12,y-24,x+12,y+29);
    const RECT blocks[4]={R(275,245,745,590),R(1235,225,1765,605),R(1875,915,2485,1395),R(790,930,1390,1440)};
    for(int i=0;i<4;i++)if(rectOverlap(p,blocks[i]))return true;return false;
}
static bool blockedAreaPosition(Screen sc,int x,int y){
    int ww=worldWidthFor(sc),wh=worldHeightFor(sc);if(x<30||x>ww-30||y<42||y>wh-35)return true;RECT p=R(x-12,y-24,x+12,y+29);
    if(sc==SCR_DORM){
        const RECT beds[8]={R(85,105,355,225),R(515,105,785,225),R(1215,105,1485,225),R(1645,105,1915,225),R(85,775,355,905),R(515,775,785,905),R(1215,775,1485,905),R(1645,775,1915,905)};
        const RECT desks[6]={R(275,295,525,435),R(745,295,995,435),R(1075,295,1325,435),R(1495,295,1745,435),R(565,955,835,1085),R(1275,955,1545,1085)};
        for(int i=0;i<8;i++)if(rectOverlap(p,beds[i]))return true;for(int i=0;i<6;i++)if(rectOverlap(p,desks[i]))return true;
        if(rectOverlap(p,R(755,515,1245,805))||rectOverlap(p,R(1535,925,1915,1185)))return true;
    }else if(sc==SCR_LIBRARY){
        const RECT shelves[18]={R(115,115,325,525),R(465,115,675,525),R(815,115,1025,525),R(1165,115,1375,525),R(1515,115,1725,525),R(1865,115,2075,525),
            R(115,715,325,1125),R(465,715,675,1125),R(815,715,1025,1125),R(1165,715,1375,1125),R(1515,715,1725,1125),R(1865,715,2075,1125),
            R(2135,145,2315,505),R(2135,755,2315,1115),R(355,1235,735,1365),R(855,1235,1235,1365),R(1355,1235,1735,1365),R(1855,1235,2225,1365)};
        for(int i=0;i<18;i++)if(rectOverlap(p,shelves[i]))return true;if(rectOverlap(p,R(965,545,1435,685))||rectOverlap(p,R(1755,1155,2325,1425)))return true;
    }else if(sc==SCR_ARENA){
        const int px[8]={600,1100,1600,600,1600,850,1350,1900};const int py[8]={390,320,390,910,910,1180,1120,650};
        for(int i=0;i<8;i++){RECT q=R(px[i]-50,py[i]-50,px[i]+50,py[i]+50);if(rectOverlap(p,q))return true;}
    }
    return false;
}
static void repairAreaPosition(Screen sc){
    if(!blockedAreaPosition(sc,gAreaX,gAreaY))return;
    // 优先把角色移动到各场景入口附近的安全通道；兼容旧存档中的错误坐标。
    const int dormSafe[6][2]={{1000,1140},{1000,1180},{930,1180},{1070,1180},{420,1140},{1600,1140}};
    const int librarySafe[8][2]={{LIB_ENTRY_X,LIB_ENTRY_Y},{760,1415},{1280,1180},{1100,1160},{760,1160},{1200,700},{2080,620},{190,620}};
    const int arenaSafe[5][2]={{300,1200},{350,1180},{300,1080},{450,1200},{220,1000}};
    const int (*spots)[2]=0;int count=0;
    if(sc==SCR_DORM){spots=dormSafe;count=6;}else if(sc==SCR_LIBRARY){spots=librarySafe;count=8;}else if(sc==SCR_ARENA){spots=arenaSafe;count=5;}
    for(int i=0;i<count;i++)if(!blockedAreaPosition(sc,spots[i][0],spots[i][1])){gAreaX=spots[i][0];gAreaY=spots[i][1];return;}
}

static void updateTaskEncounter(){
    int near=taskNearPlayer();
    if(near!=gLastNearTask){gLastNearTask=near;if(near>=0){WCHAR b[150];wcopy(b,L"发现任务点：",150);wcat(b,kTaskPoints[near].name,150);wcat(b,L"，按 E 互动",150);setToast(b);}}
}
static void updateInteriorEncounter(){
    int near=interiorTaskNearPlayer();if(near!=gLastNearInteriorTask){gLastNearInteriorTask=near;if(near>=0){InteriorTaskPoint t=currentInteriorTaskPoint();WCHAR b[190];wcopy(b,L"发现无限任务：",190);wcat(b,t.name,190);wcat(b,L"，按 E 开始任务挑战",190);setToast(b);}}
}
static int dist2i(int x1,int y1,int x2,int y2){int dx=x1-x2,dy=y1-y2;return dx*dx+dy*dy;}
static void spawnDamagePopup(int x,int y,int value,int heal){
    int slot=-1;for(int i=0;i<48;i++)if(!gArena.popup[i].active){slot=i;break;}if(slot<0)slot=gMapPulse%48;
    gArena.popup[slot].active=1;gArena.popup[slot].x=x;gArena.popup[slot].y=y;gArena.popup[slot].value=value;gArena.popup[slot].ticks=45;gArena.popup[slot].heal=heal?1:0;
}
static void spawnArenaDropFx(int x,int y,int type,int value){
    int slot=-1;for(int i=0;i<36;i++)if(!gArena.dropFx[i].active){slot=i;break;}if(slot<0)slot=gMapPulse%36;
    gArena.dropFx[slot].active=1;gArena.dropFx[slot].x=x;gArena.dropFx[slot].y=y;gArena.dropFx[slot].type=type;gArena.dropFx[slot].value=value;gArena.dropFx[slot].ticks=100;
}
static void drawArenaDropFx(HDC dc){
    for(int i=0;i<36;i++)if(gArena.dropFx[i].active&&worldPointVisible(SCR_ARENA,gArena.dropFx[i].x,gArena.dropFx[i].y,150)){
        ArenaDropFx& d=gArena.dropFx[i];int rise=(100-d.ticks)/3,x=sxFor(SCR_ARENA,d.x),y=syFor(SCR_ARENA,d.y)-rise;
        if(d.type==0){if(!drawBitmapAsset(dc,gCoinSprite,96,96,x-20,y-20,40,40)){solidEllipse(dc,R(x-15,y-15,x+15,y+15),RGBc(244,190,60),RGBc(255,237,146));text(dc,L"$",R(x-13,y-15,x+13,y+15),gFontBody,RGBc(112,76,26),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}}
        else {roundedFill(dc,R(x-17,y-17,x+17,y+17),RGBc(91,143,207),RGBc(217,237,255),7);line(dc,x-10,y,x+10,y,RGBc(241,249,255),3);line(dc,x,y-10,x,y+10,RGBc(241,249,255),3);}
        WCHAR b[90];wcopy(b,d.type==0?L"金币 +":L"强化装备 +",90);appendInt(b,d.value,90);text(dc,b,R(x-95,y-58,x+95,y-24),gFontH1,d.type==0?RGBc(255,215,92):RGBc(124,195,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }
}
static void facingVector(int* dx,int* dy){*dx=0;*dy=0;if(gAreaFacing==0)*dx=-1;else if(gAreaFacing==1)*dx=1;else if(gAreaFacing==2)*dy=1;else *dy=-1;}
static void movePlayerForward(int distance,int step){int dx=0,dy=0;facingVector(&dx,&dy);int loops=distance/step;for(int i=0;i<loops;i++){int nx=gAreaX+dx*step,ny=gAreaY+dy*step;if(blockedAreaPosition(SCR_ARENA,nx,ny))break;gAreaX=nx;gAreaY=ny;}}
static void damageEnemy(int index,int dmg);
static int damageEnemiesAround(int cx,int cy,int radius,int dmg){int hit=0;for(int i=0;i<gArena.enemyCount;i++)if(gArena.enemy[i].alive&&dist2i(cx,cy,gArena.enemy[i].x,gArena.enemy[i].y)<=radius*radius){damageEnemy(i,dmg);hit++;}return hit;}

static int nearestEnemy(int maxDistance){
    int best=-1,bestD=maxDistance*maxDistance+1;for(int i=0;i<gArena.enemyCount;i++)if(gArena.enemy[i].alive){int d=dist2i(gAreaX,gAreaY,gArena.enemy[i].x,gArena.enemy[i].y);if(d<bestD){bestD=d;best=i;}}return best;
}
static void damageEnemy(int index,int dmg){
    if(index<0||index>=gArena.enemyCount||!gArena.enemy[index].alive)return;
    ArenaEnemy& e=gArena.enemy[index];e.hp-=dmg;e.flashTicks=10;spawnDamagePopup(e.x,e.y-12,dmg,0);
    if(e.hp<=0){
        e.hp=0;e.alive=0;gArena.aliveCount--;
        int killExp=10+e.type*6+gPlayer.level/3;gainExp(killExp);spawnDamagePopup(e.x,e.y-58,killExp,2);
        int roll=randomRange(0,99,index+e.type*17+gPlayer.battles*23);WCHAR b[220];wcopy(b,L"击败怪兽：经验 +",220);appendInt(b,killExp,220);
        if(roll<40){int gold=12+gPlayer.level*3+e.type*8+randomRange(0,18,index+41);gPlayer.gold+=gold;gPlayer.monsterGoldDrops+=gold;spawnArenaDropFx(e.x,e.y,0,gold);wcat(b,L"，随机掉落金币 +",220);appendInt(b,gold,220);}else if(roll<58){int li=e.type<1?0:(e.type<2?1+(index%2):3+(index%3));gPlayer.loot[li]+=1;gPlayer.totalTaskDrops++;spawnArenaDropFx(e.x,e.y,2,li);wcat(b,L"，随机掉落 ",220);wcat(b,kLootNames[li],220);wcat(b,L" +1",220);}
        else {gPlayer.equip++;gPlayer.monsterEquipDrops++;spawnArenaDropFx(e.x,e.y,1,1);wcat(b,L"，随机掉落强化装备 +1",220);}
        setToast(b);saveGame();
    }
}
static void finishArenaFight(bool won){
    if(gArena.result!=0)return;gArena.result=won?1:2;gPlayer.battles++;gBattle.won=won?1:0;gBattle.enemyType=gArena.enemyType;
    if(won){int composition[3];arenaStageComposition(gArenaStage,composition);gPlayer.wins++;if(composition[2]>0)gPlayer.interiorTask[5]++;if(gArenaStage>=arenaUnlockedStage()&&gArenaStage<ARENA_MAX_STAGE)setArenaUnlockedStage(gArenaStage+1);int bonus=45+gArenaStage*12+gArena.enemyCount*18;gPlayer.gold+=bonus;gainExp(30+gArenaStage*6+gArena.enemyCount*10);WCHAR b[220]=L"第 ";appendInt(b,gArenaStage,220);wcat(b,L" 关胜利！下一关已解锁，按 N 继续或按 B 返回校园",220);setToast(b);MessageBeep(0x40);}else{gPlayer.losses++;int lost=loseExp(20+gPlayer.level*5+gArena.enemyCount*3+gArenaStage);WCHAR b[180];wcopy(b,L"挑战失败：扣除 ",180);appendInt(b,lost,180);wcat(b,L" 经验，成长曲线会回落。按 R 可重新挑战，按 B 返回校园",180);setToast(b);MessageBeep(0x10);}checkQuests();saveGame();
}
static void arenaSkill(int skill){
    if(gScreen!=SCR_ARENA||gArena.result!=0)return;int hero=clampi(gSelectedHero,0,2);
    if(skill==3){
        if(gPlayer.potion<=0){setToast(L"背包里没有药水");return;}gPlayer.potion--;int before=gPlayer.hp;gPlayer.hp=clampi(gPlayer.hp+45,0,gPlayer.maxHp);spawnDamagePopup(gAreaX,gAreaY-10,gPlayer.hp-before,1);setToast(L"使用药水恢复生命");clickSound();
    }else if(hero==0){
        if(skill==0){
            if(gArena.attackCooldown>0){setToast(L"疾风斩还在冷却");return;}gArena.attackCooldown=30;int target=nearestEnemy(125);if(target>=0){ArenaEnemy& e=gArena.enemy[target];gArena.effectTicks=14;gArena.effectType=1;gArena.effectX=e.x;gArena.effectY=e.y;damageEnemy(target,gPlayer.attack+15);hitSound();setToast(L"林风 · 疾风斩命中！");}else setToast(L"疾风斩落空，请靠近怪兽");
        }else if(skill==1){
            if(gArena.blastCooldown>0){setToast(L"剑刃风暴还在冷却");return;}gArena.blastCooldown=115;gArena.effectTicks=22;gArena.effectType=2;gArena.effectX=gAreaX;gArena.effectY=gAreaY;int hit=damageEnemiesAround(gAreaX,gAreaY,185,gPlayer.attack+22);if(hit>0){hitSound();setToast(L"林风 · 剑刃风暴席卷周围怪兽！");}else setToast(L"剑刃风暴没有命中怪兽");
        }else if(skill==2){
            if(gArena.dashCooldown>0){setToast(L"瞬步连斩还在冷却");return;}gArena.dashCooldown=95;int oldX=gAreaX,oldY=gAreaY;movePlayerForward(180,10);gArena.effectTicks=18;gArena.effectType=3;gArena.effectX=oldX;gArena.effectY=oldY;int hit=damageEnemiesAround(gAreaX,gAreaY,115,gPlayer.attack+12);setToast(hit>0?L"林风 · 瞬步连斩命中！":L"林风 · 瞬步突进完成");
        }
    }else if(hero==1){
        if(skill==0){
            if(gArena.attackCooldown>0){setToast(L"星光弹还在冷却");return;}gArena.attackCooldown=55;int target=nearestEnemy(480);if(target>=0){ArenaEnemy& e=gArena.enemy[target];gArena.effectTicks=18;gArena.effectType=4;gArena.effectX=e.x;gArena.effectY=e.y;damageEnemy(target,gPlayer.attack+22);hitSound();setToast(L"星璃 · 星光弹命中远处怪兽！");}else setToast(L"星光弹找不到射程内目标");
        }else if(skill==1){
            if(gArena.blastCooldown>0){setToast(L"星辰爆破还在冷却");return;}gArena.blastCooldown=150;int target=nearestEnemy(560);if(target>=0){ArenaEnemy& t=gArena.enemy[target];gArena.effectTicks=24;gArena.effectType=5;gArena.effectX=t.x;gArena.effectY=t.y;int hit=0;for(int i=0;i<gArena.enemyCount;i++)if(gArena.enemy[i].alive&&dist2i(t.x,t.y,gArena.enemy[i].x,gArena.enemy[i].y)<=210*210){damageEnemy(i,i==target?gPlayer.attack+40:gPlayer.attack/2+22);hit++;}hitSound();setToast(hit>1?L"星璃 · 星辰爆破命中多只怪兽！":L"星璃 · 星辰爆破命中！");}else setToast(L"星辰爆破找不到目标");
        }else if(skill==2){
            if(gArena.dashCooldown>0){setToast(L"星界闪现还在冷却");return;}gArena.dashCooldown=135;int oldX=gAreaX,oldY=gAreaY;movePlayerForward(260,13);gArena.effectTicks=20;gArena.effectType=6;gArena.effectX=oldX;gArena.effectY=oldY;int hit=damageEnemiesAround(gAreaX,gAreaY,100,gPlayer.attack+10);int before=gPlayer.hp;gPlayer.hp=clampi(gPlayer.hp+10,0,gPlayer.maxHp);if(gPlayer.hp>before)spawnDamagePopup(gAreaX,gAreaY-10,gPlayer.hp-before,1);setToast(hit>0?L"星璃 · 星界闪现穿越敌阵！":L"星璃 · 星界闪现完成");
        }
    }else{
        if(skill==0){
            if(gArena.attackCooldown>0){setToast(L"机甲重拳还在冷却");return;}gArena.attackCooldown=50;int target=nearestEnemy(130);if(target>=0){ArenaEnemy& e=gArena.enemy[target];gArena.effectTicks=18;gArena.effectType=7;gArena.effectX=e.x;gArena.effectY=e.y;damageEnemy(target,gPlayer.attack+34);hitSound();setToast(L"机甲学霸 · 重拳震击命中！");}else setToast(L"机甲重拳需要靠近怪兽");
        }else if(skill==1){
            if(gArena.blastCooldown>0){setToast(L"电磁贯穿炮还在冷却");return;}gArena.blastCooldown=160;int target=nearestEnemy(650);if(target>=0){ArenaEnemy& t=gArena.enemy[target];int ox=gAreaX,oy=gAreaY,dx=t.x-ox,dy=t.y-oy,den=maxi(absi(dx),absi(dy));if(den<1)den=1;int len2=dx*dx+dy*dy,hit=0;gArena.effectTicks=24;gArena.effectType=8;gArena.effectX=t.x;gArena.effectY=t.y;for(int i=0;i<gArena.enemyCount;i++)if(gArena.enemy[i].alive){int vx=gArena.enemy[i].x-ox,vy=gArena.enemy[i].y-oy,dot=vx*dx+vy*dy,cross=absi(vx*dy-vy*dx);if(dot>=0&&dot<=len2+80*den&&cross<=65*den){damageEnemy(i,gPlayer.attack+25);hit++;}}hitSound();setToast(hit>1?L"机甲学霸 · 电磁炮贯穿多只怪兽！":L"机甲学霸 · 电磁炮命中！");}else setToast(L"电磁贯穿炮找不到目标");
        }else if(skill==2){
            if(gArena.dashCooldown>0){setToast(L"能量护盾还在冷却");return;}gArena.dashCooldown=240;gArena.shieldTicks=240;gArena.effectTicks=28;gArena.effectType=9;gArena.effectX=gAreaX;gArena.effectY=gAreaY;setToast(L"机甲学霸 · 能量护盾开启：短时间减伤 55%！");
        }
    }
    if(gArena.aliveCount<=0)finishArenaFight(true);InvalidateRect(gHwnd,0,FALSE);
}
static void damagePlayerFromEnemy(int dmg){
    if(gArena.result!=0||dmg<=0)return;int actual=dmg;if(gSelectedHero==2&&gArena.shieldTicks>0)actual=maxi(1,dmg*45/100);gPlayer.hp=clampi(gPlayer.hp-actual,0,gPlayer.maxHp);gArena.playerHitFlashTicks=12;spawnDamagePopup(gAreaX,gAreaY-20,actual,0);hitSound();if(gPlayer.hp<=0)finishArenaFight(false);
}
static void spawnEnemyProjectile(const ArenaEnemy& e){
    int slot=-1;for(int i=0;i<72;i++)if(!gArena.projectile[i].active){slot=i;break;}if(slot<0)slot=gMapPulse%72;int dx=gAreaX-e.x,dy=gAreaY-e.y,den=maxi(absi(dx),absi(dy));if(den<1)den=1;
    ArenaProjectile& p=gArena.projectile[slot];p.active=1;p.type=e.type;p.x=e.x;p.y=e.y;p.vx=dx*7/den;p.vy=dy*7/den;if(p.vx==0&&dx!=0)p.vx=dx<0?-1:1;if(p.vy==0&&dy!=0)p.vy=dy<0?-1:1;p.ticks=150;p.damage=e.atk;p.radius=12;
}
static void moveEnemyToward(ArenaEnemy& e,int tx,int ty,int speed){
    int dx=tx-e.x,dy=ty-e.y,sx=dx<0?-speed:(dx>0?speed:0),sy=dy<0?-speed:(dy>0?speed:0);
    int nx=e.x+sx;if(!blockedAreaPosition(SCR_ARENA,nx,e.y))e.x=nx;int ny=e.y+sy;if(!blockedAreaPosition(SCR_ARENA,e.x,ny))e.y=ny;
}
static void moveEnemyAway(ArenaEnemy& e,int tx,int ty,int speed){
    int dx=e.x-tx,dy=e.y-ty,sx=dx<0?-speed:(dx>0?speed:0),sy=dy<0?-speed:(dy>0?speed:0);
    int nx=e.x+sx;if(!blockedAreaPosition(SCR_ARENA,nx,e.y))e.x=nx;int ny=e.y+sy;if(!blockedAreaPosition(SCR_ARENA,e.x,ny))e.y=ny;
}
static void updateArenaAI(){
    if(gScreen!=SCR_ARENA)return;
    if(gArena.attackCooldown>0)gArena.attackCooldown--;if(gArena.blastCooldown>0)gArena.blastCooldown--;if(gArena.dashCooldown>0)gArena.dashCooldown--;if(gArena.effectTicks>0)gArena.effectTicks--;if(gArena.playerHitFlashTicks>0)gArena.playerHitFlashTicks--;if(gArena.shieldTicks>0)gArena.shieldTicks--;
    for(int i=0;i<48;i++)if(gArena.popup[i].active){gArena.popup[i].ticks--;if(gArena.popup[i].ticks<=0)gArena.popup[i].active=0;}
    for(int i=0;i<36;i++)if(gArena.dropFx[i].active){gArena.dropFx[i].ticks--;if(gArena.dropFx[i].ticks<=0)gArena.dropFx[i].active=0;}
    for(int i=0;i<gArena.enemyCount;i++){ArenaEnemy& e=gArena.enemy[i];if(e.flashTicks>0)e.flashTicks--;if(e.attackFxTicks>0)e.attackFxTicks--;if(e.attackCooldown>0)e.attackCooldown--;}
    for(int i=0;i<72;i++)if(gArena.projectile[i].active){ArenaProjectile& p=gArena.projectile[i];p.x+=p.vx;p.y+=p.vy;p.ticks--;if(p.ticks<=0||p.x<20||p.x>ARENA_WORLD_W-20||p.y<20||p.y>ARENA_WORLD_H-20||blockedAreaPosition(SCR_ARENA,p.x,p.y)){p.active=0;continue;}if(dist2i(p.x,p.y,gAreaX,gAreaY)<=(p.radius+22)*(p.radius+22)){p.active=0;damagePlayerFromEnemy(p.damage);}}
    if(gArena.result!=0)return;
    for(int i=0;i<gArena.enemyCount;i++)if(gArena.enemy[i].alive){ArenaEnemy& e=gArena.enemy[i];int d=dist2i(gAreaX,gAreaY,e.x,e.y);int speed=clampi(2+(gPlayer.level-1)/6,2,5);
        if(e.type==0){
            if(d>62*62)moveEnemyToward(e,gAreaX,gAreaY,speed+1);
            else if(e.attackCooldown<=0){e.attackCooldown=clampi(72-gPlayer.level*2+i*3,36,78);e.attackFxTicks=12;damagePlayerFromEnemy(e.atk);}
        }else if(e.type==1){
            if(d>300*300)moveEnemyToward(e,gAreaX,gAreaY,speed);
            else if(d<145*145)moveEnemyAway(e,gAreaX,gAreaY,speed+1);
            else {int dir=((gMapPulse/10+i)&1)?1:-1;int nx=e.x+dir*speed,ny=e.y-dir*speed;if(!blockedAreaPosition(SCR_ARENA,nx,e.y))e.x=nx;if(!blockedAreaPosition(SCR_ARENA,e.x,ny))e.y=ny;}
            if(e.attackCooldown<=0&&d<470*470){spawnEnemyProjectile(e);e.attackCooldown=clampi(105-gPlayer.level*2+i*4,55,110);e.attackFxTicks=16;}
        }else{
            if(e.aiState==0){if(d>175*175)moveEnemyToward(e,gAreaX,gAreaY,speed);if(e.attackCooldown<=0&&d<380*380){e.aiState=1;e.stateTicks=45;e.targetX=gAreaX;e.targetY=gAreaY;e.hitLocked=0;e.attackFxTicks=45;}}
            else if(e.aiState==1){e.stateTicks--;e.attackFxTicks=e.stateTicks;if(e.stateTicks<=0){e.aiState=2;e.stateTicks=20;e.attackFxTicks=20;}}
            else if(e.aiState==2){moveEnemyToward(e,e.targetX,e.targetY,12+gPlayer.level/4);e.stateTicks--;if(!e.hitLocked&&dist2i(e.x,e.y,gAreaX,gAreaY)<=55*55){damagePlayerFromEnemy(e.atk+12);e.hitLocked=1;}if(e.stateTicks<=0||dist2i(e.x,e.y,e.targetX,e.targetY)<28*28){if(!e.hitLocked&&dist2i(e.x,e.y,gAreaX,gAreaY)<=115*115)damagePlayerFromEnemy(e.atk/2+8);e.aiState=0;e.attackCooldown=clampi(145-gPlayer.level*2+i*5,78,150);e.attackFxTicks=0;}}
        }
        if(gArena.result!=0)break;
    }
}
static void updateWorldMovement(){
    if(gMini.active||gDialogue.active)return;
    if(gScreen!=SCR_MAP&&gScreen!=SCR_DORM&&gScreen!=SCR_LIBRARY&&gScreen!=SCR_ARENA)return;
    // 运行时兜底：若旧存档或异常坐标把角色放进碰撞物，先自动移到最近安全入口。
    if(gScreen!=SCR_MAP&&blockedAreaPosition(gScreen,gAreaX,gAreaY))repairAreaPosition(gScreen);
    int dx=0,dy=0;if(gKeys['A']||gKeys[VK_LEFT])dx--;if(gKeys['D']||gKeys[VK_RIGHT])dx++;if(gKeys['W']||gKeys[VK_UP])dy--;if(gKeys['S']||gKeys[VK_DOWN])dy++;
    if(dx==0&&dy==0)return;int step=gKeys[VK_SHIFT]?7:4;if(dx!=0&&dy!=0)step=gKeys[VK_SHIFT]?5:3;
    if(gScreen==SCR_MAP){if(dx<0)gMapFacing=0;else if(dx>0)gMapFacing=1;else if(dy>0)gMapFacing=2;else gMapFacing=3;int nx=gMapX+dx*step,ny=gMapY+dy*step;bool moved=false;if(!blockedMapPosition(nx,gMapY)){gMapX=nx;moved=true;}if(!blockedMapPosition(gMapX,ny)){gMapY=ny;moved=true;}if(moved)updateTaskEncounter();}
    else {if(dx<0)gAreaFacing=0;else if(dx>0)gAreaFacing=1;else if(dy>0)gAreaFacing=2;else gAreaFacing=3;int nx=gAreaX+dx*step,ny=gAreaY+dy*step;bool moved=false;if(!blockedAreaPosition(gScreen,nx,gAreaY)){gAreaX=nx;moved=true;}if(!blockedAreaPosition(gScreen,gAreaX,ny)){gAreaY=ny;moved=true;}if(moved&&(gScreen==SCR_DORM||gScreen==SCR_LIBRARY))updateInteriorEncounter();}
    InvalidateRect(gHwnd,0,FALSE);
}

static void clickAt(int x,int y){
    clickSound();
    if(gScreen==SCR_MENU){
        for(int i=0;i<3;i++)if(inside(x,y,R(205,260+i*92,555,338+i*92))){gSelectedHero=i;InvalidateRect(gHwnd,0,FALSE);return;}
        if(inside(x,y,R(285,645,535,690))){
            initNewGame();createNewSavePath();gMapX=600;gMapY=760;gAreaX=1000;gAreaY=1140;gLastNearTask=-1;gLastNearInteriorTask=-1;gLastNearNpc=-1;gDialogue.active=0;gScreen=SCR_MAP;saveGame();playBgm();
        }else if(inside(x,y,R(745,645,995,690))){
            gSavePage=0;scanSaveDirectory();gScreen=SCR_LOAD;
        }
        InvalidateRect(gHwnd,0,FALSE);return;
    }
    if(gScreen==SCR_LOAD){
        if(gSaveCount<=0){if(inside(x,y,R(520,625,760,675)))gScreen=SCR_MENU;InvalidateRect(gHwnd,0,FALSE);return;}
        if(inside(x,y,R(80,650,250,695))){gScreen=SCR_MENU;InvalidateRect(gHwnd,0,FALSE);return;}
        int pages=(gSaveCount+5)/6;if(pages>1&&inside(x,y,R(440,650,575,695))&&gSavePage>0){gSavePage--;InvalidateRect(gHwnd,0,FALSE);return;}if(pages>1&&inside(x,y,R(705,650,840,695))&&gSavePage<pages-1){gSavePage++;InvalidateRect(gHwnd,0,FALSE);return;}
        int start=gSavePage*6,visible=gSaveCount-start;if(visible>6)visible=6;for(int i=0;i<visible;i++){RECT cr=saveCardRect(i);if(!inside(x,y,cr))continue;int idx=start+i;SaveEntry& e=gSaveEntries[idx];RECT xr=R(cr.right-48,cr.top+13,cr.right-14,cr.top+47);if(inside(x,y,xr)){if(MessageBoxW(gHwnd,L"确定删除该存档？",L"删除存档",MB_YESNO|MB_ICONINFORMATION)==IDYES){if(DeleteFileW(e.path)){if(wequal(gCurrentSavePath,e.path))gCurrentSavePath[0]=0;scanSaveDirectory();}else MessageBoxW(gHwnd,L"删除失败，请检查文件是否被占用。",L"删除存档",MB_OK|MB_ICONERROR);}InvalidateRect(gHwnd,0,FALSE);return;}WCHAR path[300];wcopy(path,e.path,300);if(loadGameFromPath(path)){enterLoadedGame();}else{MessageBoxW(gHwnd,L"存档损坏，无法读取",L"读取存档",MB_OK|MB_ICONERROR);scanSaveDirectory();gScreen=SCR_LOAD;}InvalidateRect(gHwnd,0,FALSE);return;}
        return;
    }
    if(inside(x,y,R(1090,20,1240,60))){
        gPlayer.musicOn=!gPlayer.musicOn;if(gPlayer.musicOn)playBgm();else stopBgm();InvalidateRect(gHwnd,0,FALSE);return;
    }
    if(gScreen==SCR_ARENA_LEVELS){
        int unlocked=arenaUnlockedStage(),startStage=gArenaStagePage*ARENA_LEVELS_PER_PAGE+1;
        for(int slot=0;slot<ARENA_LEVELS_PER_PAGE;slot++){int stage=startStage+slot;if(stage<=ARENA_MAX_STAGE&&stage<=unlocked&&inside(x,y,arenaStageCardRect(slot))){gArenaStage=stage;InvalidateRect(gHwnd,0,FALSE);return;}}
        int totalPages=(ARENA_MAX_STAGE+ARENA_LEVELS_PER_PAGE-1)/ARENA_LEVELS_PER_PAGE;
        if(inside(x,y,R(65,650,255,695))){leaveArea();return;}
        if(inside(x,y,R(380,650,535,695))&&gArenaStagePage>0){gArenaStagePage--;int first=gArenaStagePage*ARENA_LEVELS_PER_PAGE+1;if(first<=unlocked)gArenaStage=first;InvalidateRect(gHwnd,0,FALSE);return;}
        if(inside(x,y,R(690,650,845,695))&&gArenaStagePage<totalPages-1){gArenaStagePage++;int first=gArenaStagePage*ARENA_LEVELS_PER_PAGE+1;if(first<=unlocked)gArenaStage=first;InvalidateRect(gHwnd,0,FALSE);return;}
        bool selectedVisible=gArenaStage>=startStage&&gArenaStage<startStage+ARENA_LEVELS_PER_PAGE;
        if(inside(x,y,R(990,650,1215,695))&&gArenaStage<=unlocked&&selectedVisible){startArenaStage(gArenaStage);return;}
        return;
    }
    if(gScreen==SCR_MAP||gScreen==SCR_INVENTORY||gScreen==SCR_WAREHOUSE||gScreen==SCR_SHOP||gScreen==SCR_QUESTS||gScreen==SCR_ANALYTICS||gScreen==SCR_NETWORK){
        Screen scr[8]={SCR_MAP,SCR_INVENTORY,SCR_WAREHOUSE,SCR_SHOP,SCR_QUESTS,SCR_ANALYTICS,SCR_NETWORK,SCR_MENU};
        for(int i=0;i<8;i++)if(inside(x,y,R(18,98+i*53,202,142+i*53))){
            memset(gKeys,0,sizeof(gKeys));if(i==7)saveGame();gScreen=scr[i];InvalidateRect(gHwnd,0,FALSE);return;
        }
    }
    if(gScreen==SCR_INVENTORY){
        for(int i=0;i<3;i++){int y0=220+i*105;int* q=i==0?&gPlayer.potion:(i==1?&gPlayer.food:&gPlayer.equip);
            if(inside(x,y,R(930,y0+18,1030,y0+58))&&*q>0){(*q)--;if(i==0)gPlayer.hp=clampi(gPlayer.hp+45,0,gPlayer.maxHp);else if(i==1){gPlayer.hp=clampi(gPlayer.hp+25,0,gPlayer.maxHp);gainExp(5);}else gPlayer.attack+=5;setToast(L"物品使用成功");}
            else if(inside(x,y,R(1050,y0+18,1150,y0+58))&&*q>0){(*q)--;setToast(L"物品已删除");}
        }
    }else if(gScreen==SCR_SHOP){
        int price[3]={35,50,120};
        for(int i=0;i<3;i++){int y0=245+i*103;int* q=i==0?&gPlayer.potion:(i==1?&gPlayer.food:&gPlayer.equip);
            if(inside(x,y,R(500,y0+20,645,y0+63))&&gPlayer.gold>=price[i]){gPlayer.gold-=price[i];(*q)++;setToast(L"购买成功");}
        }
        for(int i=0;i<6;i++){int y0=240+i*55;if(inside(x,y,R(1070,y0+6,1180,y0+40))&&gPlayer.loot[i]>0){gPlayer.loot[i]--;gPlayer.gold+=kLootValues[i];WCHAR b[140];wcopy(b,L"出售 ",140);wcat(b,kLootNames[i],140);wcat(b,L"，获得 ",140);appendInt(b,kLootValues[i],140);wcat(b,L" 金币",140);setToast(b);}}
        if(inside(x,y,R(850,580,1110,615))&&warehouseTotalValue()>0){int total=warehouseTotalValue();for(int i=0;i<6;i++)gPlayer.loot[i]=0;gPlayer.gold+=total;WCHAR b[150];wcopy(b,L"全部掉落物已出售，获得 ",150);appendInt(b,total,150);wcat(b,L" 金币",150);setToast(b);}
    }else if(gScreen==SCR_QUESTS){
        for(int i=0;i<3;i++){int y0=180+i*145;if(inside(x,y,R(900,y0+68,1175,y0+105)))interactQuestPoint(i);}
    }else if(gScreen==SCR_NETWORK){
        if(inside(x,y,R(450,485,700,535))){bool ok=networkRequest(true);setToast(ok?L"分数提交成功":L"连接失败，请先启动服务器");}
        else if(inside(x,y,R(770,485,1020,535))){bool ok=networkRequest(false);setToast(ok?L"排行榜刷新成功":L"排行榜刷新失败");}
    }
    saveGame();InvalidateRect(gHwnd,0,FALSE);
}

static LRESULT CALLBACK WndProc(HWND h,UINT m,WPARAM w,LPARAM l){
    if(m==WM_ERASEBKGND){return 1;}
    if(m==WM_PAINT){
        PAINTSTRUCT ps{};HDC windowDC=BeginPaint(h,&ps);RECT cr{};GetClientRect(h,&cr);
        int width=cr.right-cr.left,height=cr.bottom-cr.top;
        HDC memoryDC=CreateCompatibleDC(windowDC);
        HBITMAP backBuffer=0;
        HGDIOBJ oldBitmap=0;
        HDC dc=windowDC;
        if(memoryDC){
            backBuffer=CreateCompatibleBitmap(windowDC,width,height);
            if(backBuffer){oldBitmap=SelectObject(memoryDC,backBuffer);dc=memoryDC;}
            else {DeleteDC(memoryDC);memoryDC=0;}
        }

        fill(dc,cr,RGBc(13,21,35));
        if(gScreen==SCR_MENU)drawMenu(dc);
        else if(gScreen==SCR_LOAD)drawLoadSaves(dc);
        else if(gScreen==SCR_MAP)drawMap(dc);
        else if(gScreen==SCR_DORM)drawDormMap(dc);
        else if(gScreen==SCR_LIBRARY)drawLibraryMap(dc);
        else if(gScreen==SCR_ARENA_LEVELS)drawArenaLevelSelect(dc);
        else if(gScreen==SCR_ARENA)drawArenaMap(dc);
        else if(gScreen==SCR_INVENTORY)drawInventory(dc);
        else if(gScreen==SCR_WAREHOUSE)drawWarehouse(dc);
        else if(gScreen==SCR_SHOP)drawShop(dc);
        else if(gScreen==SCR_QUESTS)drawQuests(dc);
        else if(gScreen==SCR_ANALYTICS)drawAnalytics(dc);
        else drawNetwork(dc);
        if(gMini.active)drawMiniGameOverlay(dc);
        if(gDialogue.active)drawDialogueOverlay(dc);
        if(gToastTicks>0&&gScreen!=SCR_MENU&&!gMini.active&&!gDialogue.active){fill(dc,R(380,665,1100,705),RGBc(37,63,82));text(dc,gToast,R(400,670,1080,700),gFontBody,RGBc(238,246,255),DT_CENTER|DT_VCENTER|DT_SINGLELINE);}

        if(memoryDC&&backBuffer){
            BitBlt(windowDC,0,0,width,height,memoryDC,0,0,SRCCOPY);
            SelectObject(memoryDC,oldBitmap);
            DeleteObject(backBuffer);
            DeleteDC(memoryDC);
        }
        EndPaint(h,&ps);return 0;
    }
    if(m==WM_LBUTTONDOWN){int x=loWord(l),y=hiWord(l);if(gDialogue.active)advanceDialogue();else if(gMini.active)miniMouseDown(x,y);else clickAt(x,y);return 0;}
    if(m==WM_MOUSEMOVE){if(gMini.active)miniMouseMove(loWord(l),hiWord(l));return 0;}
    if(m==WM_LBUTTONUP){if(gMini.active)miniMouseUp(loWord(l),hiWord(l));return 0;}
    if(m==WM_KEYDOWN){
        int k=(int)(w&0xff);if(k>=0&&k<256)gKeys[k]=true;
        if(((l&(1ll<<30))==0)){
            if(gDialogue.active){if(k=='E'||k==VK_SPACE)advanceDialogue();else if(k==VK_ESCAPE){closeDialogue();setToast(L"已结束 NPC 对话");}return 0;}
            if(gMini.active){if(k==VK_ESCAPE){gMini.active=0;gMini.dragged=-1;setToast(L"已退出当前任务，可再次靠近任务点按 E 继续");InvalidateRect(gHwnd,0,FALSE);}return 0;}
            if(gScreen==SCR_MAP){
                if(k=='E'){int npc=npcNearPlayer();if(npc>=0)startNpcDialogue(npc);else interactQuestPoint(taskNearPlayer());}
                else if(k==VK_SPACE)interactLocation();
            }else if(gScreen==SCR_DORM||gScreen==SCR_LIBRARY){
                if(k=='E'){int npc=npcNearPlayer();if(npc>=0)startNpcDialogue(npc);else interactInteriorTask();}
                else if(k==VK_SPACE&&nearAreaExit())leaveArea();
            }else if(gScreen==SCR_ARENA){
                if(k=='J')arenaSkill(0);else if(k=='K')arenaSkill(1);else if(k=='L')arenaSkill(2);else if(k=='Q')arenaSkill(3);
                else if(k=='R'&&gArena.result!=0){if(gArena.result==2)gPlayer.hp=gPlayer.maxHp;initArenaEnemy();WCHAR b[150]=L"重新挑战第 ";appendInt(b,gArenaStage,150);wcat(b,L" 关",150);setToast(b);}
                else if(k=='N'&&gArena.result==1){startArenaStage(clampi(gArenaStage+1,1,arenaUnlockedStage()));}
                else if(k=='B'&&gArena.result!=0){leaveArea();setToast(L"已从竞技场快捷返回校园");}
                else if(k==VK_SPACE&&nearAreaExit())leaveArea();
            }
        }
        return 0;
    }
    if(m==WM_KEYUP){int k=(int)(w&0xff);if(k>=0&&k<256)gKeys[k]=false;return 0;}
    if(m==WM_TIMER){
        gMapPulse=(gMapPulse+1)%40;gChestRespawnTimer++;if(gChestRespawnTimer>1200||gChestCount==0){spawnTreasureChests();}
        if(gMini.active&&gMini.mode==2){
            gMini.timingPos+=gMini.timingDir;
            if(gMini.timingPos>=100){gMini.timingPos=100;gMini.timingDir=-2;}
            else if(gMini.timingPos<=0){gMini.timingPos=0;gMini.timingDir=2;}
            if((gMapPulse%2)==0)InvalidateRect(h,0,FALSE);
        }
        updateWorldMovement();checkChestPickup();updateArenaAI();
        if(gToastTicks>0){gToastTicks--;if(gToastTicks==0)InvalidateRect(h,0,FALSE);}
        if((gScreen==SCR_MAP||gScreen==SCR_DORM||gScreen==SCR_LIBRARY||gScreen==SCR_ARENA)&&(gMapPulse%2)==0)InvalidateRect(h,0,FALSE);
        return 0;
    }
    if(m==WM_APP+1){setToast(L"游戏已自动保存");return 0;}
    if(m==WM_APP+2){setToast(w?L"校园事件：补给恢复了生命":L"校园事件：获得 25 金币");return 0;}
    if(m==WM_CLOSE){if(gPlayer.magic==0x43525049&&gScreen!=SCR_MENU&&gScreen!=SCR_LOAD)saveGame();gRunning=0;stopBgm();return DefWindowProcW(h,m,w,l);}
    if(m==WM_DESTROY){gRunning=0;PostQuitMessage(0);return 0;}
    return DefWindowProcW(h,m,w,l);
} 

static int mainApp(){HINSTANCE inst=GetModuleHandleW(0);WCHAR exePath[520];DWORD pn=GetModuleFileNameW(inst,exePath,520);if(pn>0&&pn<520){for(int i=(int)pn-1;i>=0;i--){if(exePath[i]==L'\\'||exePath[i]==L'/'){exePath[i]=0;break;}}SetCurrentDirectoryW(exePath);wcopy(gBgmPath,exePath,520);wcat(gBgmPath,L"\\assets\\audio\\bgm.wav",520);gBgmAvailable=GetFileAttributesW(gBgmPath)!=INVALID_FILE_ATTRIBUTES;}loadSpriteAssets();gPlayer.musicOn=1;gFontTitle=CreateFontW(36,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Microsoft YaHei UI");gFontH1=CreateFontW(24,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Microsoft YaHei UI");gFontBody=CreateFontW(18,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Microsoft YaHei UI");gFontSmall=CreateFontW(15,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Microsoft YaHei UI");WNDCLASSEXW wc{};wc.cbSize=sizeof(wc);wc.style=0;wc.lpfnWndProc=(WNDPROC)WndProc;wc.hInstance=inst;wc.hCursor=LoadCursorW(0,IDC_ARROW);wc.lpszClassName=L"CampusRPGStandaloneClass";if(!RegisterClassExW(&wc)){MessageBoxW(0,L"窗口类注册失败。",L"Campus RPG",MB_OK|MB_ICONERROR);return 1;}gHwnd=CreateWindowExW(0,wc.lpszClassName,L"校园 RPG 冒险游戏",WS_OVERLAPPEDWINDOW|WS_VISIBLE,80,50,1296,759,0,0,inst,0);if(!gHwnd){MessageBoxW(0,L"游戏窗口创建失败。",L"Campus RPG",MB_OK|MB_ICONERROR);return 2;}ShowWindow(gHwnd,SW_SHOW);UpdateWindow(gHwnd);if(!gBgmAvailable)MessageBoxW(gHwnd,L"背景音乐文件缺失。请保留 assets\\audio\\bgm.wav，并让 assets 文件夹与 CampusRPG.exe 放在同一目录。",L"音乐文件检查",MB_OK|MB_ICONERROR);else if(!playBgm())MessageBoxW(gHwnd,L"背景音乐加载失败，请检查系统音量或 bgm.wav 文件。",L"音乐播放检查",MB_OK|MB_ICONERROR);SetTimer(gHwnd,1,16,0);DWORD tid=0;HANDLE a=CreateThread(0,0,autosaveThread,0,0,&tid);HANDLE e=CreateThread(0,0,eventThread,0,0,&tid);MSG msg{};while(GetMessageW(&msg,0,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}gRunning=0;KillTimer(gHwnd,1);if(a)CloseHandle(a);if(e)CloseHandle(e);if(gFontTitle)DeleteObject(gFontTitle);if(gFontH1)DeleteObject(gFontH1);if(gFontBody)DeleteObject(gFontBody);if(gFontSmall)DeleteObject(gFontSmall);freeSpriteAssets();return (int)msg.wParam;}
extern "C" void WINAPI WinMainCRTStartup(void){int code=mainApp();ExitProcess((UINT)code);} 
