#include <assert.h>
#include <stdio.h>
#include "../src/ps3/xbox_series.h"
int main(void) {
  SeriesState s={0}, other={0};
  uint8_t msg[64]={0x20,0,1,14}, out[20], cmd[13];
  assert(series_interface(0,0,255,71,208));
  assert(!series_interface(1,0,255,71,208));
  assert(!series_interface(0,0,255,93,1));
  assert(!series_next(&s,0,cmd));
  s.configured=1;
  assert(series_next(&s,0,cmd)==5 && cmd[0]==5);
  assert(!series_next(&s,1,cmd));
  assert(series_next(&s,10000,cmd)==7 && cmd[0]==10);
  assert(series_next(&s,20000,cmd)==6 && cmd[0]==6);
  for(int n=0;n<18;n++) assert(!series_input(&s,msg,n,out));
  for(int b=0;b<256;b++) for(int c=0;c<256;c++) {
    msg[4]=b;msg[5]=c;
    assert(series_input(&s,msg,18,out));
    assert(out[0]==0 && out[1]==20);
    assert((out[2]&0xcf)==(c&0xcf) && ((out[2]>>4)&3)==((b>>2)&3));
    assert((out[3]&0xf0)==(b&0xf0) && (out[3]&15)==((c>>4)&3));
  }
  for(int t=0;t<=1023;t++) {
    msg[6]=t;msg[7]=t>>8;
    assert(series_input(&s,msg,18,out) && out[4]==(t>>2));
  }
  uint8_t guide[]={7,0x30,41,2,1,0x5b};
  assert(series_input(&s,guide,6,out) && out[3]&4);
  assert(series_next(&s,700000,cmd)==13 && cmd[0]==1 && cmd[2]==41);
  assert(!other.valid && !other.guide && !other.configured);
  s.dirty=1;s.left=200;s.right=255;s.stop_at=800000;
  assert(series_next(&s,710000,cmd)==13 && cmd[0]==9 && cmd[8]==100 && cmd[9]==127);
  assert(!series_next(&s,799999,cmd));
  assert(series_next(&s,800000,cmd)==13 && cmd[0]==9 && !cmd[8] && !cmd[9]);
  puts("Series interface, buttons, triggers, independent state, startup and motors passed");
}
