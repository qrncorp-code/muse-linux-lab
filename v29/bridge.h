// Port 127 belongs to the reserved range in mach.h.
static int valid_port(unsigned cid){
 trace->valid++;
 if(xid && xid==cid)return ports[126]==0x7f03 && trace->online;
 return ((int(*)(unsigned))0x7ff80955607e)(cid);
}
static int event_port(unsigned cid,unsigned*out){
 trace->evport++;
 if(xid && xid==cid && out && valid_port(cid)){*out=ports[126];return 0;}
 return ((int(*)(unsigned,unsigned*))0x7ff809554f69)(cid,out);
}
static int opaque(unsigned cid,unsigned kind,U region,U shape,unsigned flags,U tags,U bits,unsigned*out){
 trace->opaque++;
 if(!out||!region||cid!=xid||!trace->online||!is_main)return 1001;
 Rect rect={0};
 if(((int(*)(U,Rect*))0x7ff80976d6e6)(region,&rect)||rect.w||rect.h)return 1000;
 trace->create=1;
 while(trace->create)__asm__ volatile("pause");
 if(!trace->winid)return 1000;
 *out=trace->winid;
 return 0;
}
typedef struct {unsigned id;unsigned pixel;U context,ca;Rect bounds;struct {U mode;double scale;} resolution;} Device;
static Device devices[32];
static U rgb(void){return ((U(*)(void))0x7ff809755648)();}
static int newdevice(unsigned cid,unsigned wid,U a,U b,U*out){
 trace->device++;
 if(cid!=xid||!out||wid!=trace->winid)return 1001;
 for(unsigned i=0;i<32;i++)if(!devices[i].id){
  Device*d=devices+i;
  U color=rgb();if(!color)return 1000;
  d->context=((U(*)(void*,U,U,U,U,U,unsigned))0x7ff80977257c)(&d->pixel,1,1,8,4,color,0x2002);
  ((void(*)(U))0x7ff80975a2ca)(color);
  if(!d->context)return 1000;
  d->id=wid;d->resolution.scale=1.0;*out=(U)d;trace->bitmaps++;return 0;
 }
 return 1000;
}
static int destroy_device(Device*d){
 for(int i=0;i<32;i++)if(devices+i==d&&d->id){
 ((void(*)(U))0x7ff80978e3ac)(d->context);memset(d,0,sizeof *d);return 0;}
 return 1001;
}
static int resolution(Device*d,U*out){*out=(U)&d->resolution;return 0;}
static int geometry(Device*d,U*out){*out=0;return 0;}
static int bounds9(unsigned cid,unsigned wid,Rect*out){
 if(cid==xid&&wid&&out)for(unsigned i=0;i<32;i++)if(devices[i].id==wid){*out=devices[i].bounds;return 0;}
 return 1001;
}
static int set_layer(unsigned cid,unsigned wid,U context){
 if(cid==xid&&wid)for(int i=0;i<32;i++)if(devices[i].id==wid){
  devices[i].ca=context;trace->bound++;return 0;
 }
 return 1001;
}
