#define WHEEL_INTERFACE_CONFIRMED true
#define WHEEL_MECHANICS_CONFIRMED true
#include "../firmware/WheelController/Controller.cpp"
#include <cassert>
#include <iostream>
int main(){
  setup();
  assert(!strcmp(cfg::INTERFACE_PROFILE,"HS08P_LOW_TO_PNP_5V"));
  assert(pins[cfg::STEP]==HIGH && pins[cfg::DIR]==HIGH && pins[cfg::ENA]==LOW);
  assert(Serial.output.find("\"stepActiveUs\":2000")!=std::string::npos);
  assert(Serial.output.find("2.1.0")!=std::string::npos);
  moveRelative(4,cfg::MAX_SPEED);
  pulse.period=40; // 250 Hz, 2 ms active + 2 ms inactive.
  int pulses=0,width=0,off=0;bool active=false;bool seen=false;
  for(int k=0;k<1000 && pulse.busy();++k){
    pulse.heartbeatAge=0;timerTick();
    assert(pins[cfg::ENA]==HIGH); // PNP output OFF -> driver enable input has no current.
    bool on=pins[cfg::STEP]==LOW; // PNP output ON -> positive PUL input.
    if(on && !active){++pulses;if(seen)assert(off>=20);off=0;seen=true;}
    if(on)++width;
    if(!on){++off;if(active){assert(width==20);width=0;}}
    active=on;
  }
  assert(pulses==4 && pulse.position==4 && !pulse.busy());
  moveRelative(-4,cfg::MAX_SPEED);assert(pins[cfg::DIR]==LOW);
  for(int i=0;i<205;i++){pulse.heartbeatAge=0;timerTick();}
  assert(pins[cfg::STEP]==LOW);
  pins[cfg::STOP]=LOW;timerTick();
  assert(pins[cfg::STEP]==HIGH && pins[cfg::ENA]==LOW && pulse.tripped);
  std::cout<<"PASS: HS-08P GPIO startup, source-output polarity, 2ms pulses/spacing, direction, STOP disable request\n";
}
