// Observe only the public presentation lifecycle and task existence.
static U manager15,managerClass15,managerSize15;
static U alloc15(U cls,U n,U alignment){
 U obj=((U(*)(U,U,U))0x7ff816ab4820)(cls,n,alignment);
 if(cls==managerClass15&&obj){managerSize15=n;manager15=obj;}
 return obj;
}
static void state15(void){
 static U offsets[12];
 static const char*names[]={"mayPreloadLogin","signInAwaitsWebDataCleanup","nativeRestorePending","rolloutConfigured","rolloutSelectionComplete","rolloutTask","loginSelectionTask","restoreTask","accountCleanupTask","admissionTask","browserResource","browserPreparation"};
 if(!managerClass15)return;
 trace->class15=1;
 if(!manager15||*(U*)manager15!=managerClass15)return;
 trace->class15=2;
 if(!offsets[0]){
 unsigned n=0;U *fields=((U*(*)(U,unsigned*))0x7ff802a365d0)(managerClass15,&n);
 for(int j=0;j<n;j++){
 const char*name=((const char*(*)(U))0x7ff802a36753)(fields[j]);
 for(int k=0;k<12;k++)if(name&&!strcmp(name,names[k]))offsets[k]=((U(*)(U))0x7ff802a35504)(fields[j]);
 }
 }
 unsigned bits=0;
 for(int i=0;i<12;i++)if(offsets[i]&&offsets[i]+8<=managerSize15){
 trace->known15|=1<<i;U p=manager15+offsets[i];
 if(i<5?*(unsigned char*)p!=0:*(U*)p!=0)bits|=1<<i;
 }
 if(trace->nstage16<32&&(!trace->nstage16||trace->bits15!=bits)){unsigned *s=trace->stages16[trace->nstage16++];s[0]=trace->frames;s[1]=bits;s[2]=trace->counts14[0];s[3]=trace->paths16;}
 trace->bits15=bits;
}
