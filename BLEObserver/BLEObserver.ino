#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include "Histogram.h"
static BLEScan *scan=nullptr;
static unsigned long windowNumber=0;

void observe() {
  Histogram h;
  scan->clearResults();
  BLEScanResults *results=scan->start(5,false);
  const bool ok=results!=nullptr;
  const int count=ok?results->getCount():0;
  for(int i=0;i<count && i<200;i++) h.add(results->getDevice(i).getRSSI());
  scan->clearResults();
  Serial.printf("{\"schema\":1,\"window\":%lu,\"ok\":%s,\"duration_s\":5,\"reported\":%d,\"truncated\":%s,\"samples\":%lu,\"rejected\":%lu,\"bins\":[",
    ++windowNumber,ok?"true":"false",count,count>200?"true":"false",(unsigned long)h.count,(unsigned long)h.rejected);
  for(unsigned i=0;i<6;i++) Serial.printf("%s%lu",i?",":"",(unsigned long)h.bins[i]);
  Serial.print("],\"median_bin\":");
  if(h.count) Serial.print(h.medianBin()); else Serial.print("null");
  Serial.println("}");
}

void setup() {
  Serial.begin(115200);
  BLEDevice::init("");
  scan=BLEDevice::getScan();
  scan->setActiveScan(false);
  scan->setInterval(160);
  scan->setWindow(80);
  Serial.println("BLE Observer: type scan (authorized environments only).");
}
void loop() {
  static char cmd[12]; static unsigned n=0; static bool overflow=false;
  while(Serial.available()) {
    char c=Serial.read();
    if(c=='\r') continue;
    if(c=='\n') {
      cmd[n]=0;
      if(!overflow && strcmp(cmd,"scan")==0) observe();
      else Serial.println("Use scan followed by newline.");
      n=0; overflow=false;
    } else if(n<sizeof(cmd)-1) cmd[n++]=c; else overflow=true;
  }
  delay(10);
}
