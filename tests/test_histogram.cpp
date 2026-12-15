#include "../BLEObserver/Histogram.h"
#include <cassert>
int main() {
  Histogram h;
  assert(h.medianBin()==-1);
  int values[]={-91,-90,-81,-80,-71,-70,-61,-60,-51,-50};
  for(int n:values) assert(h.add(n));
  assert(h.count==10 && h.bins[0]==1 && h.bins[1]==2 && h.bins[2]==2 && h.bins[3]==2 && h.bins[4]==2 && h.bins[5]==1);
  assert(h.medianBin()==2);
  assert(!h.add(1) && !h.add(-128) && h.rejected==2);
}
