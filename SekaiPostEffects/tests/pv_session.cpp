#include "../src/pv_session.hpp"
#include <stdexcept>
#include <iostream>
void need(bool b){if(!b)throw std::runtime_error("session regression");}
int main(){
 SekaiPvSession s;need(!s.allows(70231));
 need(!s.loaded(0x1000,0x1100,70231,true));need(!s.allows(70231));
 need(s.loaded(0x1000,0x10c8,70231,true));need(s.allows(70231));
 need(!s.begin_ending(0x2000));need(s.begin_ending(0x1000));need(s.ending(70231));
 // Pause: no lifecycle notification; frozen playback remains active indefinitely.
 for(int i=0;i<10000;++i)need(s.allows(70231));
 need(!s.finished(0x2000));need(s.allows(70231));
 need(s.finished(0x1000));need(!s.allows(70231));need(!s.ending(70231));
 // Same stale PV id cannot re-enable rendering after finish/exit.
 for(int i=0;i<10000;++i)need(!s.allows(70231));
 need(s.loaded(0x1000,0x10c8,70231,true));need(s.allows(70231));
 need(s.finished(0x1000));need(!s.allows(70231));need(!s.ending(70231));
 need(s.loaded(0x2000,0x20c8,70230,true));need(s.allows(70230));need(!s.allows(70231));
 need(!s.loaded(0x2000,0x2100,123,true));need(s.allows(70230));
 need(s.loaded(0x2000,0x20c8,70230,false));need(!s.allows(70230));
 std::cout<<"PASS native enter/end/exit/reload, stale IDs, pause and secondary controllers\n";
}
