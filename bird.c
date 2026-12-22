// Win64, no runtime dependencies. All coordinates are physical pixels.
typedef long long H;
typedef unsigned U;
typedef struct {int x,y;} Point;
typedef struct {int left,top,right,bottom;} Rect;
typedef struct {U style; H (*proc)(H,U,H,H); int a,b; H instance,icon,cursor,bg,menu; const char *name;} Class;
extern H GetModuleHandleA(),LoadCursorA(),RegisterClassA(),CreateWindowExA(),SetTimer(),DefWindowProcA(),GetMessageA(),DispatchMessageA(),ShowWindow(),SetCapture(),ReleaseCapture(),GetCursorPos(),CreatePopupMenu(),TrackPopupMenu(),AppendMenuW(),DestroyMenu(),SetForegroundWindow(),SystemParametersInfoA(),SetProcessDPIAware(),UpdateLayeredWindow(),CreateCompatibleDC(),CreateDIBSection(),SelectObject(),ExitProcess(),GetSystemMetrics();
extern const U sprites[];
static U *pixels;
static H dc,win;
static Rect area;
static Point pos,start,origin;
static int drag,moved,tick,hug,still,dir=-1,width=240,menu;
static void bounds(){
 SystemParametersInfoA(48,0,&area,0);
}
static void clamp(){
 if(pos.x>area.right-width)pos.x=area.right-width;
 if(pos.y>area.bottom-width*212/320)pos.y=area.bottom-width*212/320;
 if(pos.x<area.left)pos.x=area.left;
 if(pos.y<area.top)pos.y=area.top;
}
static void paint(){
 int stage=tick%520;
 int frame=hug?3:stage<230?0:stage<295?1:stage<375?2:stage<448?3:0;
 int walk=!still&&!hug&&!drag&&!menu&&stage>=50&&stage<145;
 if(walk){
  pos.x+=dir;
  if(pos.x<=area.left||pos.x+width>=area.right)dir=-dir;
  clamp();
 }
 Point size={width,width*212/320},zero={0,0};
 int rhythm=tick%64;
 int lift=(rhythm<32?rhythm:64-rhythm)/14;
 if(walk){int step=tick%12;lift=step*(12-step)/5;}
 for(int y=0;y<size.y;y++){
  for(int x=0;x<width;x++){
   int offset=frame==3||x<width/2?lift:(walk?7-lift:2-lift); int row=(y+offset)*212/size.y;
   U color=row<212?sprites[(frame*212+row)*320+x*320/width]:0;
   pixels[y*320+x]=color;
  }
 }
 if(frame==3){
  int unit=width/100;
  int top=4+(tick%32<16?tick%32:32-tick%32)/4;
  for(int y=0;y<9*unit;y++)for(int x=0;x<11*unit;x++){
   int a=x/unit-5,b=y/unit;
   if(a<0)a=-a;
   if((b==0&&a>=2&&a<=4)||(b==1&&a>=1)||(b>=2&&a<=8-b))
    pixels[(top+y)*320+width/2-5*unit+x]=0xffee7785;
  }
 }
 U blend=0x01ff0000;
 if(!UpdateLayeredWindow(win,0,&pos,&size,dc,&zero,0,&blend,2))ExitProcess(3);
}
static H proc(H h,U msg,H w,H l){
 Point pt;
 switch(msg){
 case 0x113:
  if(!drag&&!menu){tick++;if(hug)hug--;paint();}
  return 0;
 case 0x201:
  GetCursorPos(&start);origin=pos;drag=1;moved=0;SetCapture(h);return 0;
 case 0x200:
  if(drag){
   GetCursorPos(&pt);int dx=pt.x-start.x,dy=pt.y-start.y;
   if(moved||dx*dx+dy*dy>16){
    moved=1;pos.x=origin.x+dx;pos.y=origin.y+dy;clamp();paint();
   }
  }return 0;
 case 0x202:
  if(drag&&!moved)hug=82;
  drag=0;ReleaseCapture();paint();return 0;
 case 0x215:drag=0;return 0;
 case 0x205:{
  menu=1;GetCursorPos(&pt);H m=CreatePopupMenu();
  AppendMenuW(m,0,1,L"贴贴");
  AppendMenuW(m,0,2,still?L"继续散步":L"停止散步");
  AppendMenuW(m,0,3,L"切换大小");
  AppendMenuW(m,2048,0,0);AppendMenuW(m,0,4,L"退出");
  SetForegroundWindow(h);
  int action=TrackPopupMenu(m,258,pt.x,pt.y,0,h,0LL);DestroyMenu(m);
  if(action==4)ExitProcess(0);
  if(action==1)hug=82;
  if(action==2)still=!still;
  if(action==3){
   int old=width;width=width==240?320:width==320?160:240;
   pos.x+=(old-width)/2;pos.y+=(old-width)*212/320;clamp();
  }
  menu=0;paint();return 0;
 }
 case 0x7e:case 0x1a:bounds();clamp();return 0;
 case 2:ExitProcess(0);return 0;
 }
 return DefWindowProcA(h,msg,w,l);
}
void entry(void){
 SetProcessDPIAware();bounds();
 Class c={0,proc,0,0,GetModuleHandleA(0),0,LoadCursorA(0,32649),0,0,"BirdPair"};
 if(!RegisterClassA(&c))ExitProcess(1);
 pos.x=area.right-width-64;pos.y=area.bottom-170;clamp();
 win=CreateWindowExA(0x80088,c.name,c.name,0x80000000u,pos.x,pos.y,width,159,0LL,0LL,c.instance,0LL);
 dc=CreateCompatibleDC(0);
 int info[12]={40,320,-212,0x200001};
 H bitmap=CreateDIBSection(dc,info,0,&pixels,0LL,0);
 if(!bitmap||!win||!dc)ExitProcess(2);
 SelectObject(dc,bitmap);paint();ShowWindow(win,4);SetTimer(win,1,40,0);
 H message[8];
 while((int)GetMessageA(message,0,0,0)>0)DispatchMessageA(message);
 ExitProcess(0);
}
