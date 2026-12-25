// All handles and nodes belong to one guest. Serialize under the existing VFS lock.
static unsigned locks20[128];
static int flock20(int fd,unsigned flags){
 unsigned kind=flags&~4u;
 if(flags&~15u)return 22;
 if(kind==8){locks20[fd]=0;trace->unlocks20++;return 0;}
 if(kind!=1&&kind!=2)return 22;
 for(int i=0;i<128;i++)if(i!=fd&&handles[i].node==handles[fd].node&&locks20[i]&&(kind==2||locks20[i]==2))return 35;
 locks20[fd]=kind;trace->locks20++;return 0;
}
