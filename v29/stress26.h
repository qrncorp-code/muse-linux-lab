// Only in disposable diagnostic runs. No interaction with page or account data.
static void stress26(void){
 if(!trace->stress26||trace->navReturned!=12||trace->frames<15)return;
 for(int n=0;n<5&&trace->issued26<600;n++){
 unsigned id=trace->jsend;
 if(id-trace->jindex>=24||slots26[id%256].used)return;
 if(!publish10(relayView,string11("6 * 7"),0))return;
 slots26[id%256].probe=1;
 trace->issued26++;
 }
}
