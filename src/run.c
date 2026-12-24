// run.c

// ---- file setup ----
#include <stdio.h>
#include <X11/X.h>
#include <unistd.h>
#include <X11/Xlib.h>
#include <sys/types.h>
#include <X11/keysym.h>

#include "run.h"
#include "window.h"

// ---- luanch ----
void luanch(char **argv) {
  pid_t pid = fork();
  if (pid == 0) {
    execvp(argv[0], argv);
    perror(argv[0]);
    _exit(127);
  }
}
// ---- run ----
void run(Display *display, Window root) {
  // background
  char *bg[] = {"feh", "--bg-fill", "/home/nils/.config/i3/background.png", NULL};
  luanch(bg);
  // shortcut
  KeyCode enter = XKeysymToKeycode(display, XK_Return);
  XGrabKey(display, enter, Mod1Mask, root, False, GrabModeAsync, GrabModeAsync);
  KeyCode keyd = XKeysymToKeycode(display, XK_D);
  XGrabKey(display, keyd, Mod1Mask, root, False, GrabModeAsync, GrabModeAsync);
  KeyCode left = XKeysymToKeycode(display, XK_Left);
  XGrabKey(display, left, Mod1Mask, root, False, GrabModeAsync, GrabModeAsync);
  KeyCode right = XKeysymToKeycode(display, XK_Right);
  XGrabKey(display, right, Mod1Mask, root, False, GrabModeAsync, GrabModeAsync);
  // loop
  Client *clients = NULL;
  int scrrolled = 0;
  XEvent event;
  while (1) {
    XNextEvent(display, &event);
    switch (event.type) {
      // keys
      case KeyPress:
        if (event.xkey.keycode == enter && event.xkey.state & Mod1Mask) {
          char *argv[] = {"kitty", NULL};
          luanch(argv);
        }
        if (event.xkey.keycode == keyd && event.xkey.state & Mod1Mask) {
          char *argv[] = {"rofi", "-show", "drun", NULL};
          luanch(argv);
        }
        else if (event.xkey.keycode == left && event.xkey.state & Mod1Mask) scrrolled = offset(display, clients, -10, scrrolled);
        else if (event.xkey.keycode == right && event.xkey.state & Mod1Mask) scrrolled = offset(display, clients, 10, scrrolled);
        break;
      case KeyRelease:
        break;
      // button
      case ButtonPress:
        focus(display, event, clients);
        printf("Focused %lu\n", event.xbutton.window);
        XAllowEvents(display, AsyncPointer, CurrentTime);
        break;
      // window
      case CreateNotify: // window made
        break;
      case DestroyNotify: // window unmade
        if (clients==NULL) break;
        clients = destroy(display, &event, clients, &scrrolled);
        remap(display, clients, scrrolled);
        break;
      case UnmapNotify: // window unhidden
        break;
      case MapNotify: // window hidden
        break;
      case MapRequest: // window request
        clients = make(display, &event, clients, scrrolled);
        break;
      case ConfigureNotify: // window changed
        break;
      case ConfigureRequest: // window wants change
        break;
      // defualt
      default:
        printf("Unkown event: %d\n", event.type);
        break;
    }
  }
}


