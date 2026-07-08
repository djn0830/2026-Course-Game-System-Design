// Campus RPG local TCP leaderboard server - native Win32 x64, no external runtime.
extern "C" {
typedef void* HANDLE; typedef void* HWND; typedef void* HINSTANCE; typedef void* HICON; typedef void* HCURSOR; typedef void* HBRUSH; typedef void* HDC; typedef void* HGDIOBJ; typedef void* HFONT; typedef void* HMENU; typedef unsigned long DWORD; typedef long LONG; typedef unsigned int UINT; typedef unsigned long long WPARAM; typedef long long LPARAM; typedef long long LRESULT; typedef int BOOL; typedef unsigned short WORD; typedef unsigned char BYTE; typedef wchar_t WCHAR; typedef const WCHAR* LPCWSTR; typedef void* LPVOID; typedef unsigned long long SIZE_T; typedef LRESULT (*WNDPROC)(HWND,UINT,WPARAM,LPARAM); typedef DWORD (*LPTHREAD_START_ROUTINE)(LPVOID);
struct POINT{LONG x,y;}; struct RECT{LONG left,top,right,bottom;}; struct PAINTSTRUCT{HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore; BOOL fIncUpdate; BYTE rgbReserved[32];}; struct MSG{HWND hwnd;UINT message;WPARAM wParam;LPARAM lParam;DWORD time;POINT pt;DWORD lPrivate;}; struct WNDCLASSEXW{UINT cbSize;UINT style;WNDPROC lpfnWndProc;int cbClsExtra;int cbWndExtra;HINSTANCE hInstance;HICON hIcon;HCURSOR hCursor;HBRUSH hbrBackground;LPCWSTR lpszMenuName;LPCWSTR lpszClassName;HICON hIconSm;};
__declspec(dllimport) void __stdcall ExitProcess(UINT); __declspec(dllimport) HINSTANCE __stdcall GetModuleHandleW(LPCWSTR); __declspec(dllimport) HANDLE __stdcall CreateThread(LPVOID,SIZE_T,LPTHREAD_START_ROUTINE,LPVOID,DWORD,DWORD*); __declspec(dllimport) void __stdcall Sleep(DWORD); __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE);
__declspec(dllimport) WORD __stdcall RegisterClassExW(const WNDCLASSEXW*); __declspec(dllimport) HWND __stdcall CreateWindowExW(DWORD,LPCWSTR,LPCWSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,LPVOID); __declspec(dllimport) BOOL __stdcall ShowWindow(HWND,int); __declspec(dllimport) BOOL __stdcall UpdateWindow(HWND); __declspec(dllimport) int __stdcall GetMessageW(MSG*,HWND,UINT,UINT); __declspec(dllimport) BOOL __stdcall TranslateMessage(const MSG*); __declspec(dllimport) LRESULT __stdcall DispatchMessageW(const MSG*); __declspec(dllimport) LRESULT __stdcall DefWindowProcW(HWND,UINT,WPARAM,LPARAM); __declspec(dllimport) void __stdcall PostQuitMessage(int); __declspec(dllimport) BOOL __stdcall InvalidateRect(HWND,const RECT*,BOOL); __declspec(dllimport) HDC __stdcall BeginPaint(HWND,PAINTSTRUCT*); __declspec(dllimport) BOOL __stdcall EndPaint(HWND,const PAINTSTRUCT*); __declspec(dllimport) int __stdcall FillRect(HDC,const RECT*,HBRUSH); __declspec(dllimport) int __stdcall DrawTextW(HDC,LPCWSTR,int,RECT*,UINT); __declspec(dllimport) int __stdcall SetBkMode(HDC,int); __declspec(dllimport) unsigned long __stdcall SetTextColor(HDC,unsigned long); __declspec(dllimport) int __stdcall MessageBoxW(HWND,LPCWSTR,LPCWSTR,UINT);
__declspec(dllimport) HBRUSH __stdcall CreateSolidBrush(unsigned long); __declspec(dllimport) BOOL __stdcall DeleteObject(HGDIOBJ); __declspec(dllimport) HFONT __stdcall CreateFontW(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,LPCWSTR); __declspec(dllimport) HGDIOBJ __stdcall SelectObject(HDC,HGDIOBJ);
typedef unsigned long long SOCKET; struct SOCKADDR{unsigned short sa_family;char sa_data[14];}; struct SOCKADDR_IN{short sin_family;unsigned short sin_port;unsigned long sin_addr;char sin_zero[8];};
__declspec(dllimport) int __stdcall WSAStartup(WORD,LPVOID); __declspec(dllimport) int __stdcall WSACleanup(void); __declspec(dllimport) SOCKET __stdcall socket(int,int,int); __declspec(dllimport) int __stdcall bind(SOCKET,const SOCKADDR*,int); __declspec(dllimport) int __stdcall listen(SOCKET,int); __declspec(dllimport) SOCKET __stdcall accept(SOCKET,SOCKADDR*,int*); __declspec(dllimport) int __stdcall send(SOCKET,const char*,int,int); __declspec(dllimport) int __stdcall recv(SOCKET,char*,int,int); __declspec(dllimport) int __stdcall closesocket(SOCKET); __declspec(dllimport) unsigned short __stdcall htons(unsigned short); __declspec(dllimport) unsigned long __stdcall htonl(unsigned long);
}
#define WINAPI __stdcall
#define CALLBACK __stdcall
#define TRUE 1
#define FALSE 0
#define WM_PAINT 0x000F
#define WM_DESTROY 0x0002
#define WM_CLOSE 0x0010
#define WM_APP 0x8000
#define CS_HREDRAW 2
#define CS_VREDRAW 1
#define WS_OVERLAPPEDWINDOW 0x00CF0000u
#define WS_VISIBLE 0x10000000u
#define SW_SHOW 5
#define TRANSPARENT 1
#define DT_CENTER 1
#define DT_VCENTER 4
#define DT_SINGLELINE 0x20
#define DT_WORDBREAK 0x10
#define DT_NOPREFIX 0x800
#define MB_OK 0
#define MB_ICONERROR 0x10
#define AF_INET 2
#define SOCK_STREAM 1
#define IPPROTO_TCP 6
#define INVALID_SOCKET ((SOCKET)~0ull)
#define SOCKET_ERROR (-1)
#define INADDR_ANY 0u
#define SOMAXCONN 0x7fffffff
#define DEFAULT_CHARSET 1
#define OUT_DEFAULT_PRECIS 0
#define CLIP_DEFAULT_PRECIS 0
#define CLEARTYPE_QUALITY 5
#define DEFAULT_PITCH 0
#define FF_DONTCARE 0
#define FW_BOLD 700
#define FW_NORMAL 400
extern "C" void* memcpy(void* d,const void* s,SIZE_T n){BYTE* a=(BYTE*)d;const BYTE* b=(const BYTE*)s;for(SIZE_T i=0;i<n;i++)a[i]=b[i];return d;} extern "C" void* memset(void* d,int c,SIZE_T n){BYTE* a=(BYTE*)d;for(SIZE_T i=0;i<n;i++)a[i]=(BYTE)c;return d;}
static unsigned long RGBc(int r,int g,int b){return (unsigned long)(r|(g<<8)|(b<<16));}
static int alen(const char* s){int n=0;while(s&&s[n])n++;return n;} static int parseInt(const char* s){int v=0;while(*s>='0'&&*s<='9'){v=v*10+(*s-'0');s++;}return v;} static void appendInt(char* d,int v,int cap){int n=alen(d);char r[24];int k=0;if(v==0)r[k++]='0';else while(v>0&&k<24){r[k++]=(char)('0'+v%10);v/=10;}while(k>0&&n<cap-1)d[n++]=r[--k];d[n]=0;}
static HWND gHwnd=0; static volatile int gRun=1; static volatile int gConnections=0; static volatile int gSubmissions=0; static int gScores[5]={0,0,0,0,0}; static HFONT gTitle=0,gBody=0;
static void sortScores(){for(int i=0;i<5;i++)for(int j=i+1;j<5;j++)if(gScores[j]>gScores[i]){int t=gScores[i];gScores[i]=gScores[j];gScores[j]=t;}}
static DWORD WINAPI serverThread(LPVOID){BYTE wsa[512]{};if(WSAStartup(0x0202,wsa)!=0){return 1;}SOCKET srv=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);if(srv==INVALID_SOCKET){WSACleanup();return 2;}SOCKADDR_IN a{};a.sin_family=AF_INET;a.sin_port=htons(27015);a.sin_addr=htonl(INADDR_ANY);if(bind(srv,(const SOCKADDR*)&a,sizeof(a))==SOCKET_ERROR||listen(srv,SOMAXCONN)==SOCKET_ERROR){closesocket(srv);WSACleanup();return 3;}while(gRun){SOCKET c=accept(srv,0,0);if(c==INVALID_SOCKET){Sleep(100);continue;}gConnections++;char req[128];int n=recv(c,req,127,0);if(n>0){req[n]=0;if(n>7&&req[0]=='S'&&req[1]=='U'&&req[2]=='B'){int sc=parseInt(req+7);gScores[4]=sc;sortScores();gSubmissions++;const char* ok="Score submitted. TCP communication OK.";send(c,ok,alen(ok),0);}else{char out[240];out[0]=0;const char* p="Top scores: ";int k=0;while(p[k]){out[k]=p[k];k++;}out[k]=0;for(int i=0;i<5;i++){appendInt(out,gScores[i],240);if(i<4){int z=alen(out);out[z]=',';out[z+1]=' ';out[z+2]=0;}}send(c,out,alen(out),0);}}closesocket(c);InvalidateRect(gHwnd,0,FALSE);}closesocket(srv);WSACleanup();return 0;}
static LRESULT CALLBACK WndProc(HWND h,UINT m,WPARAM w,LPARAM l){(void)w;(void)l;if(m==WM_PAINT){PAINTSTRUCT ps{};HDC dc=BeginPaint(h,&ps);RECT all{0,0,620,360};HBRUSH bg=CreateSolidBrush(RGBc(17,28,45));FillRect(dc,&all,bg);DeleteObject(bg);SelectObject(dc,gTitle);SetBkMode(dc,TRANSPARENT);SetTextColor(dc,RGBc(102,195,255));RECT r1{20,28,600,85};DrawTextW(dc,L"Campus RPG 排行榜服务器",-1,&r1,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);SelectObject(dc,gBody);SetTextColor(dc,RGBc(235,242,250));RECT r2{55,110,565,160};DrawTextW(dc,L"TCP 服务器正在监听 127.0.0.1:27015",-1,&r2,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);WCHAR b1[80]=L"客户端连接次数：";int n1=10,v=gConnections;WCHAR tmp[20];int k=0;if(v==0)tmp[k++]=L'0';else{WCHAR rr[20];int q=0;while(v){rr[q++]=(WCHAR)(L'0'+v%10);v/=10;}while(q)tmp[k++]=rr[--q];}tmp[k]=0;while(b1[n1])n1++;for(int i=0;tmp[i]&&n1<79;i++)b1[n1++]=tmp[i];b1[n1]=0;RECT r3{80,185,540,225};DrawTextW(dc,b1,-1,&r3,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);WCHAR b2[80]=L"成功提交分数：";int n2=8;v=gSubmissions;k=0;if(v==0)tmp[k++]=L'0';else{WCHAR rr[20];int q=0;while(v){rr[q++]=(WCHAR)(L'0'+v%10);v/=10;}while(q)tmp[k++]=rr[--q];}tmp[k]=0;while(b2[n2])n2++;for(int i=0;tmp[i]&&n2<79;i++)b2[n2++]=tmp[i];b2[n2]=0;RECT r4{80,225,540,265};DrawTextW(dc,b2,-1,&r4,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);SetTextColor(dc,RGBc(118,202,157));RECT r5{50,292,570,332};DrawTextW(dc,L"请保持此窗口打开，然后启动 CampusRPG.exe 演示网络挑战。",-1,&r5,DT_CENTER|DT_VCENTER|DT_WORDBREAK|DT_NOPREFIX);EndPaint(h,&ps);return 0;}if(m==WM_CLOSE){gRun=0;return DefWindowProcW(h,m,w,l);}if(m==WM_DESTROY){gRun=0;PostQuitMessage(0);return 0;}return DefWindowProcW(h,m,w,l);}
static int mainApp(){HINSTANCE inst=GetModuleHandleW(0);gTitle=CreateFontW(28,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Microsoft YaHei UI");gBody=CreateFontW(18,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Microsoft YaHei UI");WNDCLASSEXW wc{};wc.cbSize=sizeof(wc);wc.style=CS_HREDRAW|CS_VREDRAW;wc.lpfnWndProc=WndProc;wc.hInstance=inst;wc.lpszClassName=L"CampusRPGServerClass";if(!RegisterClassExW(&wc))return 1;gHwnd=CreateWindowExW(0,wc.lpszClassName,L"Campus RPG TCP 排行榜服务器",WS_OVERLAPPEDWINDOW|WS_VISIBLE,230,150,636,399,0,0,inst,0);if(!gHwnd){MessageBoxW(0,L"服务器窗口创建失败",L"Campus RPG Server",MB_OK|MB_ICONERROR);return 2;}ShowWindow(gHwnd,SW_SHOW);UpdateWindow(gHwnd);DWORD tid=0;HANDLE t=CreateThread(0,0,serverThread,0,0,&tid);MSG msg{};while(GetMessageW(&msg,0,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}gRun=0;if(t)CloseHandle(t);if(gTitle)DeleteObject(gTitle);if(gBody)DeleteObject(gBody);return (int)msg.wParam;}
extern "C" void WINAPI WinMainCRTStartup(void){ExitProcess((UINT)mainApp());}
