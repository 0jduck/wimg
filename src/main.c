// main.c

// ---- file setup ----
#include <stdio.h>
#include <stdlib.h>
#include <X11/Xlib.h>

#include "run.h"

// ---- xerror ----
int xerror(Display *display, XErrorEvent *event) {
  (void)display;
  if (event->error_code == BadAccess) {
    fprintf(stderr, "Another WM is already running\n");
    exit(1);
  }
  return 0;
}
// ---- initialize ----
Window initialize(Display *display) {
  // error handler
  XSetErrorHandler(xerror);
  // claim root
  Window root = XDefaultRootWindow(display);
  printf("Root window: %lu\n", root);
  XSelectInput(display, root, SubstructureRedirectMask |
    SubstructureNotifyMask |
    KeyPressMask |
    ButtonPressMask
  );
  XSync(display, False);
  // return
  return root;
}

// ---- main ----
int main(void) {
  // connect
  Display *display = XOpenDisplay(NULL);
  if (display == NULL) {
    fprintf(stderr, "Can not open display\n");
    return 1;
  }
  printf("Connected to X server\n");
  // run
  Window root = initialize(display);
  run(display, root);
  // exit
  XCloseDisplay(display);
  return 0;
}
