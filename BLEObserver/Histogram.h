#pragma once
#include <stdint.h>
struct Histogram {
  uint32_t bins[6]={};
  uint32_t count=0, rejected=0;
  bool add(int dbm) {
    if(dbm>0 || dbm<-127) { ++rejected; return false; }
    unsigned b=dbm<-90?0:dbm<-80?1:dbm<-70?2:dbm<-60?3:dbm<-50?4:5;
    ++bins[b]; ++count; return true;
  }
  int medianBin() const {
    if(!count) return -1;
    uint32_t rank=(count-1)/2, seen=0;
    for(int i=0;i<6;i++) { seen+=bins[i]; if(seen>rank) return i; }
    return -1;
  }
};
