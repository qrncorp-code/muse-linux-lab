static int console14(greg_t*r){
 if((r[REG_RAX]!=0x2000079&&r[REG_RAX]!=0x200019c)||(r[REG_RDI]!=2&&r[REG_RDI]!=1))return 0;
 U *iov=(U*)r[REG_RSI],n=(U)r[REG_RDX],total=0;
 if(n>1024||!iov)return 0;
 for(U i=0;i<n;i++){
 U len=iov[2*i+1];if(len>0x7fffffff-total)return 0;
 total+=len;
 U off=trace->nerr;
 if(off<1499&&len&&iov[2*i]){
 if(len>1499-off)len=1499-off;
 memcpy(trace->errbuf+off,(void*)iov[2*i],len);trace->nerr=off+len;
 }
 }
 r[REG_RAX]=total;r[REG_EFL]&=~1;return 1;
}
