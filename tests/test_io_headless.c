#include "../native/io_bus.h"
#include <assert.h>
#include <errno.h>
#include <stdint.h>
#include <stddef.h>
static unsigned char memory[512]; static uint32_t used=0; static uint32_t cap=sizeof(memory);
int bend_arena_io_view(uint32_t h,uint32_t off,size_t n,void**p,uint32_t*u,uint32_t*c){if(h!=7||off>used||n>used-off)return EINVAL;*p=memory+off;*u=used;*c=cap;return 0;}
int bend_arena_io_reserve(uint32_t h,size_t n,size_t a,uint32_t*off,void**p){size_t s;if(h!=7||!a||(a&(a-1)))return EINVAL;s=(used+a-1)&~(a-1);if(s>cap||n>cap-s)return ENOSPC;*off=(uint32_t)s;*p=memory+s;used=(uint32_t)(s+n);return 0;}
int main(void){IoBus b;IoEvent a={IO_EVENT_KEY_DOWN,65,0,0,0,1,0,0},out;uint32_t n=99;
 assert(io_bus_init(&b,7)==0);assert(io_bus_count(&b,&n)==0&&n==0);
 assert(io_bus_push(&b,&a)==0);assert(io_bus_count(&b,&n)==0&&n==1);assert(io_bus_read(&b,0,&out)==0&&out.key==65);
 uint32_t end=used;used-=sizeof(IoEvent);assert(io_bus_count(&b,&n)==EINVAL);used=end;
 assert(io_bus_count(&b,&n)==0&&n==1);used+=8;assert(io_bus_count(&b,&n)==0&&n==1);assert(io_bus_push(&b,&a)==EINVAL);
 ((uint32_t*)(memory+b.header_offset))[3]=UINT32_MAX;assert(io_bus_count(&b,&n)==EINVAL);assert(io_bus_read(&b,0,&out)==EINVAL);
 assert(io_bus_init(&b,8)==EINVAL);return 0;}
