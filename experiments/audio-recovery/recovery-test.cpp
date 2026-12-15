#include <cstdio>
#include <cassert>
#define RECOMP_AUDIO_DRC_IMPL
#include "recomp_audio_drc.h"
#include "recovery.h"
int run(bool enabled,double cost,double saved){
 rab_config c; rab_config_defaults(&c);c.channels=2;c.host_rate=c.source_rate=44100;c.target_ms=180;
 rab_bridge b{};assert(!rab_init(&b,&c));LodAudioRecovery r;int16_t buf[4096]={};double t=0;int skips=0;
 for(int i=0;i<1800;i++){
  rab_push(&b,buf,735);
  bool skip=r.skip(enabled && b.primed,rab_fill_ms(&b),180);
  skips+=skip;t+=44.1*(cost-(skip?saved:0));while(t>=256){rab_pull(&b,buf,256);t-=256;}
 }
 int n=b.stats.underrun_events;printf("cost %.2f avoided %.2f enabled %d skips %d underruns %d\n",cost,saved,enabled,skips,n);rab_free(&b);return n;
}
int main(){
 LodAudioRecovery r;
 assert(!r.skip(false,0,180));assert(!r.skip(true,160,180));
 for(int i=0;i<40;i++)assert(r.skip(true,50,180)==(i%4==0));
 assert(!r.skip(true,165,180));assert(!r.skip(true,145,180));
 assert(run(true,16.666667,10)==0);
 int base=run(false,18.5,10);assert(base>0);
 assert(run(true,18.5,10)<base);assert(run(true,18.5,0)==base);
}
