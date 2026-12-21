#include "io_bus.h"
#include "arena_bridge.h"
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#define IO_BUS_MAGIC UINT32_C(0x494f4253)
#define IO_BUS_VERSION 1u
typedef struct IoBusHeader { uint32_t magic; uint32_t version; uint32_t events_offset; uint32_t count; } IoBusHeader;
static int io_header(const IoBus* bus, IoBusHeader** out, uint32_t* used)
{
 void* p=NULL; uint32_t cap=0;
 if(!bus || !out || !used || bus->arena_handle==0) return EINVAL;
 int e=bend_arena_io_view(bus->arena_handle,bus->header_offset,sizeof(IoBusHeader),&p,used,&cap);
 if(e) return e;
 IoBusHeader* h=(IoBusHeader*)p;
 if(h->magic!=IO_BUS_MAGIC || h->version!=IO_BUS_VERSION ||
    h->events_offset<bus->header_offset+sizeof(IoBusHeader) ||
    h->events_offset>cap) return EINVAL;
 *out=h; return 0;
}
int io_bus_init(IoBus* bus,uint32_t arena_handle)
{
 uint32_t off=0,used=0,cap=0; void* p=NULL;
 if(!bus || !arena_handle) return EINVAL;
 int e=bend_arena_io_reserve(arena_handle,sizeof(IoBusHeader),_Alignof(IoBusHeader),&off,&p);
 if(e) return e;
 IoBusHeader h={IO_BUS_MAGIC,IO_BUS_VERSION,off+(uint32_t)sizeof(IoBusHeader),0};
 memcpy(p,&h,sizeof(h));
 bus->arena_handle=arena_handle; bus->header_offset=off;
 (void)used; (void)cap; return 0;
}
int io_bus_count(const IoBus* bus,uint32_t* out_count)
{
 IoBusHeader* h=NULL; uint32_t used=0;
 if(!out_count) return EINVAL;
 int e=io_header(bus,&h,&used); if(e) return e;
 if(h->events_offset>used || h->count>(used-h->events_offset)/sizeof(IoEvent)) return EINVAL;
 *out_count=h->count; return 0;
}
int io_bus_push(IoBus* bus,const IoEvent* event)
{
 IoBusHeader* h=NULL; uint32_t used=0,off=0; void* p=NULL;
 if(!event) return EINVAL;
 int e=io_header(bus,&h,&used); if(e) return e;
 if(h->events_offset>used || h->count>(used-h->events_offset)/sizeof(IoEvent)) return EINVAL;
 if((uint64_t)h->events_offset+(uint64_t)h->count*sizeof(IoEvent)!=used) return EINVAL;
 if(h->count==UINT32_MAX) return EOVERFLOW;
 e=bend_arena_io_reserve(bus->arena_handle,sizeof(IoEvent),_Alignof(IoEvent),&off,&p);
 if(e) return e;
 if(off!=used) return EINVAL;
 memcpy(p,event,sizeof(*event)); h->count++; return 0;
}
int io_bus_read(const IoBus* bus,uint32_t index,IoEvent* out_event)
{
 IoBusHeader* h=NULL; uint32_t used=0; void* p=NULL;
 if(!out_event) return EINVAL;
 int e=io_header(bus,&h,&used); if(e) return e;
 if(h->events_offset>used || h->count>(used-h->events_offset)/sizeof(IoEvent)) return EINVAL;
 if(index>=h->count) return EINVAL;
 uint64_t off=(uint64_t)h->events_offset+(uint64_t)index*sizeof(IoEvent);
 if(off>UINT32_MAX) return EINVAL;
 e=bend_arena_io_view(bus->arena_handle,(uint32_t)off,sizeof(IoEvent),&p,&used,&(uint32_t){0});
 if(e) return e;
 memcpy(out_event,p,sizeof(*out_event)); return 0;
}
