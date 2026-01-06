#include <X11/X.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <unistd.h>
#include <X11/keysym.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

int forkexec(char* const* argv) {
    pid_t child = fork();
    if (child == -1) {
        perror("fork");
        return 1;
    }
    else if (child) return 0;

    if (setsid() == -1) {
        perror("setsid");
        _exit(1);
    }

    execvp(argv[0], argv);
    perror("execvp");
    _exit(1);

}

int handle_error(Display *display, XErrorEvent *error) {
    // such good
    return 0;
}

int window_exists(Display *dpy, Window window) {
    XWindowAttributes attrs;
    XSync(dpy, False);

    int (*old_handler)(Display *, XErrorEvent *) = XSetErrorHandler(handle_error);
    int ret = XGetWindowAttributes(dpy, window, &attrs);

    XSync(dpy, False);
    XSetErrorHandler(old_handler);

    return ret;
}

int main(void)
{
    Display * dpy;
    XWindowAttributes attr;
    XButtonEvent start;
    XEvent ev;

    if(!(dpy = XOpenDisplay(0x0))) return 1;

    XGrabKey(dpy, XKeysymToKeycode(dpy, XK_space), Mod4Mask,
            DefaultRootWindow(dpy), True, GrabModeAsync, GrabModeAsync);
    XGrabButton(dpy, 1, AnyModifier, DefaultRootWindow(dpy), True,
            ButtonPressMask|ButtonReleaseMask|PointerMotionMask, GrabModeSync, GrabModeSync, None, None);
    XGrabButton(dpy, 3, AnyModifier, DefaultRootWindow(dpy), True,
            ButtonPressMask|ButtonReleaseMask|PointerMotionMask, GrabModeSync, GrabModeSync, None, None);

    XColor color;
    Colormap cmap = DefaultColormap(dpy, DefaultScreen(dpy));


    XParseColor(dpy, cmap, "#ffffff", &color);
    XAllocColor(dpy, cmap, &color);

    start.subwindow = None;
    Window hasFocus = 0;

    for(;;)
    {
        XNextEvent(dpy, &ev);
        if(ev.type == KeyPress && ev.xkey.subwindow != None) {
            XKeyEvent *e = &ev.xkey;

            KeySym ks = XLookupKeysym(e, 0);

            if (ks == XK_space) {
                forkexec((char*[]){ "dmenu_run", "-b", NULL });
            }
            
            printf("%s\n", XKeysymToString(ks));

            // XRaiseWindow(dpy, ev.xkey.subwindow);
            if (ev.xkey.state & Mod4Mask) XAllowEvents(dpy, ReplayPointer, ev.xkey.time);
        }
        else if(ev.type == ButtonPress && ev.xbutton.subwindow != None)
        {
            XSetWindowBorder(dpy, ev.xkey.subwindow, color.pixel);
            XSetWindowBorderWidth(dpy, ev.xkey.subwindow, 1);
            XGetWindowAttributes(dpy, ev.xbutton.subwindow, &attr);
            XRaiseWindow(dpy, ev.xkey.subwindow);
            XSetInputFocus(dpy, ev.xkey.subwindow, RevertToPointerRoot, CurrentTime);

            if (hasFocus && hasFocus != ev.xkey.subwindow && window_exists(dpy, hasFocus)) XSetWindowBorderWidth(dpy, hasFocus, 0);
            hasFocus = ev.xkey.subwindow;

            printf("0x%X\n", ev.xkey.state);

            if (ev.xkey.state == Mod4Mask) {
                start = ev.xbutton;
                XAllowEvents(dpy, AsyncPointer, ev.xkey.time);
            }
            else {
                XAllowEvents(dpy, ReplayPointer, ev.xbutton.time);
                XFlush(dpy);
            }
        }
        else if(ev.type == MotionNotify && start.subwindow != None)
        {
            int xdiff = ev.xbutton.x_root - start.x_root;
            int ydiff = ev.xbutton.y_root - start.y_root;
            XMoveResizeWindow(dpy, start.subwindow,
                attr.x + (start.button==1 ? xdiff : 0),
                attr.y + (start.button==1 ? ydiff : 0),
                MAX(1, attr.width + (start.button==3 ? xdiff : 0)),
                MAX(1, attr.height + (start.button==3 ? ydiff : 0)));

            // if (ev.xkey.state & Mod4Mask) XAllowEvents(dpy, ReplayPointer, ev.xbutton.time);
            XSync(dpy, 0);
        }
        else if(ev.type == ButtonRelease)
            start.subwindow = None;
    }
}