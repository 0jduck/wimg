#ifndef WINDOW_H
#define WINDOW_H

#include <X11/Xlib.h>

typedef struct Client {
  Window window;
  int x, y;
  int width, height;
  struct Client *next;
} Client;


void focus(Display *display, XEvent event, Client *clients);
void remap(Display *display, Client *clients, int offset);
int offset(Display *display, Client *clients, int X, int scrolled);
Client *make(Display *display, XEvent *event, Client *clients, int offset);
Client *destroy(Display *display, XEvent *event, Client *clients, int *offset);

#endif
