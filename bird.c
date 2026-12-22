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
static int drag,moved,tick,still,vertical=-1,dir=-1,width=240,menu;
static void bounds(){
 SystemParametersInfoA(48,0,&area,0);
}
static void clamp(){
 if(pos.x>area.right-width)pos.x=area.right-width;
 if(pos.y>area.bottom-width*212/320)pos.y=area.bottom-width*212/320;
 if(pos.x<area.left)pos.x=area.left;
 if(pos.y<area.top)pos.y=area.top;
}
extern const unsigned char cuddle[];
enum {IDLE, WALK, BACK, LOOK, HUG, JUMP, DANCE, SLEEP, BALL, BOW};
static int mode,age;
static const int duration[]={65,92,59,48,81,88,128,145,120,74};
static const unsigned char sequence[]={IDLE,JUMP,LOOK,HUG,WALK,BALL,BOW,BACK,DANCE,SLEEP};
static void play(int next){mode=next;age=0;}
static void nextAction(void){
 unsigned i=0;
 while(sequence[i]!=mode)i++;
 do {i=(i+1)%sizeof(sequence);} while(still&&sequence[i]==WALK);
 play(sequence[i]);
}
static void releaseClick(void){if(drag&&!moved)nextAction();drag=0;}
static void advance(){
 tick=(tick+1)%9600;
 if(++age>=2*duration[mode])nextAction();
 if(mode==WALK&&!still){
  pos.x+=dir*2;
  pos.y+=vertical;
  clamp();
  if(pos.x<=area.left)dir=1;
  else if(pos.x+width>=area.right)dir=-1;
  if(pos.y<=area.top)vertical=1;
  else if(pos.y+width*212/320>=area.bottom)vertical=-1;
 }
}
static int wave(int t,int n){
 int k=t%(2*n);return k<n?k:2*n-k;
}
static int arc(int t,int n,int height){
 int k=t%n;return 4*k*(n-k)*height/(n*n);
}
static int movieFrame(){
 static const unsigned char delays[]={7,6,7,13,7,7,6,7,7,13,7,6,7,7,13,7,6,7,7,6,7,13,7,7,13,7,6,7,13,7,13,7,13,7,7,6,7,7,6,7,7,7};
 int time=(age%duration[HUG])*4;
 for(int i=0;i<42;i++){if(time<delays[i])return i;time-=delays[i];}
 return 41;
}
static void icon(int cx,int cy,const unsigned char *rows,U color,int s){
 int unit=(width*s+159)/320;
 for(int j=0;j<8*unit;j++)for(int i=0;i<8*unit;i++){
  int x=cx*width/320+i-4*unit,y=cy*width/320+j-4*unit;
  if((rows[j/unit]&(128>>(i/unit)))&&(unsigned)x<width&&(unsigned)y<width*212/320)pixels[y*320+x]=color;
 }
}
static void render(){
 static const unsigned char heart[]={0,102,255,255,126,60,24,0},note[]={15,9,15,9,9,57,123,48},zzz[]={0,126,6,12,24,48,126,0},ball[]={60,126,255,255,255,255,126,60},shine[]={0,48,96,0,0,0,0,0};
 int f=mode==BACK?1:mode==LOOK||mode==BALL||mode==BOW?2:0;
 int h=width*212/320;
 for(int y=0;y<h;y++)for(int x=0;x<width;x++)pixels[y*320+x]=0;
 if(mode==HUG){
  const U *palette=(const U *)cuddle;
  const unsigned char *src=cuddle+1024+movieFrame()*208*112;
  for(int y=0;y<h;y++){
   int row=y*212/h-40;
   if(row<0)continue;
   for(int x=0;x<width;x++){
    int k=src[(row*112/172)*208+x*208/width];
    if(k!=cuddle[1024])pixels[y*320+x]=palette[k]|0xff000000;
   }
  }
  icon(156,25-wave(age,12),heart,0xfff37688,3);
  return;
 }
 for(int side=0;side<2;side++){
  int t=age+side*11,up=wave(tick+side*20,32)/10,tilt=0,dx=0,squash=0;
  int sign=side?-1:1;
  if(mode==WALK&&!still)up=arc(t,12,9);
  if(mode==JUMP){up=arc(t,22,55);tilt=(wave(t,11)-5)*2;}
  if(mode==DANCE){tilt=(wave(age,16)-8)*3;up=arc(age+side*8,16,21);dx=sign*6;}
  if(mode==BACK)dx=sign*wave(age,10);
  if(mode==SLEEP){squash=17+wave(t,32)/4;tilt=sign*5;}
  if(mode==BOW){int a=arc(age,37,18);tilt=sign*a;dx=sign*a/3;squash=a;}
  if(mode==BALL){int a=wave(age+side*24,24);up=a<7?(7-a)*2:0;tilt=sign*up/2;}
  for(int y=0;y<h;y++){
   int v=y*212/h+up+(tilt<0?-tilt:tilt)/2;
   if(v>=212)continue;
   for(int x=0;x<width;x++){
    int u=x*320/width-dx;
    int sx=u+(v-162)*tilt/100;
    int sy=v-(u-80-side*160)*tilt/100-(212-v)*squash/100;
    if((unsigned)(sx-side*160)>=160||(unsigned)sy>=212)continue;
    U c=sprites[(f*212+sy)*320+sx];
    if(c)pixels[y*320+x]=c;
   }
  }
  if(mode==DANCE)icon(67+side*182,52-wave(t,24),note,side?0xfff9bd50:0xff82b6f5,3);
  if(mode==SLEEP)icon(78+side*160,78-wave(t,30),zzz,0xff90b7db,3);
 }
 if(mode==BALL){
  int x=92+wave(age,24)*136/24,y=100-arc(age,24,73);
  icon(x,y,ball,0xffec9252,4);icon(x,y,shine,0xffffebaa,4);
 }
}
static void paint(){
 Point size={width,width*212/320},zero={0,0};
 render();
 U blend=0x01ff0000;
 if(!UpdateLayeredWindow(win,0,&pos,&size,dc,&zero,0,&blend,2))ExitProcess(3);
}
// Owner-drawn rows keep native popup focus, dismissal and keyboard handling.
extern H FillRect(),DrawTextW(),CreateSolidBrush(),DeleteObject(),SetTextColor(),SetBkMode(),RoundRect(),GetStockObject(),CreateFontW(),GetDeviceCaps();
typedef struct {U type,id,item,w,h;H data;} Measure;
typedef struct {U type,id,item,action,state;H hwnd,dc;Rect box;H data;} Draw;
static int dpi;
static int px(int n){return (n*dpi+48)/96;}
static const unsigned short *label(U id){
 switch(id){
 case 1:return L"贴贴蹭蹭";
 case 2:return still?L"继续散步":L"暂停散步";
 case 3:return L"切换大小";
 case 4:return L"回窝休息（退出）";
 case 5:return L"轮流跳高";
 case 6:return L"双鸟舞会";
 case 7:return L"打个小盹";
 case 8:return L"来回顶球";
 case 9:return L"互相鞠躬";
 default:return L"现在去散步";
 }
}
static void paintRow(Draw *d){
 static const unsigned char icons[][8]={
 {0},{0,102,255,255,126,60,24,0},{0,102,102,102,102,102,102,0},
 {255,129,129,129,241,145,145,255},{24,60,126,255,102,102,102,0},
 {24,60,126,24,24,0,60,126},{15,9,15,9,9,57,123,48},
 {28,48,96,96,99,126,60,0},{60,102,207,159,249,243,102,60},
 {0,66,231,102,0,24,60,0},{96,102,6,96,96,6,6,0},
 {32,48,56,60,56,48,32,0}};
 static const U colors[]={0,0x8071ed,0x86a06b,0xc59095,0x657cab,0x4fa4ed,0xc483a6,0xcd9875,0x5199ea,0x879dc1,0x77a457,0x77a457};
 U id=d->item;
 if(!id||id>10)return;
 H dc=d->dc;
 Rect r=d->box;
 H paper=CreateSolidBrush(0xf2faff);
 FillRect(dc,&r,paper);DeleteObject(paper);
 if(d->state&1){
  H b=CreateSolidBrush(id==1||id==4?0xe1e2ff:0xd9f1e5);
  H old=SelectObject(dc,b),pen=SelectObject(dc,GetStockObject(8));
  RoundRect(dc,r.left+px(4),r.top+px(1),r.right-px(4),r.bottom-px(1),px(16),px(16));
  SelectObject(dc,pen);SelectObject(dc,old);DeleteObject(b);
 }
 int k=id==2&&still?11:id,unit=px(2),x=r.left+px(16),y=(r.top+r.bottom)/2-4*unit;
 H ink=CreateSolidBrush(colors[k]);
 for(int j=0;j<8;j++)for(int i=0;i<8;i++)if(icons[k][j]&(128>>i)){
  Rect dot={x+i*unit,y+j*unit,x+(i+1)*unit,y+(j+1)*unit};
  FillRect(dc,&dot,ink);
 }
 DeleteObject(ink);
 H font=CreateFontW(-px(15),0,0,0,500,0,0,0,1,0,0,5,0,L"Microsoft YaHei UI");
 H old=SelectObject(dc,font);
 int bg=SetBkMode(dc,1);
 U color=SetTextColor(dc,id==4?0x565299:0x434b47);
 r.left+=px(45);
 DrawTextW(dc,label(id),-1,&r,36);
 SetTextColor(dc,color);SetBkMode(dc,bg);SelectObject(dc,old);DeleteObject(font);
}
static H proc(H h,U msg,H w,H l){
 Point pt;
 switch(msg){
 case 0x2c:{Measure *m=(Measure*)l;if(m&&m->type==1){m->w=px(182);m->h=px(33);return 1;}break;}
 case 0x2b:{Draw *d=(Draw*)l;if(d&&d->type==1){paintRow(d);return 1;}break;}
 case 0x113:
  if(!drag&&!menu){advance();paint();}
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
  releaseClick();ReleaseCapture();paint();return 0;
 case 0x215:drag=0;return 0;
 case 0x205:{
  menu=1;GetCursorPos(&pt);H m=CreatePopupMenu();
  static const unsigned char rows[]={1,10,5,6,7,8,9,0,2,3,0,4};
  for(unsigned i=0;i<sizeof(rows);i++)AppendMenuW(m,rows[i]?256:2048,rows[i],0LL);
  SetForegroundWindow(h);
  int action=TrackPopupMenu(m,258,pt.x,pt.y,0,h,0LL);DestroyMenu(m);
  if(action==4)ExitProcess(0);
  if(action==1)play(HUG);
  if(action>=5&&action<=9)play(action);
  if(action==10){still=0;play(WALK);}
  if(action==2){still=!still;if(!still)play(WALK);else if(mode==WALK)nextAction();}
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
 dc=CreateCompatibleDC(0);dpi=GetDeviceCaps(dc,88);if(dpi<96)dpi=96;
 int info[12]={40,320,-212,0x200001};
 H bitmap=CreateDIBSection(dc,info,0,&pixels,0LL,0);
 if(!bitmap||!win||!dc)ExitProcess(2);
 SelectObject(dc,bitmap);paint();ShowWindow(win,4);SetTimer(win,1,40,0);
 H message[8];
 while((int)GetMessageA(message,0,0,0)>0)DispatchMessageA(message);
 ExitProcess(0);
}
