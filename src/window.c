// window.c

// ---- file setup ----
#include <X11/X.h>
#include <X11/Xlib.h>
#include <stdlib.h>

#include "window.h"

static int gap = 20;

// ---- map ----
void map(Display *display, Client *client, int scrolled) {
  XMoveResizeWindow(display, client->window, client->x + scrolled, client->y, client->width, client->height);
  XMapWindow(display, client->window);
}
void remap(Display *display, Client *clients, int scrolled) {
  Client *n = clients;
  while (n!=NULL) {
    map(display, n, scrolled);
    n = n->next;
  }
}

// ---- offset ----
int maxscrolled(Display *display, Client *clients) {
  Client *n = clients;
  while (n->next != NULL) n = n->next;
  int max = n->x + n->width + gap - DisplayWidth(display, DefaultScreen(display));
  return max;
}

int offset(Display *display, Client *clients, int x, int scrolled) {
  // failsafe
  if (clients == NULL) return 0;
  // variables
  int max = maxscrolled(display, clients);
  int min = -max;
  int new = scrolled + x;
  // return
  if (min < new && new < 0) scrolled = new;
  remap(display, clients, scrolled);
  return scrolled;
}

int center(Display *display, Client *clients, int scrolled) {
  // failsafe
  if (clients == NULL) return 0;
  // variables
  int max = maxscrolled(display, clients);
  int min = -max;
  // return
  if (min > scrolled) scrolled = min;
  else if (scrolled < 0) scrolled = 0;
  remap(display, clients, scrolled);
  return scrolled;
}

// ---- respond ----
Client *make(Display *display, XEvent *event, Client *clients, int scrolled) {
  // screen
  int screen = DefaultScreen(display);
  // make client
  Window window = event->xmaprequest.window;
  Client *client = malloc(sizeof(Client));
  client->window = window;
  client->x = gap;
  client->y = gap;
  client->width = DisplayWidth(display, screen) - (gap*2);
  client->height = DisplayHeight(display, screen) - (gap*2);
  client->next = NULL;
  // offset & append
  if (clients==NULL) clients = client;
  else {
    Client *n = clients;
    while (n->next != NULL) n = n->next;
    client->x = n->x + n->width + (gap/2);
    n->next = client;
  }
  // finish
  map(display, client, scrolled);
  return clients;
}

// ---- destroy ----
Client *destroy(Display *display, XEvent *event, Client *clients, int *scrolled) {
  // variables
  Window window = event->xdestroywindow.window;
  Client *n = clients;
  int found = 0;
  // check first
  if (n->window==window) {
    Client *old = n;
    clients = n->next;
    n = n->next;
    free(old);
    found = 1;
  }
  // loop
  while (n!=NULL) {
    if (found) n->x -= (n->width + (gap/2));
    else if (n->next!=NULL && n->next->window==window) {
      Client *old = n->next;
      n->next = old->next;
      free(old);
      found = 1;
    }
    n = n->next;
  }
  // finish
  *scrolled = center(display, clients, *scrolled);
  return clients;
}


