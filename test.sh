Xephyr :1 -screen 1280x720 &
XEPHYR_PID=$!

sleep 1

DISPLAY=:1 bin/exe

kill $XEPHYR_PID
