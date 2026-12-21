#ifndef BEND_IO_BUS_H
#define BEND_IO_BUS_H
#include <stdint.h>
typedef enum IoEventType {
 IO_EVENT_KEY_DOWN=1, IO_EVENT_KEY_UP=2, IO_EVENT_MOUSE_MOVE=3,
 IO_EVENT_MOUSE_BUTTON=4, IO_EVENT_WINDOW_RESIZE=5
} IoEventType;
typedef struct IoEvent {
 uint32_t type;
 int32_t key;
 float x;
 float y;
 int32_t button;
 int32_t action;
 uint32_t width;
 uint32_t height;
} IoEvent;
typedef struct IoBus { uint32_t arena_handle; uint32_t header_offset; } IoBus;
int io_bus_init(IoBus* bus, uint32_t arena_handle);
int io_bus_push(IoBus* bus, const IoEvent* event);
int io_bus_count(const IoBus* bus, uint32_t* out_count);
int io_bus_read(const IoBus* bus, uint32_t index, IoEvent* out_event);
#endif
