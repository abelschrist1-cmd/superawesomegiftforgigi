#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
#if defined(__EMSCRIPTEN__)
#include <emscripten/emscripten.h>
#define API EMSCRIPTEN_KEEPALIVE
#else
#define API
#endif
namespace {
constexpr int W=320,H=480;
uint32_t fb[W*H];
uint32_t rgb(int r,int g,int b){return 0xff000000u|(uint32_t(b)<<16)|(uint32_t(g)<<8)|uint32_t(r);}
void pixel(int x,int y,uint32_t c){if(x>=0&&y>=0&&x<W&&y<H)fb[y*W+x]=c;}
void blend(int x,int y,uint32_t c,float a){
 if(x<0||y<0||x>=W||y>=H)return;uint32_t d=fb[y*W+x];
 int r=d&255,g=(d>>8)&255,b=(d>>16)&255;
 pixel(x,y,rgb(int(r+((c&255)-r)*a),int(g+(((c>>8)&255)-g)*a),int(b+(((c>>16)&255)-b)*a)));
}
void box(int x,int y,int w,int h,uint32_t c){for(int j=y;j<y+h;++j)for(int i=x;i<x+w;++i)pixel(i,j,c);}
void ellipse(float cx,float cy,float rx,float ry,uint32_t c){
 for(int y=int(cy-ry-1);y<=int(cy+ry+1);++y)for(int x=int(cx-rx-1);x<=int(cx+rx+1);++x){
  float dx=(x-cx)/rx,dy=(y-cy)/ry;if(dx*dx+dy*dy<=1)pixel(x,y,c);
 }
}
void line(int x0,int y0,int x1,int y1,int thick,uint32_t c){
 int dx=abs(x1-x0),sx=x0<x1?1:-1,dy=-abs(y1-y0),sy=y0<y1?1:-1,e=dx+dy;
 for(;;){for(int yy=-thick/2;yy<=thick/2;++yy)for(int xx=-thick/2;xx<=thick/2;++xx)if(xx*xx+yy*yy<=thick*thick/2+1)pixel(x0+xx,y0+yy,c);
 if(x0==x1&&y0==y1)break;int q=2*e;if(q>=dy){e+=dy;x0+=sx;}if(q<=dx){e+=dx;y0+=sy;}}
}
void poly(const std::vector<int>&p,uint32_t c){
 int n=int(p.size()/2),lo=H,hi=0;for(int i=0;i<n;++i){lo=std::min(lo,p[i*2+1]);hi=std::max(hi,p[i*2+1]);}
 for(int y=std::max(0,lo);y<=std::min(H-1,hi);++y){std::vector<int> nodes;
 for(int i=0,j=n-1;i<n;j=i++) {int yi=p[i*2+1],yj=p[j*2+1];if((yi<y&&yj>=y)||(yj<y&&yi>=y))nodes.push_back(p[i*2]+(y-yi)*(p[j*2]-p[i*2])/(yj-yi));}
 std::sort(nodes.begin(),nodes.end());for(size_t k=0;k+1<nodes.size();k+=2)for(int x=nodes[k];x<=nodes[k+1];++x)pixel(x,y,c);}
}
uint32_t hsv(float h){
 h=fmodf(h,360);if(h<0)h+=360;float s=.82f,v=1,c=v*s,x=c*(1-fabsf(fmodf(h/60,2)-1)),m=v-c,r=0,g=0,b=0;
 if(h<60){r=c;g=x;}else if(h<120){r=x;g=c;}else if(h<180){g=c;b=x;}else if(h<240){g=x;b=c;}else if(h<300){r=x;b=c;}else{r=c;b=x;}
 return rgb(int((r+m)*255),int((g+m)*255),int((b+m)*255));
}
void leaf(float x,float y,float angle,float scale,int sway){
 float a=angle+sway*.025f,dx=cosf(a),dy=sinf(a),nx=-dy,ny=dx,len=27*scale,w=9*scale;
 poly({int(x),int(y),int(x+dx*len+nx*w),int(y+dy*len+ny*w),int(x+dx*len*1.35f),int(y+dy*len*1.35f),int(x+dx*len-nx*w),int(y+dy*len-ny*w)},rgb(17,70,43));
 ellipse(x+dx*len*.62f,y+dy*len*.62f,w*.62f,len*.28f,rgb(37,111,65));
 line(int(x),int(y),int(x+dx*len*1.2f),int(y+dy*len*1.2f),1,rgb(119,158,91));
}
void rose(float x,float y,float s,int v){
 const uint32_t deep[]={rgb(105,10,37),rgb(130,17,42),rgb(158,34,52),rgb(111,25,73),rgb(173,54,60)};
 const uint32_t mid[]={rgb(187,30,64),rgb(218,49,76),rgb(234,82,91),rgb(186,65,122),rgb(238,112,101)};
 const uint32_t light[]={rgb(248,112,126),rgb(255,132,142),rgb(255,155,151),rgb(235,130,169),rgb(255,175,145)};
 uint32_t d=deep[v%5],m=mid[v%5],l=light[v%5];
 ellipse(x,y+5*s,29*s,24*s,d);
 ellipse(x-16*s,y+3*s,14*s,19*s,m);ellipse(x+16*s,y+3*s,14*s,19*s,m);
 ellipse(x,y-12*s,19*s,14*s,l);ellipse(x-9*s,y-3*s,14*s,16*s,m);ellipse(x+10*s,y-4*s,14*s,16*s,l);
 ellipse(x,y+2*s,16*s,15*s,d);ellipse(x-8*s,y+1*s,10*s,12*s,l);ellipse(x+8*s,y+1*s,10*s,12*s,m);
 ellipse(x,y-4*s,9*s,10*s,l);ellipse(x-2*s,y-3*s,4*s,5*s,d);
 box(int(x-17*s),int(y-10*s),int(4*s),int(2*s),rgb(255,192,185));
 box(int(x+10*s),int(y-13*s),int(5*s),int(2*s),rgb(255,194,186));
 // Tiny folded outer petal notches make the silhouette read as a rose.
 ellipse(x-24*s,y+4*s,5*s,8*s,d);ellipse(x+24*s,y+4*s,5*s,8*s,d);
}
void flowerCalyx(float x,float y){for(int i=0;i<5;++i){float a=i*6.28318f/5;line(int(x),int(y),int(x+cosf(a)*13),int(y+sinf(a)*13),3,rgb(35,105,56));}}
void bow(){
 poly({134,362,157,373,150,387,122,371},rgb(199,47,75));
 poly({163,373,186,360,202,371,174,388},rgb(224,72,91));
 ellipse(160,377,7,7,rgb(255,157,157));
 line(153,380,143,405,5,rgb(171,29,60));line(168,380,179,405,5,rgb(171,29,60));
}
void bouquet(float t){
 int frame=int(t*5.0f)%4;
 int bob=frame==1?1:(frame==3?-1:0);
 // Stems sit behind the wrapping; the leaf poses change in crisp sprite steps.
 line(111,194,126+frame-1,381,4,rgb(27,91,52));line(160,165,160,382,4,rgb(29,98,56));line(210,194,194-frame+1,381,4,rgb(27,91,52));
 leaf(145,264,-2.5f,.95f,frame-1);leaf(176,286,-.65f,1.05f,1-frame);
 leaf(128,310,-2.8f,.82f,frame);leaf(191,317,-.3f,.9f,1-frame);leaf(155,333,-1.9f,.72f,frame);
 rose(111,174+bob,.82f,3);rose(160,142-bob,1.05f,0);rose(210,174+bob,.82f,1);rose(137,207+bob,.67f,2);rose(184,207-bob,.67f,4);
 flowerCalyx(111,195);flowerCalyx(160,165);flowerCalyx(210,195);
 for(int i=0;i<7;++i){int x=111+i*16,y=228+(i%3)*6;line(x,y,x+(i%2?7:-7),y-23,2,rgb(42,112,65));ellipse(x+(i%2?7:-7),y-24,3,4,rgb(245,174,177));}
 // Paper layers, folded facets, seam highlights.
 poly({91,246,229,246,197,412,122,412},rgb(100,47,51));
 poly({84,251,236,251,192,414,128,414},rgb(239,223,204));
 poly({84,251,160,299,236,251,192,414,128,414},rgb(250,239,222));
 poly({84,251,128,414,145,414,137,293},rgb(221,199,181));
 line(86,253,151,304,2,rgb(255,250,238));line(234,253,169,304,2,rgb(255,250,238));
 line(128,414,160,304,2,rgb(194,166,151));line(192,414,160,304,2,rgb(194,166,151));
 line(128,414,192,414,3,rgb(255,246,229));bow();
}
const char* glyph(char c){
 switch(c){
 case 'I':return "11111/00100/00100/00100/00100/00100/11111";
 case 'L':return "10000/10000/10000/10000/10000/10000/11111";
 case 'O':return "01110/10001/10001/10001/10001/10001/01110";
 case 'V':return "10001/10001/10001/10001/01010/01010/00100";
 case 'E':return "11111/10000/10000/11110/10000/10000/11111";
 case 'U':return "10001/10001/10001/10001/10001/10001/01110";
 case 'Y':return "10001/10001/01010/00100/00100/00100/00100";
 case 'G':return "01110/10001/10000/10111/10001/10001/01110";
 default:return "";
 }}
void words(float t,float alpha){
 const char* lines[]={"I LOVE YOU","GIGI"};
 for(int row=0;row<2;++row){
  int width=row==0?252:112,x=(W-width)/2,y=row==0?190:242;
  for(int i=0;lines[row][i];++i){char ch=lines[row][i];if(ch==' '){x+=12;continue;}
   const char* p=glyph(ch);int gx=0,gy=0;
   for(;*p;++p){if(*p=='/'){++gy;gx=0;continue;}if(*p=='1'){
    uint32_t c=hsv(t*76+gx*15+gy*5+i*9);
    for(int yy=0;yy<4;++yy)for(int xx=0;xx<4;++xx)blend(x+gx*4+xx,y+gy*4+yy,c,alpha);
    for(int xx=0;xx<4;++xx)blend(x+gx*4+xx,y+gy*4,c,alpha*.45f);
   }++gx;}x+=28;
  }
 }
}
void bg(){std::fill(fb,fb+W*H,rgb(9,8,14));for(int y=0;y<H;++y)for(int x=0;x<W;++x){float dx=(x-160)/220.0f,dy=(y-240)/290.0f,v=std::max(0.0f,1-dx*dx-dy*dy);if(v>0)blend(x,y,rgb(43,15,28),v*.25f);}}
}
extern "C" {
API uint32_t* render_frame(float seconds,int stage){
 bg();
 if(stage==1){float a=seconds<2.1f?1.0f:std::max(0.0f,1.0f-(seconds-2.1f)/.8f);words(seconds,a);}
 else if(stage==2){
  uint32_t backdrop[W*H];std::copy(fb,fb+W*H,backdrop);
  bouquet(seconds);
  float a=std::min(1.0f,seconds/.55f);
  for(int i=0;i<W*H;++i){
   uint32_t d=backdrop[i],s=fb[i];
   int r=int((d&255)+((s&255)-int(d&255))*a);
   int g=int(((d>>8)&255)+(((s>>8)&255)-int((d>>8)&255))*a);
   int b=int(((d>>16)&255)+(((s>>16)&255)-int((d>>16)&255))*a);
   fb[i]=rgb(r,g,b);
  }
 }
 return fb;
}
API int engine_width(){return W;}
API int engine_height(){return H;}
}